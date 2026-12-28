/*
See LICENSE file in root folder.
*/
#include "RenderGraph/RecordContext.hpp"

#include "RenderGraph/Exception.hpp"
#include "RenderGraph/Log.hpp"
#include "RenderGraph/ResourceHandler.hpp"
#include "RenderGraph/RunnableGraph.hpp"

#include <array>
#include <string>
#include <type_traits>
#include <unordered_set>

#pragma warning( push )
#pragma warning( disable: 5262 )
#include <fstream>
#pragma warning( pop )

namespace crg
{
	//************************************************************************************************

	namespace recctx
	{
		static ImageSubresourceRange adaptRange( GraphContext const & context
			, ImageType type
			, PixelFormat format
			, ImageSubresourceRange const & subresourceRange )
		{
			ImageSubresourceRange result = subresourceRange;

			if ( type == ImageType::e3D )
			{
				result.baseArrayLayer = 0;
				result.layerCount = 1;
			}

			if ( !context.separateDepthStencilLayouts
				&& isDepthStencilFormat( format )
				&& ( checkFlag( result.aspectMask, ImageAspectFlags::eDepth )
					|| checkFlag( result.aspectMask, ImageAspectFlags::eStencil ) ) )
				result.aspectMask = ImageAspectFlags::eDepthStencil;

			return result;
		}
	}

	//************************************************************************************************

	RecordContext::RecordContext( ResourceHandler & handler
		, ContextResourcesCache * resources )
		: m_handler{ &handler }
		, m_resources{ resources }
		, m_prevPipelineState{ AccessFlags::eNone, PipelineStageFlags::eBottomOfPipe }
		, m_currPipelineState{ AccessFlags::eNone, PipelineStageFlags::eBottomOfPipe }
		, m_nextPipelineState{ AccessFlags::eNone, PipelineStageFlags::eBottomOfPipe }
	{
		// Pre-allocate capacity to reduce reallocations during frame recording
		m_implicitImageTransitions.reserve( 64 );
		m_implicitBufferTransitions.reserve( 32 );
		m_batchedImageBarriers.reserve( 32 );
		m_batchedBufferBarriers.reserve( 16 );
	}

	RecordContext::RecordContext( ContextResourcesCache & resources )
		: RecordContext{ resources.getHandler(), &resources }
	{
	}

	RecordContext::RecordContext( ResourceHandler & handler )
		: RecordContext{ handler, nullptr }
	{
	}

	void RecordContext::reset()
	{
		// Clear other state
		m_images.clear();
		m_buffers.clear();
		m_state.clear();
		m_nextImages.clear();

		// Clear vectors but retain capacity to avoid reallocations
		m_implicitImageTransitions.clear();
		m_implicitBufferTransitions.clear();
		m_batchedImageBarriers.clear();
		m_batchedBufferBarriers.clear();

		// Reset pipeline states
		m_prevPipelineState = { AccessFlags::eNone, PipelineStageFlags::eBottomOfPipe };
		m_currPipelineState = { AccessFlags::eNone, PipelineStageFlags::eBottomOfPipe };
		m_nextPipelineState = { AccessFlags::eNone, PipelineStageFlags::eBottomOfPipe };

		m_batchSrcStages = 0;
		m_batchDstStages = 0;
		m_isBatching = false;
	}

	void RecordContext::addStates( RecordContext const & data )
	{
		m_images.addStates( data.m_images );

		for ( auto & state : data.m_buffers )
		{
			m_buffers.insert( state );
		}

		if ( m_prevPipelineState.access < data.m_currPipelineState.access )
		{
			m_prevPipelineState = data.m_currPipelineState;
		}
	}

	void RecordContext::setNextPipelineState( PipelineState const & state
		, LayerLayoutStatesMap const & imageLayouts )
	{
		m_prevPipelineState = m_currPipelineState;
		m_currPipelineState = m_nextPipelineState;
		m_nextPipelineState = state;
		m_nextImages = LayerLayoutStatesHandler{ imageLayouts };
	}

	void RecordContext::setLayoutState( ImageViewId view
		, LayoutState const & layoutState )
	{
		m_images.setLayoutState( view, layoutState );
	}

	LayoutState RecordContext::getLayoutState( ImageViewId view )const
	{
		return m_images.getLayoutState( view );
	}

