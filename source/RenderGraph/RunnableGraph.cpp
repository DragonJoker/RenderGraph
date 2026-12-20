/*
See LICENSE file in root folder.
*/
#include "RenderGraph/RunnableGraph.hpp"
#include "RenderGraph/GraphVisitor.hpp"
#include "RenderGraph/Log.hpp"
#include "RenderGraph/ResourceHandler.hpp"

#include <array>
#include <cassert>
#include <string>
#include <type_traits>
#include <unordered_set>

#pragma warning( push )
#pragma warning( disable: 5262 )
#include <fstream>
#pragma warning( pop )

#pragma GCC diagnostic ignored "-Wnull-dereference"

namespace crg
{
	//************************************************************************************************

	namespace rungrf
	{
		static VkCommandPool createCommandPool( GraphContext & context
			, std::string const & name )
		{
			VkCommandPool result{};

			if ( context.vkCreateCommandPool )
			{
				VkCommandPoolCreateInfo createInfo{ VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO
					, nullptr
					, VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT
					, 0 };
				auto res = context.vkCreateCommandPool( context.device
					, &createInfo
					, context.allocator
					, &result );
				checkVkResult( res, name + " - CommandPool creation" );
				crgRegisterObject( context, name, result );
			}

			return result;
		}

		static void mergeMipRanges( LayerLayoutStates const & nextLayout
			, uint32_t currentLayout
			, MipLayoutStates const & curStates
			, LayerLayoutStates & result )
		{
			if ( auto nextLayerIt = nextLayout.find( currentLayout );
				nextLayerIt != nextLayout.end() )
			{
				auto resLayerIt = result.try_emplace( currentLayout ).first;

				for ( auto & [curLevel, _] : curStates )
				{
					if ( auto nextLevelIt = nextLayerIt->second.find( curLevel );
						nextLevelIt != nextLayerIt->second.end() )
						resLayerIt->second.emplace( *nextLevelIt );
				}
			}
		}

		static LayerLayoutStates mergeRanges( LayerLayoutStatesMap const & nextLayouts
			, LayerLayoutStatesMap::value_type const & currentLayout )
		{
			LayerLayoutStates result;

			if ( auto nextIt = nextLayouts.find( currentLayout.first );
				nextIt != nextLayouts.end() )
			{
				auto & nxtLayout = nextIt->second;

				for ( auto & [curLayout, curStates] : currentLayout.second )
					mergeMipRanges( nxtLayout, curLayout, curStates, result );
			}

			return result;
		}

		static LayerLayoutStatesMap gatherNextImageLayouts( LayerLayoutStatesMap currentLayouts
			, std::vector< RunnablePassPtr >::iterator nextPassIt
			, std::vector< RunnablePassPtr >::iterator endIt )
		{
			LayerLayoutStatesMap result;

			while ( !currentLayouts.empty()
				&& endIt != nextPassIt )
			{
				if ( auto const & nextPass = **nextPassIt;
					nextPass.isEnabled() )
				{
					auto & nextLayouts = nextPass.getImageLayouts();
					LayerLayoutStates layoutStates;
					auto currIt = std::find_if( currentLayouts.begin()
						, currentLayouts.end()
						, [&nextLayouts, &layoutStates]( LayerLayoutStatesMap::value_type const & lookup )
						{
							layoutStates = mergeRanges( nextLayouts, lookup );
							return !layoutStates.empty();
						} );

					if ( currIt != currentLayouts.end() )
					{
						result.try_emplace( currIt->first, layoutStates );
						currentLayouts.erase( currIt );
					}
				}
				
				++nextPassIt;
			}

			return result;
		}

		static PipelineState getNextState( PipelineState currentState
			, std::vector< RunnablePassPtr >::iterator nextPassIt
			, std::vector< RunnablePassPtr >::iterator endIt )
		{
			while ( endIt != nextPassIt
				&& !( *nextPassIt )->isEnabled() )
			{	
				++nextPassIt;
			}

			return ( endIt != nextPassIt && ( *nextPassIt )->isEnabled() )
				? ( *nextPassIt )->getPipelineState()
				: currentState;
		}

		static VkDescriptorType getDescriptorType( BufferAttachment const & attach )
		{
			if ( attach.isUniformView() )
				return VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER;
			if ( attach.isStorageView() )
				return VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER;
			if ( attach.isUniform() )
				return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
			return VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
		}

		static VkDescriptorType getDescriptorType( ImageAttachment const & attach )
		{
			if ( attach.isStorageView() )
				return VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
			return VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
		}

