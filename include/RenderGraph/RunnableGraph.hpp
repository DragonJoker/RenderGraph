/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "GraphContext.hpp"
#include "FrameGraph.hpp"
#include "ResourceHandler.hpp"
#include "RunnablePass.hpp"

namespace crg
{
	/**
	*\brief
	*	Tells how the texture coordinates from the vertex buffer are built.
	*/
	struct Texcoord
	{
		/**
		*\brief
		*	Tells if the U coordinate of UV must be inverted, thus mirroring horizontally the resulting image.
		*/
		bool invertU{ false };
		/**
		*\brief
		*	Tells if the V coordinate of UV must be inverted, thus mirroring vertically the resulting image.
		*/
		bool invertV{ false };
	};
	/**
	*\brief
	*	Default value getter specialisation for Texcoord (no inversion).
	*/
	template<>
	struct DefaultValueGetterT< Texcoord >
	{
		/**
		*\return
		*	The default Texcoord value.
		*/
		static Texcoord get()
		{
			static Texcoord const result{ false, false };
			return result;
		}
	};
	/**
	*\brief
	*	The compiled, runnable version of a FrameGraph.
	*\remarks
	*	Created by FrameGraph::compile(), it owns the Vulkan objects needed to run the graph
	*	(command pool, command buffer, semaphore, fence, timer queries), the context resources cache,
	*	and the runnable passes.
	*	Each frame, run() records the passes commands into a single command buffer and submits it.
	*/
	class RunnableGraph
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\remarks
		*	Creates the Vulkan objects, the graph's images and image views, and the runnable passes,
		*	then initialises the enabled passes.
		*\param[in] graph
		*	The source frame graph.
		*\param[in] nodes
		*	The graph nodes, as built from the frame graph passes.
		*\param[in] rootNode
		*	The root node of the graph.
		*\param[in] context
		*	The context used to create the Vulkan objects.
		*/
		CRG_API RunnableGraph( FrameGraph & graph
			, GraphNodePtrArray nodes
			, RootNode rootNode
			, GraphContext & context );
		CRG_API ~RunnableGraph()noexcept;
		/**
		*\brief
		*	Records the passes commands into the graph's command buffer.
		*\remarks
		*	The final states of the graph dependencies are used as initial states,
		*	and the final states of this recording are registered in the FrameGraph.
		*/
		CRG_API void record();
		/**
		*\brief
		*	Updates the paged buffers, records the graph, and submits it to the given queue.
		*\param[in] queue
		*	The queue receiving the command buffer.
		*\return
		*	The semaphore to wait for, before using the graph's results.
		*/
		CRG_API SemaphoreWaitArray run( VkQueue queue );
		/**
		*\brief
		*	Updates the paged buffers, records the graph, and submits it to the given queue.
		*\param[in] toWait
		*	The semaphore to wait for, before running the graph (ignored if its semaphore is null).
		*\param[in] queue
		*	The queue receiving the command buffer.
		*\return
		*	The semaphore to wait for, before using the graph's results.
		*/
		CRG_API SemaphoreWaitArray run( SemaphoreWait toWait
			, VkQueue queue );
		/**
		*\brief
		*	Updates the paged buffers, records the graph, and submits it to the given queue.
		*\param[in] toWait
		*	The semaphores to wait for, before running the graph.
		*\param[in] queue
		*	The queue receiving the command buffer.
		*\return
		*	The semaphore to wait for, before using the graph's results.
		*/
		CRG_API SemaphoreWaitArray run( SemaphoreWaitArray const & toWait
			, VkQueue queue );
		/**
		*\brief
		*	Creates (or retrieves) the Vulkan buffer for given ID.
		*\param[in] buffer
		*	The buffer ID.
		*\return
		*	The buffer.
		*/
		CRG_API Buffer & createBuffer( BufferId const & buffer );
		/**
		*\brief
		*	Creates (or retrieves) the Vulkan buffer view for given ID.
		*\param[in] view
		*	The buffer view ID.
		*\return
		*	The buffer view.
		*/
		CRG_API VkBufferView createBufferView( BufferViewId const & view );
		/**
		*\brief
		*	Creates (or retrieves) the Vulkan image for given ID.
		*\param[in] image
		*	The image ID.
		*\return
		*	The image.
		*/
		CRG_API Image & createImage( ImageId const & image );
		/**
		*\brief
		*	Creates (or retrieves) the Vulkan image view for given ID.
		*\param[in] view
		*	The image view ID.
		*\return
		*	The image view.
		*/
		CRG_API VkImageView createImageView( ImageViewId const & view );
		/**
		*\brief
		*	Creates (or retrieves) a Vulkan sampler matching the given description.
		*\param[in] samplerDesc
		*	The sampler description.
		*\return
		*	The sampler.
		*/
		CRG_API VkSampler createSampler( SamplerDesc const & samplerDesc );
		/**
		*\brief
		*	Creates (or retrieves) a vertex buffer holding a single triangle covering the whole screen.
		*\param[in] texCoords
		*	\p true to include texture coordinates in the vertices.
		*\param[in] config
		*	The texture coordinates configuration.
		*\return
		*	The vertex buffer.
		*/
		CRG_API VertexBuffer const & createQuadTriVertexBuffer( bool texCoords
			, Texcoord const & config );
		/**
		*\brief
		*	Retrieves the current layout state of an image subresource range.
		*\remarks
		*	Looks up the given record context, then the graph's external inputs, then the graph's previous final states.
		*	If found in one of the latter, the state is registered in the record context.
		*\param[in,out] context
		*	The record context.
		*\param[in] image
		*	The image.
		*\param[in] viewType
		*	The view type used to interpret the range.
		*\param[in] range
		*	The subresource range.
		*\return
		*	The layout state (with an undefined layout if not found).
		*/
		CRG_API LayoutState getCurrentLayoutState( RecordContext & context
			, ImageId image
			, ImageViewType viewType
			, ImageSubresourceRange range )const;
		/**
		*\brief
		*	Retrieves the current layout state of an image view.
		*\param[in,out] context
		*	The record context.
		*\param[in] view
		*	The image view.
		*\return
		*	The layout state (with an undefined layout if not found).
		*/
		CRG_API LayoutState getCurrentLayoutState( RecordContext & context
			, ImageViewId view )const;
		/**
		*\brief
		*	Retrieves the layout state an image view must be in, after the given pass.
		*\remarks
		*	Looks up the layout needed by the next passes, then the graph's output layouts,
		*	and falls back to the layout needed by the given pass.
		*\param[in] context
		*	The record context.
		*\param[in] runnable
		*	The current pass.
		*\param[in] view
		*	The image view.
		*\return
		*	The layout state.
		*/
		CRG_API LayoutState getNextLayoutState( RecordContext const & context
			, crg::RunnablePass const & runnable
			, ImageViewId view )const;
		/**
		*\brief
		*	Retrieves the output layout state of an image view, as registered in the FrameGraph.
		*\param[in] view
		*	The image view.
		*\return
		*	The layout state (with an undefined layout if not registered).
		*/
		CRG_API LayoutState getOutputLayoutState( ImageViewId view )const;
		/**
		*\brief
		*	Retrieves the descriptor type matching the given attachment.
		*\param[in] attach
		*	The attachment.
		*\return
		*	The descriptor type.
		*/
		CRG_API VkDescriptorType getDescriptorType( Attachment const & attach )const;
		/**
		*\brief
		*	Creates a descriptor write for the given attachment, using a default sampler for sampled images.
		*\param[in] attach
		*	The attachment.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] index
		*	The pass index, used to select the attachment's view.
		*\return
		*	The descriptor write.
		*/
		CRG_API WriteDescriptorSet getDescriptorWrite( Attachment const & attach, uint32_t binding, uint32_t index = 0u );
		/**
		*\brief
		*	Creates a descriptor write for the given image attachment.
		*\param[in] attach
		*	The image attachment.
		*\param[in] samplerDesc
		*	The sampler description, used for sampled images.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] index
		*	The pass index, used to select the attachment's view.
		*\return
		*	The descriptor write.
		*/
		CRG_API WriteDescriptorSet getDescriptorWrite( Attachment const & attach, SamplerDesc const & samplerDesc, uint32_t binding, uint32_t index = 0u );
		/**
		*\brief
		*	Creates a descriptor write for the given attachment, using a default sampler for sampled images.
		*\tparam EnumT
		*	An enum type, convertible to uint32_t.
		*\param[in] attach
		*	The attachment.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] index
		*	The pass index, used to select the attachment's view.
		*\return
		*	The descriptor write.
		*/
		template< typename EnumT >
		WriteDescriptorSet getDescriptorWriteT( Attachment const & attach, EnumT binding, uint32_t index = 0u )
		{
			return getDescriptorWrite( attach, uint32_t( binding ), index );
		}
		/**
		*\brief
		*	Creates a descriptor write for the given image attachment.
		*\tparam EnumT
		*	An enum type, convertible to uint32_t.
		*\param[in] attach
		*	The image attachment.
		*\param[in] samplerDesc
		*	The sampler description, used for sampled images.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] index
		*	The pass index, used to select the attachment's view.
		*\return
		*	The descriptor write.
		*/
		template< typename EnumT >
		WriteDescriptorSet getDescriptorWriteT( Attachment const & attach, SamplerDesc const & samplerDesc, EnumT binding, uint32_t index = 0u )
		{
			return getDescriptorWrite( attach, samplerDesc, uint32_t( binding ), index );
		}
		/**
		*\return
		*	The root node of the nodes graph.
		*/
		ConstGraphAdjacentNode getNodeGraph()const noexcept
		{
			return &m_rootNode;
		}
		/**
		*\return
		*	The graph name.
		*/
		std::string const & getName()const noexcept
		{
			return m_graph.getName();
		}
		/**
		*\return
		*	The command pool used to allocate the graph and passes command buffers.
		*/
		VkCommandPool getCommandPool()const noexcept
		{
			return m_commandPool.object;
		}
		/**
		*\return
		*	The timestamp queries pool, shared by the graph and passes timers.
		*/
		VkQueryPool getTimerQueryPool()const noexcept
		{
			return m_timerQueries.object;
		}
		/**
		*\return
		*	The offset of the next available query in the timer queries pool.
		*/
		uint32_t & getTimerQueryOffset()noexcept
		{
			return m_timerQueryOffset;
		}
		/**
		*\return
		*	The resources cache for this graph's context.
		*/
		ContextResourcesCache & getResources()noexcept
		{
			return m_resources;
		}
		/**
		*\return
		*	The fence signaled when the graph submission is complete.
		*/
		Fence & getFence()noexcept
		{
			return m_fence;
		}
		/**
		*\return
		*	The fence signaled when the graph submission is complete.
		*/
		Fence const & getFence()const noexcept
		{
			return m_fence;
		}
		/**
		*\return
		*	The graph timer.
		*/
		FramePassTimer const & getTimer()const noexcept
		{
			return m_timer;
		}
		/**
		*\return
		*	The graph timer.
		*/
		FramePassTimer & getTimer()noexcept
		{
			return m_timer;
		}
		/**
		*\return
		*	The graph context.
		*/
		GraphContext & getContext()const noexcept
		{
			return m_context;
		}

	private:
		RecordContext & getRecordContext()
		{
			if ( !m_recordContext )
				m_recordContext = std::make_unique< RecordContext >( m_resources );
			else
				m_recordContext->reset();
			return *m_recordContext;
		}

	private:
		FrameGraph & m_graph;
		GraphContext & m_context;
		ContextResourcesCache m_resources;
		GraphNodePtrArray m_nodes;
		RootNode m_rootNode;
		ContextObjectT< VkQueryPool > m_timerQueries;
		uint32_t m_timerQueryOffset{};
		ContextObjectT< VkCommandPool > m_commandPool;
		std::vector< RunnablePassPtr > m_passes;
		RecordContext::GraphIndexMap m_states;
		VkCommandBuffer m_commandBuffer{};
		VkSemaphore m_semaphore{};
		Fence m_fence;
		FramePassTimer m_timer;
		std::unique_ptr< RecordContext > m_recordContext;
		// Reusable buffers to avoid per-frame allocations
		mutable std::vector< VkSemaphore > m_cachedSemaphores;
		mutable std::vector< VkPipelineStageFlags > m_cachedDstStageMasks;
	};
}