	void RecordContext::setLayoutState( ImageId image
		, ImageViewType viewType
		, ImageSubresourceRange const & subresourceRange
		, LayoutState const & layoutState )
	{
		m_images.setLayoutState( image
			, viewType
			, subresourceRange
			, layoutState );
	}

	LayoutState RecordContext::getLayoutState( ImageId image
		, ImageViewType viewType
		, ImageSubresourceRange const & subresourceRange )const
	{
		return m_images.getLayoutState( image
			, viewType
			, subresourceRange );
	}

	LayoutState RecordContext::getNextLayoutState( ImageViewId view )const
	{
		return m_nextImages.getLayoutState( view );
	}

	LayoutState RecordContext::getNextLayoutState( ImageId image
		, ImageViewType viewType
		, ImageSubresourceRange const & subresourceRange )const
	{
		return m_nextImages.getLayoutState( image
			, viewType
			, subresourceRange );
	}

	void RecordContext::registerImplicitTransition( RunnablePass const & pass
		, ImageViewId view
		, RecordContext::ImplicitAction action )
	{
		registerImplicitTransition( { &pass, view, std::move( action ) } );
	}

	void RecordContext::registerImplicitTransition( RunnablePass const & pass
		, BufferViewId view
		, RecordContext::ImplicitAction action )
	{
		registerImplicitTransition( { &pass, view, std::move( action ) } );
	}

	void RecordContext::registerImplicitTransition( ImplicitImageTransition transition )
	{
		m_implicitImageTransitions.emplace_back( std::move( transition ) );
	}

	void RecordContext::registerImplicitTransition( ImplicitBufferTransition transition )
	{
		m_implicitBufferTransitions.emplace_back( std::move( transition ) );
	}

	void RecordContext::runImplicitTransition( VkCommandBuffer commandBuffer
		, uint32_t index
		, ImageViewId view )
	{
		auto it = std::find_if( m_implicitImageTransitions.begin()
			, m_implicitImageTransitions.end()
			, [&view]( ImplicitImageTransition const & lookup )
			{
				return lookup.view == view;
			} );

		if ( it != m_implicitImageTransitions.end() )
		{
			auto pass = it->pass;
			auto action = std::move( it->action );
			if ( it != m_implicitImageTransitions.end() - 1 )
				*it = std::move( m_implicitImageTransitions.back() );
			m_implicitImageTransitions.pop_back();

			if ( !pass->isEnabled() )
			{
				// Implicit actions record commands directly, their barriers must not be deferred.
				auto wasBatching = m_isBatching;
				if ( wasBatching )
					flushBatchBarriers( commandBuffer );
				action( *this, commandBuffer, index );
				if ( wasBatching )
					beginBatchBarriers();
			}
		}
	}

	void RecordContext::runImplicitTransition( VkCommandBuffer commandBuffer
		, uint32_t index
		, BufferViewId view )
	{
		auto it = std::find_if( m_implicitBufferTransitions.begin()
			, m_implicitBufferTransitions.end()
			, [&view]( ImplicitBufferTransition const & lookup )
			{
				return lookup.view == view;
			} );

		if ( it != m_implicitBufferTransitions.end() )
		{
			auto pass = it->pass;
			auto action = std::move( it->action );
			if ( it != m_implicitBufferTransitions.end() - 1 )
				*it = std::move( m_implicitBufferTransitions.back() );
			m_implicitBufferTransitions.pop_back();

			if ( !pass->isEnabled() )
			{
				auto wasBatching = m_isBatching;
				if ( wasBatching )
					flushBatchBarriers( commandBuffer );
				action( *this, commandBuffer, index );
				if ( wasBatching )
					beginBatchBarriers();
			}
		}
	}

	void RecordContext::setAccessState( BufferViewId buffer
		, AccessState const & accessState )
	{
		return setAccessState( buffer.data->buffer, getSubresourceRange( buffer ), accessState );
	}

	AccessState RecordContext::getAccessState( BufferViewId buffer )const
	{
		return getAccessState( buffer.data->buffer, getSubresourceRange( buffer ) );
	}

	void RecordContext::setAccessState( BufferId buffer
		, [[maybe_unused]] BufferSubresourceRange const & subresourceRange
		, AccessState const & accessState )
	{
		m_buffers.insert_or_assign( buffer.id, accessState );
	}