		static WriteDescriptorSet getWrite( ImageAttachment const & attach
			, SamplerDesc const & samplerDesc
			, uint32_t binding
			, uint32_t count
			, uint32_t index
			, RunnableGraph & graph )
		{
			WriteDescriptorSet result{ binding
				, 0u
				, count
				, getDescriptorType( attach ) };
			VkSampler sampler = attach.isSampledView()
				? graph.createSampler( samplerDesc )
				: VkSampler{};
			VkImageLayout layout = attach.isSampledView()
				? VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
				: VK_IMAGE_LAYOUT_GENERAL;
			VkDescriptorImageInfo info{ sampler
				, graph.createImageView( attach.view( index ) )
				, layout };
			result.imageInfo.push_back( info );
			return result;
		}

		static WriteDescriptorSet getWrite( BufferAttachment const & attach
			, uint32_t binding
			, uint32_t count
			, uint32_t index
			, RunnableGraph & graph )
		{
			auto bufferViewId = attach.buffer( index );
			WriteDescriptorSet result{ binding
				, 0u
				, count * bufferViewId.data->buffer.data->maxPages
				, getDescriptorType( attach ) };
			auto subresourceRange = getSubresourceRange( bufferViewId );
			Buffer const & buffer = graph.createBuffer( bufferViewId.data->buffer );

			if ( attach.isView() )
			{
				VkDescriptorBufferInfo info{ buffer.getBuffer()
					, subresourceRange.offset
					, subresourceRange.size };
				result.bufferViewInfo.push_back( info );
				result.texelBufferView.push_back( graph.createBufferView( bufferViewId ) );
			}
			else
			{
				auto remainingSize = uint32_t( subresourceRange.size );
				auto pageSize = uint32_t( bufferViewId.data->buffer.data->info.size );

				// Bind the allocated pages
				for ( uint32_t pageIndex = 0u; pageIndex < bufferViewId.data->buffer.data->allocatedPages; ++pageIndex )
				{
					uint32_t currentSize = std::min( remainingSize, pageSize - uint32_t( subresourceRange.offset ) );
					VkDescriptorBufferInfo info{ buffer.getBuffer( pageIndex )
						, subresourceRange.offset, currentSize };
					result.bufferInfo.push_back( info );
					subresourceRange.offset = 0;
					remainingSize -= currentSize;
				}

				// To prevent validation errors when we don't have enough allocated pages, we need to add dummy descriptors for the remaining pages.
				for ( uint32_t pageIndex = bufferViewId.data->buffer.data->allocatedPages; pageIndex < bufferViewId.data->buffer.data->maxPages; ++pageIndex )
				{
					VkDescriptorBufferInfo info{ buffer.getBuffer( 0u )
						, 0u, pageSize };
					result.bufferInfo.push_back( info );
				}
			}

			return result;
		}
	}

	//************************************************************************************************

	VkQueryPool createQueryPool( GraphContext & context
		, std::string const & name
		, uint32_t passesCount )
	{
		VkQueryPool result{};

		if ( context.vkCreateQueryPool )
		{
			VkQueryPoolCreateInfo createInfo{ VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO
				, nullptr
				, 0u
				, VK_QUERY_TYPE_TIMESTAMP
				, passesCount
				, 0u };
			auto res = context.vkCreateQueryPool( context.device
				, &createInfo
				, context.allocator
				, &result );
			checkVkResult( res, name + " - VkQueryPool creation" );
			crgRegisterObject( context, name, result );
		}

		return result;
	}

	//************************************************************************************************

	RunnableGraph::FrameData::FrameData( GraphContext & ctx
		, VkCommandPool pool
		, std::string const & name )
		: context{ &ctx }
		, commandPool{ pool }
		, fence{ ctx
			, name
			, { VK_STRUCTURE_TYPE_FENCE_CREATE_INFO, nullptr, VK_FENCE_CREATE_SIGNALED_BIT } }
	{
		if ( ctx.vkCreateSemaphore )
		{
			VkSemaphoreCreateInfo createInfo{ VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO
				, nullptr
				, 0u };
			auto res = ctx.vkCreateSemaphore( ctx.device
				, &createInfo
				, ctx.allocator
				, &semaphore );
			checkVkResult( res, name + " - Semaphore creation" );
			crgRegisterObject( ctx, name, semaphore );
		}

		if ( ctx.vkAllocateCommandBuffers )
		{
			VkCommandBufferAllocateInfo allocateInfo{ VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO
				, nullptr
				, commandPool
				, VK_COMMAND_BUFFER_LEVEL_PRIMARY
				, 1u };
			auto res = ctx.vkAllocateCommandBuffers( ctx.device
				, &allocateInfo
				, &commandBuffer );
			checkVkResult( res, name + " - CommandBuffer allocation" );
			crgRegisterObject( ctx, name, commandBuffer );

			VkCommandBufferBeginInfo beginInfo{ VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO
				, nullptr
				, VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT
				, nullptr };
			ctx.vkBeginCommandBuffer( commandBuffer, &beginInfo );
			ctx.vkEndCommandBuffer( commandBuffer );
		}
	}

