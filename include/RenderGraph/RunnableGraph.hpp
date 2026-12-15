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
		*\param maxFramesInFlight
		*	The maximum number of frames that can be in flight (clamped to at least 1).
		*	Each frame in flight gets its own command buffer, fence and signal semaphore,
		*	so run() only waits for the frame submitted maxFramesInFlight runs ago.
		*/
		CRG_API RunnableGraph( FrameGraph & graph
			, GraphNodePtrArray nodes
			, RootNode rootNode
			, GraphContext & context
			, uint32_t maxFramesInFlight = 1u );
		CRG_API ~RunnableGraph()noexcept;
		/**
		*\brief
		*	Records the passes commands for the current frame.
		*\remarks
		*	Waits for the GPU to be done with the current frame's previous submission.
		*	The final states of the graph dependencies are used as initial states,
		*	and the final states of this recording are registered in the FrameGraph.
		*/
		CRG_API void record();
		/**
		*\brief
		*	Waits for all submitted frames to complete, and runs their pending deletions.
		*\remarks
		*	Called by the destructor.
		*	Call it before destroying or modifying resources that submitted frames may still use.
		*/
		CRG_API void waitIdle();
		/**
		*\brief
		*	Updates the paged buffers, records the graph, and submits it to the given queue.
		*\remarks
		*	Uses the current frame in flight slot (see getFrameIndex()), waiting only for that slot's previous submission,
		*	then moves to the next slot.
		*\param[in] queue
		*	The queue receiving the command buffer.
		*\return
		*	The semaphore to wait for, before using the graph's results (owned by the submitted frame in flight).
		*/
		CRG_API SemaphoreWaitArray run( VkQueue queue );
		/**
		*\brief
		*	Updates the paged buffers, records the graph, and submits it to the given queue.
		*\remarks
		*	Uses the current frame in flight slot (see getFrameIndex()), waiting only for that slot's previous submission,
		*	then moves to the next slot.
		*\param[in] toWait
		*	The semaphore to wait for, before running the graph (ignored if its semaphore is null).
		*\param[in] queue
		*	The queue receiving the command buffer.
		*\return
		*	The semaphore to wait for, before using the graph's results (owned by the submitted frame in flight).
		*/
		CRG_API SemaphoreWaitArray run( SemaphoreWait toWait
			, VkQueue queue );
		/**
		*\brief
		*	Updates the paged buffers, records the graph, and submits it to the given queue.
		*\remarks
		*	Uses the current frame in flight slot (see getFrameIndex()), waiting only for that slot's previous submission,
		*	then moves to the next slot.
		*\param[in] toWait
		*	The semaphores to wait for, before running the graph.
		*\param[in] queue
		*	The queue receiving the command buffer.
		*\return
		*	The semaphore to wait for, before using the graph's results (owned by the submitted frame in flight).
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
		*	The fence of the last submitted frame.
		*/
		Fence & getFence()noexcept
		{
			return m_frames[m_lastSubmittedFrame].fence;
		}
		/**
		*\return
		*	The fence of the last submitted frame.
		*/
		Fence const & getFence()const noexcept
		{
			return m_frames[m_lastSubmittedFrame].fence;
		}
		/**
		*\return
		*	The fence of given frame in flight.
		*/
		Fence & getFence( uint32_t frameIndex )noexcept
		{
			return m_frames[frameIndex % getMaxFramesInFlight()].fence;
		}
		/**
		*\return
		*	The maximum number of frames in flight.
		*/
		uint32_t getMaxFramesInFlight()const noexcept
		{
			return m_maxFramesInFlight;
		}
		/**
		*\return
		*	The index of the frame in flight slot that the next record()/run() will use, in [0, getMaxFramesInFlight()[.
		*	Can be used by the client to select its per-frame resources (host written uniform buffers, for example).
		*/
		uint32_t getFrameIndex()const noexcept
		{
			return m_frameIndex;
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
		struct FrameData
		{
			FrameData( GraphContext & context
				, VkCommandPool commandPool
				, std::string const & name );
			FrameData( FrameData && rhs )noexcept;
			FrameData( FrameData const & ) = delete;
			FrameData & operator=( FrameData const & ) = delete;
			FrameData & operator=( FrameData && )noexcept = delete;
			~FrameData()noexcept;

			GraphContext * context;
			VkCommandPool commandPool{};
			VkCommandBuffer commandBuffer{};
			VkSemaphore semaphore{};
			Fence fence;
			// Objects released while this frame was recorded, destroyed once its fence is signaled.
			DeletionQueue deletions;
			// true between submission and the moment the CPU knows the fence is signaled.
			bool pending{};
		};

	private:
		void doReleaseFrame( FrameData & frame );
		void doReleaseFinishedFrames();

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
		uint32_t m_maxFramesInFlight;
		ContextObjectT< VkQueryPool > m_timerQueries;
		uint32_t m_timerQueryOffset{};
		ContextObjectT< VkCommandPool > m_commandPool;
		std::vector< RunnablePassPtr > m_passes;
		RecordContext::GraphIndexMap m_states;
		std::vector< FrameData > m_frames;
		uint32_t m_frameIndex{};
		uint32_t m_lastSubmittedFrame{};
		FramePassTimer m_timer;
		std::unique_ptr< RecordContext > m_recordContext;
		// Reusable buffers to avoid per-frame allocations
		mutable std::vector< VkSemaphore > m_cachedSemaphores;
		mutable std::vector< VkPipelineStageFlags > m_cachedDstStageMasks;
	};
}