	AccessState const & RecordContext::getAccessState( BufferId buffer
		, [[maybe_unused]] BufferSubresourceRange const & subresourceRange )const
	{
		if ( auto bufferIt = m_buffers.find( buffer.id ); bufferIt != m_buffers.end() )
		{
			return bufferIt->second;
		}

		static AccessState const dummy{ AccessFlags::eNone, PipelineStageFlags::eBottomOfPipe };
		return dummy;
	}

	void RecordContext::beginBatchBarriers()
	{
		m_isBatching = true;
		m_batchedImageBarriers.clear();
		m_batchedBufferBarriers.clear();
		m_batchedImageBarriers.reserve( 32 );
		m_batchedBufferBarriers.reserve( 16 );
		m_batchSrcStages = 0;
		m_batchDstStages = 0;
	}

	void RecordContext::flushBatchBarriers( VkCommandBuffer commandBuffer )
	{
		if ( m_isBatching && ( !m_batchedImageBarriers.empty() || !m_batchedBufferBarriers.empty() ) )
		{
			ContextResourcesCache const & resources = getResources();
			resources->vkCmdPipelineBarrier( commandBuffer
				, m_batchSrcStages
				, m_batchDstStages
				, VK_DEPENDENCY_BY_REGION_BIT
				, 0u
				, nullptr
				, static_cast< uint32_t >( m_batchedBufferBarriers.size() )
				, m_batchedBufferBarriers.data()
				, static_cast< uint32_t >( m_batchedImageBarriers.size() )
				, m_batchedImageBarriers.data() );

			m_batchedImageBarriers.clear();
			m_batchedBufferBarriers.clear();
			m_batchSrcStages = 0;
			m_batchDstStages = 0;
		}

		m_isBatching = false;
	}

	void RecordContext::memoryBarrier( VkCommandBuffer commandBuffer
		, ImageViewId const & view
		, ImageLayout initialLayout
		, LayoutState const & wantedState
		, bool force )
	{
		memoryBarrier( commandBuffer
			, view.data->image
			, view.data->info.viewType
			, getSubresourceRange( view )
			, initialLayout
			, wantedState
			, force );
	}

	void RecordContext::memoryBarrier( VkCommandBuffer commandBuffer
		, ImageId const & image
		, ImageSubresourceRange const & subresourceRange
		, ImageLayout initialLayout
		, LayoutState const & wantedState
		, bool force )
	{
		memoryBarrier( commandBuffer
			, image
			, ImageViewType( image.data->info.imageType )
			, subresourceRange
			, initialLayout
			, wantedState
			, force );
	}

	void RecordContext::memoryBarrier( VkCommandBuffer commandBuffer
		, ImageId const & image
		, ImageViewType viewType
		, ImageSubresourceRange const & subresourceRange
		, ImageLayout initialLayout
		, LayoutState const & wantedState
		, bool force )
	{
		auto range = recctx::adaptRange( m_resources->getContext()
				, image.data->info.imageType
				, image.data->info.format
				, subresourceRange );
		auto from = getLayoutState( image
			, viewType
			, range );

		if ( from.layout == ImageLayout::eUndefined )
		{
			from = makeLayoutState( initialLayout );
		}

		if ( force
			|| ( ( from.layout != wantedState.layout
				|| from.state.pipelineStage != wantedState.state.pipelineStage )
				&& wantedState.layout != ImageLayout::eUndefined ) )
		{
			auto & resources = getResources();
			VkImageMemoryBarrier barrier{ VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER
				, nullptr
				, getAccessFlags( from.state.access )
				, getAccessFlags( wantedState.state.access )
				, convert( from.layout )
				, convert( wantedState.layout )
				, VK_QUEUE_FAMILY_IGNORED
				, VK_QUEUE_FAMILY_IGNORED
				, resources.createImage( image ).getImage()
				, convert( range ) };

			if ( m_isBatching )
			{
				m_batchedImageBarriers.push_back( barrier );
				m_batchSrcStages |= getPipelineStageFlags( from.state.pipelineStage );
				m_batchDstStages |= getPipelineStageFlags( wantedState.state.pipelineStage );
			}
			else
			{
				resources->vkCmdPipelineBarrier( commandBuffer
					, getPipelineStageFlags( from.state.pipelineStage )
					, getPipelineStageFlags( wantedState.state.pipelineStage )
					, VK_DEPENDENCY_BY_REGION_BIT
					, 0u
					, nullptr
					, 0u
					, nullptr
					, 1u
					, &barrier );
			}

			setLayoutState( image
				, viewType
				, range
				, wantedState );
		}
	}