	RunnableGraph::FrameData::FrameData( FrameData && rhs )noexcept
		: context{ rhs.context }
		, commandPool{ rhs.commandPool }
		, commandBuffer{ rhs.commandBuffer }
		, semaphore{ rhs.semaphore }
		, fence{ std::move( rhs.fence ) }
		, deletions{ std::move( rhs.deletions ) }
		, pending{ rhs.pending }
	{
		rhs.commandBuffer = {};
		rhs.semaphore = {};
		rhs.pending = false;
	}

	RunnableGraph::FrameData::~FrameData()noexcept
	{
		if ( context->vkDestroySemaphore && semaphore )
		{
			crgUnregisterObject( *context, semaphore );
			context->vkDestroySemaphore( context->device
				, semaphore
				, context->allocator );
		}

		if ( context->vkFreeCommandBuffers && commandBuffer )
		{
			crgUnregisterObject( *context, commandBuffer );
			context->vkFreeCommandBuffers( context->device
				, commandPool
				, 1u
				, &commandBuffer );
		}
	}

	//************************************************************************************************

	RunnableGraph::RunnableGraph( FrameGraph & graph
		, GraphNodePtrArray nodes
		, RootNode rootNode
		, GraphContext & context
		, uint32_t maxFramesInFlight )
		: m_graph{ graph }
		, m_context{ context }
		, m_resources{ m_graph.getHandler(), m_context }
		, m_nodes{ std::move( nodes ) }
		, m_rootNode{ std::move( rootNode ) }
		, m_maxFramesInFlight{ std::max( 1u, maxFramesInFlight ) }
		, m_timerQueries{ m_context
			, createQueryPool( m_context, m_graph.getName() + "TimerQueries", uint32_t( ( m_nodes.size() + 1u ) * 2u * FramePassTimer::getQueryCount( m_maxFramesInFlight ) ) )
			, []( GraphContext & ctx, VkQueryPool & object )noexcept
			{
				crgUnregisterObject( ctx, object );
				ctx.vkDestroyQueryPool( ctx.device, object, ctx.allocator );
				object = {};
			} }
		, m_commandPool{ m_context
			, rungrf::createCommandPool( m_context, m_graph.getName() )
			, []( GraphContext & ctx, VkCommandPool & object )noexcept
			{
				crgUnregisterObject( ctx, object );
				ctx.vkDestroyCommandPool( ctx.device, object, ctx.allocator );
				object = {};
			} }
		, m_timer{ context, graph.getName() + "/Graph", TimerScope::eGraph, getTimerQueryPool(), getTimerQueryOffset(), m_maxFramesInFlight }
	{
		auto name = m_graph.getName() + "/Graph";
		m_frames.reserve( m_maxFramesInFlight );

		for ( uint32_t i = 0u; i < m_maxFramesInFlight; ++i )
		{
			m_frames.emplace_back( m_context
				, getCommandPool()
				, ( m_maxFramesInFlight == 1u
					? name
					: name + "/Frame" + std::to_string( i ) ) );
		}

		Logger::logDebug( m_graph.getName() + " - Initialising resources" );

		for ( auto & img : m_graph.m_images )
		{
			m_resources.createImage( img );
		}

		for ( auto & view : m_graph.m_imageViews )
		{
			m_resources.createImageView( view );
		}

		Logger::logDebug( m_graph.getName() + " - Creating runnable passes" );

		for ( auto const & node : m_nodes )
		{
			if ( node->getKind() == GraphNode::Kind::FramePass )
			{
				auto const & renderPassNode = nodeCast< FramePassNode >( *node );
				m_passes.push_back( renderPassNode.getFramePass().createRunnable( m_context
					, *this ) );
			}
		}

		Logger::logDebug( m_graph.getName() + " - Initialising passes" );

		for ( auto const & pass : m_passes )
		{
			if ( pass->isEnabled() )
			{
				pass->initialise( pass->getIndex() );
			}
		}
	}

	RunnableGraph::~RunnableGraph()noexcept
	{
		try
		{
			waitIdle();
		}
		catch ( ... )
		{
			// Nothing to do here
		}

		m_frames.clear();
	}