	void RecordContext::memoryBarrier( VkCommandBuffer commandBuffer
		, ImageViewId const & view
		, LayoutState const & wantedState
		, bool force )
	{
		memoryBarrier( commandBuffer
			, view.data->image
			, view.data->info.viewType
			, getSubresourceRange( view )
			, wantedState
			, force );
	}

	void RecordContext::memoryBarrier( VkCommandBuffer commandBuffer
		, ImageId const & image
		, ImageSubresourceRange const & subresourceRange
		, LayoutState const & wantedState
		, bool force )
	{
		memoryBarrier( commandBuffer
			, image
			, ImageViewType( image.data->info.imageType )
			, subresourceRange
			, wantedState
			, force );
	}

	void RecordContext::memoryBarrier( VkCommandBuffer commandBuffer
		, ImageId const & image
		, ImageViewType viewType
		, ImageSubresourceRange const & subresourceRange
		, LayoutState const & wantedState
		, bool force )
	{
		memoryBarrier( commandBuffer
			, image
			, viewType
			, subresourceRange
			, ImageLayout::eUndefined
			, wantedState
			, force );
	}

	void RecordContext::memoryBarrier( VkCommandBuffer commandBuffer
		, BufferViewId view
		, AccessState const & initialState
		, AccessState const & wantedState
		, bool force )
	{
		memoryBarrier( commandBuffer
			, view.data->buffer
			, getSubresourceRange( view )
			, initialState
			, wantedState
			, force );
	}

	void RecordContext::memoryBarrier( VkCommandBuffer commandBuffer
		, BufferId bufferId
		, BufferSubresourceRange const & subresourceRange
		, AccessState const & initialState
		, AccessState const & wantedState
		, bool force )
	{
		auto from = getAccessState( bufferId
			, subresourceRange );

		if ( checkFlag( from.pipelineStage, PipelineStageFlags::eBottomOfPipe ) )
		{
			from = initialState;
		}

		if ( force
			|| ( from.access != wantedState.access
				|| from.pipelineStage != wantedState.pipelineStage ) )
		{
			auto & resources = getResources();
			auto buffer = &resources.createBuffer( bufferId );
			auto [pageMin, pageCount] = getBufferPageRange( bufferId, subresourceRange );
			auto offset = subresourceRange.offset - pageMin * buffer->getPageSize();
			auto size = subresourceRange.size;

			for ( uint32_t pageIndex = pageMin; pageIndex < std::min( pageMin + pageCount, buffer->getAllocatedPageCount() ); ++pageIndex )
			{
				auto actualSize = std::min( size, buffer->getPageSize() - offset );
				VkBufferMemoryBarrier barrier{ VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER
					, nullptr
					, getAccessFlags( from.access )
					, getAccessFlags( wantedState.access )
					, VK_QUEUE_FAMILY_IGNORED
					, VK_QUEUE_FAMILY_IGNORED
					, buffer->getBuffer( pageIndex )
					, offset
					, actualSize };
				size -= actualSize;
				offset = 0u;

				if ( m_isBatching )
				{
					m_batchedBufferBarriers.push_back( barrier );
					m_batchSrcStages |= getPipelineStageFlags( from.pipelineStage );
					m_batchDstStages |= getPipelineStageFlags( wantedState.pipelineStage );
				}
				else
				{
					resources->vkCmdPipelineBarrier( commandBuffer
						, getPipelineStageFlags( from.pipelineStage )
						, getPipelineStageFlags( wantedState.pipelineStage )
						, VK_DEPENDENCY_BY_REGION_BIT
						, 0u
						, nullptr
						, 1u
						, &barrier
						, 0u
						, nullptr );
				}
			}

			setAccessState( bufferId
				, subresourceRange
				, wantedState );
		}
	}

	void RecordContext::memoryBarrier( VkCommandBuffer commandBuffer
		, BufferId buffer
		, BufferSubresourceRange const & subresourceRange
		, AccessState const & wantedState
		, bool force )
	{
		memoryBarrier( commandBuffer
			, buffer
			, subresourceRange
			, { AccessFlags::eNone, PipelineStageFlags::eBottomOfPipe }
			, wantedState
			, force );
	}

	void RecordContext::memoryBarrier( VkCommandBuffer commandBuffer
		, BufferViewId view
		, AccessState const & wantedState
		, bool force )
	{
		memoryBarrier( commandBuffer
			, view.data->buffer
			, getSubresourceRange( view )
			, wantedState
			, force );
	}

	GraphContext & RecordContext::getContext()const
	{
		return getResources().getContext();
	}

	ContextResourcesCache & RecordContext::getResources()const
	{
		if ( !m_resources )
		{
			Logger::logError( "No resources available." );
			CRG_Exception( "No resources available." );
		}

		return *m_resources;
	}

	void RecordContext::copyImage( VkCommandBuffer commandBuffer
		, uint32_t index
		, ImageViewId srcView
		, ImageViewId dstView
		, Extent2D const & extent
		, ImageLayout finalLayout )
	{
		runImplicitTransition( commandBuffer, index, srcView );
		auto & srcSubresource = getSubresourceRange( srcView );
		auto & dstSubresource = getSubresourceRange( dstView );
		VkImageCopy region{ getSubresourceLayer( srcSubresource ), VkOffset3D{ 0u, 0u, 0u }
			, getSubresourceLayer( dstSubresource ), VkOffset3D{ 0u, 0u, 0u }
		, { extent.width, extent.height, 1u } };
		memoryBarrier( commandBuffer, srcView, makeLayoutState( ImageLayout::eTransferSrc ) );
		memoryBarrier( commandBuffer, dstView, makeLayoutState( ImageLayout::eTransferDst ) );
		auto & resources = getResources();
		resources->vkCmdCopyImage( commandBuffer
			, resources.createImage( srcView.data->image ).getImage(), VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL
			, resources.createImage( dstView.data->image ).getImage(), VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL
			, 1u, &region );

		if ( finalLayout != ImageLayout::eUndefined )
			memoryBarrier( commandBuffer, dstView, makeLayoutState( finalLayout ) );
	}

	void RecordContext::blitImage( VkCommandBuffer commandBuffer
		, uint32_t index
		, ImageViewId srcView
		, ImageViewId dstView
		, Rect2D const & srcRect
		, Rect2D const & dstRect
		, FilterMode filter
		, ImageLayout finalLayout )
	{
		runImplicitTransition( commandBuffer, index, srcView );
		auto & srcSubresource = getSubresourceRange( srcView );
		auto & dstSubresource = getSubresourceRange( dstView );
		memoryBarrier( commandBuffer, srcView, makeLayoutState( ImageLayout::eTransferSrc ) );
		memoryBarrier( commandBuffer, dstView, makeLayoutState( ImageLayout::eTransferDst ) );
		auto & resources = getResources();
		VkImageBlit region{ getSubresourceLayer( srcSubresource ), { VkOffset3D{ srcRect.offset.x, srcRect.offset.y, 0u }, VkOffset3D{ int32_t( srcRect.extent.width ), int32_t( srcRect.extent.height ), 1 } }
			, getSubresourceLayer( dstSubresource ), { VkOffset3D{ dstRect.offset.x, dstRect.offset.y, 0u }, VkOffset3D{ int32_t( dstRect.extent.width ), int32_t( dstRect.extent.height ), 1 } } };
		resources->vkCmdBlitImage( commandBuffer
			, resources.createImage( srcView.data->image ).getImage(), VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL
			, resources.createImage( dstView.data->image ).getImage(), VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL
			, 1u, &region, convert( filter ) );

		if ( finalLayout != ImageLayout::eUndefined )
			memoryBarrier( commandBuffer, dstView, makeLayoutState( finalLayout ) );
	}

	void RecordContext::clearAttachment( VkCommandBuffer commandBuffer
		, ImageViewId dstView
		, ClearColorValue const & clearValue
		, ImageLayout finalLayout )
	{
		auto & resources = getResources();
		memoryBarrier( commandBuffer, dstView, makeLayoutState( ImageLayout::eTransferDst ) );
		auto subresourceRange = convert( getSubresourceRange( dstView ) );
		assert( isColourFormat( getFormat( dstView ) ) );
		auto vkClearValue = convert( clearValue );
		resources->vkCmdClearColorImage( commandBuffer
			, resources.createImage( dstView.data->image ).getImage(), VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL
			, &vkClearValue, 1u, &subresourceRange );

		if ( finalLayout != ImageLayout::eUndefined )
			memoryBarrier( commandBuffer, dstView, makeLayoutState( finalLayout ) );
	}