	void RunnableGraph::waitIdle()
	{
		for ( auto & frame : m_frames )
		{
			if ( frame.pending )
			{
				frame.fence.wait( 0xFFFFFFFFFFFFFFFFULL );
			}

			doReleaseFrame( frame );
		}
	}

	void RunnableGraph::record()
	{
		auto block( m_timer.start() );
		m_states.clear();
		RecordContext & recordContext = getRecordContext();

		for ( auto & dependency : m_graph.getDependencies() )
		{
			recordContext.addStates( dependency->getFinalStates() );
			m_states.try_emplace( dependency
				, dependency->getFinalStates().getIndexState() );
		}

		auto itGraph = m_states.try_emplace( &m_graph ).first;
		itGraph->second.resize( m_passes.size() );

		if ( !m_passes.empty() )
		{
			auto it = itGraph->second.begin();
			auto currPass = m_passes.begin();
			recordContext.setNextPipelineState( ( *currPass )->getPipelineState()
				, ( *currPass )->getImageLayouts() );
			auto nextPass = std::next( currPass );
			auto & frame = m_frames[m_frameIndex];
			// Wait for the GPU to be done with this frame slot (submitted maxFramesInFlight runs ago).
			frame.fence.wait( 0xFFFFFFFFFFFFFFFFULL );
			doReleaseFrame( frame );
			auto commandBuffer = frame.commandBuffer;
			m_context.vkResetCommandBuffer( commandBuffer, 0u );
			VkCommandBufferBeginInfo beginInfo{ VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO
				, nullptr
				, VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT
				, nullptr };
			m_context.vkBeginCommandBuffer( commandBuffer, &beginInfo );
			m_timer.beginPass( commandBuffer, getName(), 0u );

			while ( currPass != m_passes.end() )
			{
				auto const & pass = *currPass;
				++currPass;

				if ( nextPass != m_passes.end() )
				{
					recordContext.setNextPipelineState( rungrf::getNextState( pass->getPipelineState(), nextPass, m_passes.end() )
						, rungrf::gatherNextImageLayouts( pass->getImageLayouts(), nextPass, m_passes.end() ) );
					++nextPass;
				}
				else
				{
					recordContext.setNextPipelineState( pass->getPipelineState()
						, m_graph.getOutputLayoutStates() );
				}

				*it = pass->recordCurrentInto( recordContext, commandBuffer );
				++it;
			}

			m_timer.endPass( commandBuffer );
			m_context.vkEndCommandBuffer( commandBuffer );
		}

		m_graph.registerFinalState( recordContext );
	}

	SemaphoreWaitArray RunnableGraph::run( VkQueue queue )
	{
		return run( SemaphoreWaitArray{}
			, queue );
	}

	SemaphoreWaitArray RunnableGraph::run( SemaphoreWait toWait
		, VkQueue queue )
	{
		return run( ( toWait.semaphore
				? SemaphoreWaitArray{ 1u, toWait }
				: SemaphoreWaitArray{} )
			, queue );
	}

	SemaphoreWaitArray RunnableGraph::run( SemaphoreWaitArray const & toWait
		, VkQueue queue )
	{
		if ( m_maxFramesInFlight > 1u )
		{
			doReleaseFinishedFrames();
		}

		ResourceHandler const & handler = m_graph.getHandler();
		for ( auto & pagedBuffer : handler.getPagedBuffers() )
		{
			pagedBuffer->update();
		}

		record();
		// Reuse member vectors instead of allocating new ones each frame
		m_cachedSemaphores.clear();
		m_cachedDstStageMasks.clear();
		convert( toWait, m_cachedSemaphores, m_cachedDstStageMasks );
		m_timer.notifyPassRender();

		for ( auto const & pass : m_passes )
		{
			pass->notifyPassRender();
		}

		auto & frame = m_frames[m_frameIndex];
		VkSubmitInfo submitInfo{ VK_STRUCTURE_TYPE_SUBMIT_INFO
			, nullptr
			, uint32_t( m_cachedSemaphores.size() )
			, m_cachedSemaphores.data()
			, m_cachedDstStageMasks.data()
			, 1u
			, &frame.commandBuffer
			, 1u
			, &frame.semaphore };
		frame.fence.reset();

		if ( m_maxFramesInFlight == 1u )
		{
			// The previous submission is complete (waited in record()), so the released objects can be destroyed now.
			m_context.delQueue.clear( m_context );
		}
		else
		{
			// Previous frames may still use the released objects:
			// destroy them once this frame's fence is signaled (that implies previous submissions to the queue are complete too).
			m_context.delQueue.moveTo( frame.deletions );
		}

		m_context.vkQueueSubmit( queue
			, 1u
			, &submitInfo
			, frame.fence.getInternal() );
		frame.pending = true;
		m_lastSubmittedFrame = m_frameIndex;
		m_frameIndex = ( m_frameIndex + 1u ) % m_maxFramesInFlight;
		return { SemaphoreWait{ frame.semaphore
			, m_graph.getFinalStates().getCurrPipelineState().pipelineStage } };
	}