	void RecordContext::clearAttachment( VkCommandBuffer commandBuffer
		, ImageViewId dstView
		, ClearDepthStencilValue const & clearValue
		, ImageLayout finalLayout )
	{
		auto & resources = getResources();
		memoryBarrier( commandBuffer, dstView, makeLayoutState( ImageLayout::eTransferDst ) );
		auto subresourceRange = convert( getSubresourceRange( dstView ) );
		assert( isDepthOrStencilFormat( getFormat( dstView ) ) );
		auto vkClearValue = convert( clearValue );
		resources->vkCmdClearDepthStencilImage( commandBuffer
			, resources.createImage( dstView.data->image ).getImage(), VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL
			, &vkClearValue, 1u, &subresourceRange );

		if ( finalLayout != ImageLayout::eUndefined )
			memoryBarrier( commandBuffer, dstView, makeLayoutState( finalLayout ) );
	}

	void RecordContext::copyBuffer( VkCommandBuffer commandBuffer
		, uint32_t index
		, BufferViewId srcView
		, BufferViewId dstView
		, DeviceSize srcOffset, DeviceSize dstOffset
		, DeviceSize size
		, AccessState const & finalState )
	{
		runImplicitTransition( commandBuffer, index, srcView );
		if ( srcView != dstView )
		{
			memoryBarrier( commandBuffer, srcView, { AccessFlags::eTransferRead, PipelineStageFlags::eTransfer } );
			memoryBarrier( commandBuffer, dstView, { AccessFlags::eTransferWrite, PipelineStageFlags::eTransfer } );
		}
		else
		{
			memoryBarrier( commandBuffer, dstView, { AccessFlags::eTransferWrite | AccessFlags::eTransferRead, PipelineStageFlags::eTransfer } );
		}

		auto & resources = getResources();
		auto [srcPageMin, srcPageCount] = getBufferPageRange( srcView.data->buffer, { srcOffset, size } );
		auto [dstPageMin, dstPageCount] = getBufferPageRange( dstView.data->buffer, { dstOffset, size } );

		if ( srcPageCount > 1 || dstPageCount > 1 )
		{
			Logger::logError( "RecordContext::copyBuffer - Source [" + srcView.data->name + "] or destination [" + dstView.data->name + "] buffer views have more than one page, this is currently unsupported." );
			return;
		}

		auto srcPageSize = srcView.data->buffer.data->info.size;
		auto dstPageSize = dstView.data->buffer.data->info.size;
		auto srcBuffer = &resources.createBuffer( srcView.data->buffer );
		auto dstBuffer = &resources.createBuffer( dstView.data->buffer );
		VkBufferCopy region{ srcOffset - srcPageMin * srcPageSize, dstOffset - dstPageMin * dstPageSize, size };
		resources->vkCmdCopyBuffer( commandBuffer
			, srcBuffer->getBuffer( srcPageMin )
			, dstBuffer->getBuffer( dstPageMin )
			, 1u, &region );

		if ( finalState != AccessState{} )
			memoryBarrier( commandBuffer, dstView, finalState );
	}

	void RecordContext::clearBuffer( VkCommandBuffer commandBuffer
		, BufferViewId dstView
		, uint32_t clearValue
		, AccessState const & finalState )
	{
		auto & resources = getResources();
		memoryBarrier( commandBuffer, dstView, { AccessFlags::eTransferWrite, PipelineStageFlags::eTransfer } );
		auto subresourceRange = getSubresourceRange( dstView );
		auto [dstPageMin, dstPageCount] = getBufferPageRange( dstView.data->buffer, subresourceRange );
		auto remainingSize = subresourceRange.size;
		auto pageSize = dstView.data->buffer.data->info.size;
		auto buffer = &resources.createBuffer( dstView.data->buffer );

		for ( uint32_t pageIndex = dstPageMin; pageIndex < dstPageMin + dstPageCount; ++pageIndex )
		{
			auto currentPageSize = std::min( pageSize - subresourceRange.offset, remainingSize );
			resources->vkCmdFillBuffer( commandBuffer
				, buffer->getBuffer( pageIndex )
				, subresourceRange.offset, currentPageSize
				, clearValue );
			subresourceRange.offset = 0u;
			remainingSize -= currentPageSize;
		}

		if ( finalState != AccessState{} )
			memoryBarrier( commandBuffer, dstView, finalState );
	}