	Buffer & RunnableGraph::createBuffer( BufferId const & buffer )
	{
		return m_resources.createBuffer( buffer );
	}

	VkBufferView RunnableGraph::createBufferView( BufferViewId const & view )
	{
		return m_resources.createBufferView( view );
	}

	Image & RunnableGraph::createImage( ImageId const & image )
	{
		return m_resources.createImage( image );
	}

	VkImageView RunnableGraph::createImageView( ImageViewId const & view )
	{
		return m_resources.createImageView( view );
	}

	VkSampler RunnableGraph::createSampler( SamplerDesc const & samplerDesc )
	{
		return m_resources.createSampler( samplerDesc );
	}

	VertexBuffer const & RunnableGraph::createQuadTriVertexBuffer( bool texCoords
		, Texcoord const & config )
	{
		return m_resources.createQuadTriVertexBuffer( texCoords
			, config );
	}

	LayoutState RunnableGraph::getCurrentLayoutState( RecordContext & context
		, ImageId image
		, ImageViewType viewType
		, ImageSubresourceRange range )const
	{
		auto result = context.getLayoutState( image, viewType, range );

		if ( result.layout == ImageLayout::eUndefined )
		{
			// Lookup in graph's external inputs.
			result = m_graph.getInputLayoutState( image, viewType, range );

			if ( result.layout != ImageLayout::eUndefined )
			{
				context.setLayoutState( image, viewType, range, result );
			}
		}

		if ( result.layout == ImageLayout::eUndefined )
		{
			// Lookup in graph's previous final state.
			result = m_graph.getFinalLayoutState( image, viewType, range );

			if ( result.layout != ImageLayout::eUndefined )
			{
				context.setLayoutState( image, viewType, range, result );
			}
		}

		return result;
	}

	LayoutState RunnableGraph::getCurrentLayoutState( RecordContext & context
		, ImageViewId view )const
	{
		return getCurrentLayoutState( context
			, view.data->image
			, view.data->info.viewType
			, getSubresourceRange( view ) );
	}

	LayoutState RunnableGraph::getNextLayoutState( RecordContext const & context
		, crg::RunnablePass const & runnable
		, ImageViewId view )const
	{
		auto result = context.getNextLayoutState( view );

		if ( result.layout == ImageLayout::eUndefined )
		{
			// Next layout undefined means that there is no pass after this one in the graph.
			result = getOutputLayoutState( view );
		}

		if ( result.layout == ImageLayout::eUndefined )
		{
			// Prevent from outputing a ImageLayout::eUndefined anyway.
			result = runnable.getLayoutState( view );
		}

		return result;
	}

	LayoutState RunnableGraph::getOutputLayoutState( ImageViewId view )const
	{
		return m_graph.getOutputLayoutState( view );
	}

	VkDescriptorType RunnableGraph::getDescriptorType( Attachment const & attach )const
	{
		if ( attach.isImage() )
			return rungrf::getDescriptorType( attach.imageAttach );
		return rungrf::getDescriptorType( attach.bufferAttach );
	}

	WriteDescriptorSet RunnableGraph::getDescriptorWrite( Attachment const & attach, uint32_t binding, uint32_t index )
	{
		if ( attach.isImage() )
			return rungrf::getWrite( attach.imageAttach, SamplerDesc{}, binding, 1u, index, *this );
		return rungrf::getWrite( attach.bufferAttach, binding, 1u, index, *this );
	}

	WriteDescriptorSet RunnableGraph::getDescriptorWrite( Attachment const & attach, SamplerDesc const & samplerDesc, uint32_t binding, uint32_t index )
	{
		assert( attach.isImage() );
		return rungrf::getWrite( attach.imageAttach, samplerDesc, binding, 1u, index, *this );
	}

	void RunnableGraph::doReleaseFrame( FrameData & frame )
	{
		frame.pending = false;
		frame.deletions.clear( m_context );
	}

	void RunnableGraph::doReleaseFinishedFrames()
	{
		// Release the deferred deletions of the frames the GPU is already done with,
		// without waiting (helps with graphs that are seldom run).
		for ( auto & frame : m_frames )
		{
			if ( frame.pending
				&& frame.fence.getStatus() == VK_SUCCESS )
			{
				doReleaseFrame( frame );
			}
		}
	}
}