	RecordContext::ImplicitAction RecordContext::copyImage( ImageViewId srcView
		, ImageViewId dstView
		, Extent2D const & extent
		, ImageLayout finalLayout )
	{
		return [srcView, dstView, extent, finalLayout]( RecordContext & recContext
			, VkCommandBuffer commandBuffer
			, uint32_t index )
		{
			recContext.copyImage( commandBuffer, index, srcView, dstView, extent, finalLayout );
		};
	}

	RecordContext::ImplicitAction RecordContext::blitImage( ImageViewId srcView
		, ImageViewId dstView
		, Rect2D const & srcRect
		, Rect2D const & dstRect
		, FilterMode filter
		, ImageLayout finalLayout )
	{
		return [srcView, dstView, srcRect, dstRect, filter, finalLayout]( RecordContext & recContext
			, VkCommandBuffer commandBuffer
			, uint32_t index )
		{
			recContext.blitImage( commandBuffer, index, srcView, dstView, srcRect, dstRect, filter, finalLayout );
		};
	}

	RecordContext::ImplicitAction RecordContext::clearAttachment( Attachment const & attach
		, ImageLayout finalLayout )
	{
		return [&attach, finalLayout]( RecordContext & recContext
			, VkCommandBuffer commandBuffer
			, uint32_t index )
		{
			auto dstView = attach.view( index );
			if ( isColourFormat( getFormat( dstView ) ) )
				recContext.clearAttachment( commandBuffer, dstView, getClearColorValue( attach.getClearValue() ), finalLayout );
			else
				recContext.clearAttachment( commandBuffer, dstView, getClearDepthStencilValue( attach.getClearValue() ), finalLayout );
		};
	}

	RecordContext::ImplicitAction RecordContext::clearAttachment( ImageViewId dstView
		, ClearColorValue const & clearValue
		, ImageLayout finalLayout )
	{
		return [clearValue, dstView, finalLayout]( RecordContext & recContext
			, VkCommandBuffer commandBuffer
			, [[maybe_unused]] uint32_t index )
			{
				recContext.clearAttachment( commandBuffer, dstView, clearValue, finalLayout );
			};
	}

	RecordContext::ImplicitAction RecordContext::clearAttachment( ImageViewId dstView
		, ClearDepthStencilValue const & clearValue
		, ImageLayout finalLayout )
	{
		return [clearValue, dstView, finalLayout]( RecordContext & recContext
			, VkCommandBuffer commandBuffer
			, [[maybe_unused]] uint32_t index )
			{
				recContext.clearAttachment( commandBuffer, dstView, clearValue, finalLayout );
			};
	}

	RecordContext::ImplicitAction RecordContext::clearBuffer( BufferViewId dstView
		, AccessState const & finalState )
	{
		return clearBuffer( dstView, 0u, finalState );
	}

	RecordContext::ImplicitAction RecordContext::clearBuffer( BufferViewId dstView
		, uint32_t clearValue
		, AccessState const & finalState )
	{
		return [clearValue, dstView, finalState]( RecordContext & recContext
			, VkCommandBuffer commandBuffer
			, [[maybe_unused]] uint32_t index )
			{
				recContext.clearBuffer( commandBuffer, dstView, clearValue, finalState );
			};
	}

	RecordContext::ImplicitAction RecordContext::copyBuffer( BufferViewId srcView
		, BufferViewId dstView
		, DeviceSize srcOffset, DeviceSize dstOffset
		, DeviceSize size
		, AccessState const & finalState )
	{
		return [srcOffset, dstOffset, size, srcView, dstView, finalState]( RecordContext & recContext
			, VkCommandBuffer commandBuffer
			, uint32_t index )
			{
				recContext.copyBuffer( commandBuffer, index, srcView, dstView, srcOffset, dstOffset, size, finalState );
			};
	}

	//************************************************************************************************
}
