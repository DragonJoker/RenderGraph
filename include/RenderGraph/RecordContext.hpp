/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "Attachment.hpp"
#include "LayerLayoutStatesHandler.hpp"

#include <functional>
#include <map>
#include <vector>

namespace crg
{
	/**
	*\brief
	*	The context used while recording a graph.
	*\remarks
	*	It tracks the current layout states of the images, and the current access states of the buffers,
	*	in order to emit the needed memory barriers.
	*	It also tracks the pipeline states of the previous, current and next passes,
	*	and the implicit transitions registered by the passes.
	*/
	class RecordContext
	{
	public:
		/**
		*\brief
		*	An array of pass indices.
		*/
		using PassIndexArray = std::vector< uint32_t >;
		/**
		*\brief
		*	The pass indices, per frame graph.
		*/
		using GraphIndexMap = std::map< FrameGraph const *, PassIndexArray >;
		/**
		*\brief
		*	An action recorded into a command buffer, receives the record context, the command buffer and the pass index.
		*/
		using ImplicitAction = std::function< void( RecordContext &, VkCommandBuffer, uint32_t ) >;
		/**
		*\brief
		*	An implicit transition on an image view.
		*\remarks
		*	When a pass prepares the view, the action is run if the registering pass is disabled.
		*/
		struct ImplicitImageTransition
		{
			/**
			*\brief
			*	The pass which registered the transition.
			*/
			RunnablePass const * pass;
			/**
			*\brief
			*	The target view.
			*/
			ImageViewId view;
			/**
			*\brief
			*	The action to run.
			*/
			ImplicitAction action;
		};
		/**
		*\brief
		*	An implicit transition on a buffer view.
		*\remarks
		*	When a pass prepares the view, the action is run if the registering pass is disabled.
		*/
		struct ImplicitBufferTransition
		{
			/**
			*\brief
			*	The pass which registered the transition.
			*/
			RunnablePass const * pass;
			/**
			*\brief
			*	The target view.
			*/
			BufferViewId view;
			/**
			*\brief
			*	The action to run.
			*/
			ImplicitAction action;
		};

	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] resources
		*	The resources cache, used to retrieve the Vulkan resources while recording.
		*/
		CRG_API explicit RecordContext( ContextResourcesCache & resources );
		/**
		*\brief
		*	Constructor, for a context that only tracks states.
		*\remarks
		*	Such a context has no resources cache, so it can't record commands
		*	(getResources() and getContext() throw).
		*\param[in] handler
		*	The resource handler.
		*/
		CRG_API explicit RecordContext( ResourceHandler & handler );
		/**
		*\name	Lifetime
		*/
		//@{
		/**
		*\brief
		*	Clears all the states (keeps the allocated memory).
		*/
		CRG_API void reset();
		//@}
		/**
		*\name	States
		*/
		//@{
		/**
		*\brief
		*	Adds the states of another context.
		*\remarks
		*	Existing states are not overwritten.
		*\param[in] data
		*	The other context.
		*/
		CRG_API void addStates( RecordContext const & data );
		/**
		*\name	Pipeline
		*/
		//@{
		/**
		*\brief
		*	Moves to the next pass: the current pipeline state becomes the previous one,
		*	the next becomes the current one, and the given state becomes the next one.
		*\param[in] state
		*	The pipeline state of the next pass.
		*\param[in] imageLayouts
		*	The image layouts needed by the next passes.
		*/
		CRG_API void setNextPipelineState( PipelineState const & state
			, LayerLayoutStatesMap const & imageLayouts );
		//@}
		/**
		*\name	Images
		*/
		//@{
		/**
		*\brief
		*	Sets the layout state of an image view.
		*\param[in] view
		*	The image view.
		*\param[in] layoutState
		*	The layout state.
		*/
		CRG_API void setLayoutState( crg::ImageViewId view
			, LayoutState const & layoutState );
		/**
		*\brief
		*	Retrieves the layout state of an image view.
		*\param[in] view
		*	The image view.
		*\return
		*	The layout state (with an undefined layout if unknown).
		*/
		CRG_API LayoutState getLayoutState( ImageViewId view )const;
		/**
		*\brief
		*	Sets the layout state of an image subresource range.
		*\param[in] image
		*	The image.
		*\param[in] viewType
		*	The view type used to interpret the range.
		*\param[in] subresourceRange
		*	The subresource range.
		*\param[in] layoutState
		*	The layout state.
		*/
		CRG_API void setLayoutState( ImageId image
			, ImageViewType viewType
			, ImageSubresourceRange const & subresourceRange
			, LayoutState const & layoutState );
		/**
		*\brief
		*	Retrieves the layout state of an image subresource range.
		*\param[in] image
		*	The image.
		*\param[in] viewType
		*	The view type used to interpret the range.
		*\param[in] subresourceRange
		*	The subresource range.
		*\return
		*	The layout state (with an undefined layout if unknown).
		*/
		CRG_API LayoutState getLayoutState( ImageId image
			, ImageViewType viewType
			, ImageSubresourceRange const & subresourceRange )const;
		/**
		*\brief
		*	Retrieves the layout state the next passes need an image view to be in.
		*\param[in] view
		*	The image view.
		*\return
		*	The layout state (with an undefined layout if not used by the next passes).
		*/
		CRG_API LayoutState getNextLayoutState( ImageViewId view )const;
		/**
		*\brief
		*	Retrieves the layout state the next passes need an image subresource range to be in.
		*\param[in] image
		*	The image.
		*\param[in] viewType
		*	The view type used to interpret the range.
		*\param[in] subresourceRange
		*	The subresource range.
		*\return
		*	The layout state (with an undefined layout if not used by the next passes).
		*/
		CRG_API LayoutState getNextLayoutState( ImageId image
			, ImageViewType viewType
			, ImageSubresourceRange const & subresourceRange )const;
		/**
		*\brief
		*	Registers an implicit transition for an image view.
		*\param[in] pass
		*	The registering pass.
		*\param[in] view
		*	The target view.
		*\param[in] action
		*	The action to run, if the registering pass is disabled when the view is used.
		*/
		CRG_API void registerImplicitTransition( RunnablePass const & pass
			, crg::ImageViewId view
			, ImplicitAction action = []( RecordContext const &, VkCommandBuffer, uint32_t ){} );
		/**
		*\brief
		*	Registers an implicit transition for a buffer view.
		*\param[in] pass
		*	The registering pass.
		*\param[in] view
		*	The target view.
		*\param[in] action
		*	The action to run, if the registering pass is disabled when the view is used.
		*/
		CRG_API void registerImplicitTransition( RunnablePass const & pass
			, crg::BufferViewId view
			, ImplicitAction action = []( RecordContext const &, VkCommandBuffer, uint32_t ){} );
		/**
		*\brief
		*	Registers an implicit transition for an image view.
		*\param[in] transition
		*	The transition.
		*/
		CRG_API void registerImplicitTransition( ImplicitImageTransition transition );
		/**
		*\brief
		*	Registers an implicit transition for a buffer view.
		*\param[in] transition
		*	The transition.
		*/
		CRG_API void registerImplicitTransition( ImplicitBufferTransition transition );
		/**
		*\brief
		*	Consumes the implicit transition registered for the given image view, if any.
		*\remarks
		*	The transition is removed, and its action is run only if the registering pass is disabled.
		*\param[in] commandBuffer
		*	The command buffer receiving the commands.
		*\param[in] index
		*	The pass index.
		*\param[in] view
		*	The image view.
		*/
		CRG_API void runImplicitTransition( VkCommandBuffer commandBuffer
			, uint32_t index
			, crg::ImageViewId view );
		/**
		*\brief
		*	Consumes the implicit transition registered for the given buffer view, if any.
		*\remarks
		*	The transition is removed, and its action is run only if the registering pass is disabled.
		*\param[in] commandBuffer
		*	The command buffer receiving the commands.
		*\param[in] index
		*	The pass index.
		*\param[in] view
		*	The buffer view.
		*/
		CRG_API void runImplicitTransition( VkCommandBuffer commandBuffer
			, uint32_t index
			, crg::BufferViewId view );
		//@}
		/**
		*\name	Buffers
		*/
		//@{
		/**
		*\brief
		*	Sets the access state of a buffer view.
		*\remarks
		*	Access states are currently tracked per buffer, not per range.
		*\param[in] buffer
		*	The buffer view.
		*\param[in] accessState
		*	The access state.
		*/
		CRG_API void setAccessState( BufferViewId buffer
			, AccessState const & accessState );
		/**
		*\brief
		*	Retrieves the access state of a buffer view.
		*\param[in] view
		*	The buffer view.
		*\return
		*	The access state (no access, bottom of pipe stage, if unknown).
		*/
		CRG_API AccessState getAccessState( BufferViewId view )const;
		/**
		*\brief
		*	Sets the access state of a buffer range.
		*\remarks
		*	Access states are currently tracked per buffer, the range is ignored.
		*\param[in] buffer
		*	The buffer.
		*\param[in] subresourceRange
		*	The range.
		*\param[in] accessState
		*	The access state.
		*/
		CRG_API void setAccessState( BufferId buffer
			, BufferSubresourceRange const & subresourceRange
			, AccessState const & accessState );
		/**
		*\brief
		*	Retrieves the access state of a buffer range.
		*\remarks
		*	Access states are currently tracked per buffer, the range is ignored.
		*\param[in] buffer
		*	The buffer.
		*\param[in] subresourceRange
		*	The range.
		*\return
		*	The access state (no access, bottom of pipe stage, if unknown).
		*/
		CRG_API AccessState const & getAccessState( BufferId buffer
			, BufferSubresourceRange const & subresourceRange )const;
		//@}
		//@}
		/**
		*\name	Memory barriers
		*/
		//@{
		/**
		*\brief
		*	Starts batching the memory barriers: they are stored instead of being recorded.
		*/
		CRG_API void beginBatchBarriers();
		/**
		*\brief
		*	Records the batched memory barriers in a single pipeline barrier, and stops batching.
		*\param[in] commandBuffer
		*	The command buffer receiving the barrier.
		*/
		CRG_API void flushBatchBarriers( VkCommandBuffer commandBuffer );
		/**
		*\name	Images
		*\remarks
		*	A barrier is recorded if \p force is \p true, or if the current layout or pipeline stage
		*	differs from the wanted one (and the wanted layout is not undefined).
		*	If the current layout is unknown, the given initial layout is used instead.
		*	The tracked state is then updated.
		*/
		//@{
		/**
		*\brief
		*	Records a memory barrier for an image view.
		*\param[in] commandBuffer
		*	The command buffer receiving the barrier.
		*\param[in] view
		*	The image view.
		*\param[in] initialLayout
		*	The layout to use if the current layout is unknown.
		*\param[in] wantedState
		*	The wanted layout state.
		*\param[in] force
		*	\p true to record the barrier even if the state doesn't change.
		*/
		CRG_API void memoryBarrier( VkCommandBuffer commandBuffer
			, ImageViewId const & view
			, ImageLayout initialLayout
			, LayoutState const & wantedState
			, bool force = false );
		/**
		*\brief
		*	Records a memory barrier for an image subresource range.
		*\param[in] commandBuffer
		*	The command buffer receiving the barrier.
		*\param[in] image
		*	The image.
		*\param[in] subresourceRange
		*	The subresource range.
		*\param[in] initialLayout
		*	The layout to use if the current layout is unknown.
		*\param[in] wantedState
		*	The wanted layout state.
		*\param[in] force
		*	\p true to record the barrier even if the state doesn't change.
		*/
		CRG_API void memoryBarrier( VkCommandBuffer commandBuffer
			, ImageId const & image
			, ImageSubresourceRange const & subresourceRange
			, ImageLayout initialLayout
			, LayoutState const & wantedState
			, bool force = false );
		/**
		*\brief
		*	Records a memory barrier for an image subresource range.
		*\param[in] commandBuffer
		*	The command buffer receiving the barrier.
		*\param[in] image
		*	The image.
		*\param[in] viewType
		*	The view type used to interpret the range.
		*\param[in] subresourceRange
		*	The subresource range.
		*\param[in] initialLayout
		*	The layout to use if the current layout is unknown.
		*\param[in] wantedState
		*	The wanted layout state.
		*\param[in] force
		*	\p true to record the barrier even if the state doesn't change.
		*/
		CRG_API void memoryBarrier( VkCommandBuffer commandBuffer
			, ImageId const & image
			, ImageViewType viewType
			, ImageSubresourceRange const & subresourceRange
			, ImageLayout initialLayout
			, LayoutState const & wantedState
			, bool force = false );
		/**
		*\brief
		*	Records a memory barrier for an image view, from its current layout state.
		*\param[in] commandBuffer
		*	The command buffer receiving the barrier.
		*\param[in] view
		*	The image view.
		*\param[in] wantedState
		*	The wanted layout state.
		*\param[in] force
		*	\p true to record the barrier even if the state doesn't change.
		*/
		CRG_API void memoryBarrier( VkCommandBuffer commandBuffer
			, ImageViewId const & view
			, LayoutState const & wantedState
			, bool force = false );
		/**
		*\brief
		*	Records a memory barrier for an image subresource range, from its current layout state.
		*\param[in] commandBuffer
		*	The command buffer receiving the barrier.
		*\param[in] image
		*	The image.
		*\param[in] subresourceRange
		*	The subresource range.
		*\param[in] wantedState
		*	The wanted layout state.
		*\param[in] force
		*	\p true to record the barrier even if the state doesn't change.
		*/
		CRG_API void memoryBarrier( VkCommandBuffer commandBuffer
			, ImageId const & image
			, ImageSubresourceRange const & subresourceRange
			, LayoutState const & wantedState
			, bool force = false );
		/**
		*\brief
		*	Records a memory barrier for an image subresource range, from its current layout state.
		*\param[in] commandBuffer
		*	The command buffer receiving the barrier.
		*\param[in] image
		*	The image.
		*\param[in] viewType
		*	The view type used to interpret the range.
		*\param[in] subresourceRange
		*	The subresource range.
		*\param[in] wantedState
		*	The wanted layout state.
		*\param[in] force
		*	\p true to record the barrier even if the state doesn't change.
		*/
		CRG_API void memoryBarrier( VkCommandBuffer commandBuffer
			, ImageId const & image
			, ImageViewType viewType
			, ImageSubresourceRange const & subresourceRange
			, LayoutState const & wantedState
			, bool force = false );
		//@}
		/**
		*\name	Buffers
		*\remarks
		*	A barrier is recorded if \p force is \p true, or if the current access or pipeline stage
		*	differs from the wanted one.
		*	If the current state is unknown, the given initial state is used instead.
		*	The tracked state is then updated.
		*/
		//@{
		/**
		*\brief
		*	Records a memory barrier for a buffer range.
		*\param[in] commandBuffer
		*	The command buffer receiving the barrier.
		*\param[in] buffer
		*	The buffer.
		*\param[in] subresourceRange
		*	The range.
		*\param[in] initialState
		*	The access state to use if the current state is unknown.
		*\param[in] wantedState
		*	The wanted access state.
		*\param[in] force
		*	\p true to record the barrier even if the state doesn't change.
		*/
		CRG_API void memoryBarrier( VkCommandBuffer commandBuffer
			, BufferId buffer
			, BufferSubresourceRange const & subresourceRange
			, AccessState const & initialState
			, AccessState const & wantedState
			, bool force = false );
		/**
		*\brief
		*	Records a memory barrier for a buffer view.
		*\param[in] commandBuffer
		*	The command buffer receiving the barrier.
		*\param[in] view
		*	The buffer view.
		*\param[in] initialState
		*	The access state to use if the current state is unknown.
		*\param[in] wantedState
		*	The wanted access state.
		*\param[in] force
		*	\p true to record the barrier even if the state doesn't change.
		*/
		CRG_API void memoryBarrier( VkCommandBuffer commandBuffer
			, BufferViewId view
			, AccessState const & initialState
			, AccessState const & wantedState
			, bool force = false );
		/**
		*\brief
		*	Records a memory barrier for a buffer range, from its current access state.
		*\param[in] commandBuffer
		*	The command buffer receiving the barrier.
		*\param[in] buffer
		*	The buffer.
		*\param[in] subresourceRange
		*	The range.
		*\param[in] wantedState
		*	The wanted access state.
		*\param[in] force
		*	\p true to record the barrier even if the state doesn't change.
		*/
		CRG_API void memoryBarrier( VkCommandBuffer commandBuffer
			, BufferId buffer
			, BufferSubresourceRange const & subresourceRange
			, AccessState const & wantedState
			, bool force = false );
		/**
		*\brief
		*	Records a memory barrier for a buffer view, from its current access state.
		*\param[in] commandBuffer
		*	The command buffer receiving the barrier.
		*\param[in] view
		*	The buffer view.
		*\param[in] wantedState
		*	The wanted access state.
		*\param[in] force
		*	\p true to record the barrier even if the state doesn't change.
		*/
		CRG_API void memoryBarrier( VkCommandBuffer commandBuffer
			, BufferViewId view
			, AccessState const & wantedState
			, bool force = false );
		//@}
		//@}
		/**
		*\return
		*	The graph context (throws if the record context has no resources cache).
		*/
		CRG_API GraphContext & getContext()const;
		/**
		*\return
		*	The resources cache (throws if the record context has none).
		*/
		CRG_API ContextResourcesCache & getResources()const;
		/**
		*\return
		*	The graph context, to access its Vulkan functions.
		*/
		GraphContext * operator->()const
		{
			return &getContext();
		}
		/**
		*\brief
		*	Records a copy from an image view to another.
		*\remarks
		*	Runs the source view's implicit transition, transitions the views to transfer layouts,
		*	then copies the given extent, from offset (0, 0).
		*\param[in] commandBuffer
		*	The command buffer receiving the commands.
		*\param[in] index
		*	The pass index.
		*\param[in] srcView
		*	The source view.
		*\param[in] dstView
		*	The destination view.
		*\param[in] extent
		*	The copied extent.
		*\param[in] finalLayout
		*	The layout the destination view is transitioned to after the copy (no transition if undefined).
		*/
		CRG_API void copyImage( VkCommandBuffer commandBuffer
			, uint32_t index
			, ImageViewId srcView
			, ImageViewId dstView
			, Extent2D const & extent
			, ImageLayout finalLayout = ImageLayout::eUndefined );
		/**
		*\brief
		*	Records a blit from an image view to another.
		*\remarks
		*	Runs the source view's implicit transition, transitions the views to transfer layouts, then blits.
		*\param[in] commandBuffer
		*	The command buffer receiving the commands.
		*\param[in] index
		*	The pass index.
		*\param[in] srcView
		*	The source view.
		*\param[in] dstView
		*	The destination view.
		*\param[in] srcRect
		*	The source area.
		*\param[in] dstRect
		*	The destination area.
		*\param[in] filter
		*	The filter applied if the blit is scaled.
		*\param[in] finalLayout
		*	The layout the destination view is transitioned to after the blit (no transition if undefined).
		*/
		CRG_API void blitImage( VkCommandBuffer commandBuffer
			, uint32_t index
			, ImageViewId srcView
			, ImageViewId dstView
			, Rect2D const & srcRect
			, Rect2D const & dstRect
			, FilterMode filter
			, ImageLayout finalLayout = ImageLayout::eUndefined );
		/**
		*\brief
		*	Records the clear of a colour image view.
		*\param[in] commandBuffer
		*	The command buffer receiving the commands.
		*\param[in] dstView
		*	The cleared view.
		*\param[in] clearValue
		*	The clear colour.
		*\param[in] finalLayout
		*	The layout the view is transitioned to after the clear (no transition if undefined).
		*/
		CRG_API void clearAttachment( VkCommandBuffer commandBuffer
			, ImageViewId dstView
			, ClearColorValue const & clearValue
			, ImageLayout finalLayout = ImageLayout::eUndefined );
		/**
		*\brief
		*	Records the clear of a depth and/or stencil image view.
		*\param[in] commandBuffer
		*	The command buffer receiving the commands.
		*\param[in] dstView
		*	The cleared view.
		*\param[in] clearValue
		*	The clear depth and stencil values.
		*\param[in] finalLayout
		*	The layout the view is transitioned to after the clear (no transition if undefined).
		*/
		CRG_API void clearAttachment( VkCommandBuffer commandBuffer
			, ImageViewId dstView
			, ClearDepthStencilValue const & clearValue
			, ImageLayout finalLayout = ImageLayout::eUndefined );
		/**
		*\brief
		*	Records a copy from a buffer view to another.
		*\remarks
		*	Runs the source view's implicit transition, transitions the views to transfer accesses, then copies.
		*	Copies spanning more than one page are not supported (an error is logged).
		*\param[in] commandBuffer
		*	The command buffer receiving the commands.
		*\param[in] index
		*	The pass index.
		*\param[in] srcView
		*	The source view.
		*\param[in] dstView
		*	The destination view (can be the source view).
		*\param[in] srcOffset
		*	The offset in the source buffer.
		*\param[in] dstOffset
		*	The offset in the destination buffer.
		*\param[in] size
		*	The copied size.
		*\param[in] finalState
		*	The access state the destination view is transitioned to after the copy (no transition if default).
		*/
		CRG_API void copyBuffer( VkCommandBuffer commandBuffer
			, uint32_t index
			, BufferViewId srcView
			, BufferViewId dstView
			, DeviceSize srcOffset, DeviceSize dstOffset
			, DeviceSize size
			, AccessState const & finalState = {} );
		/**
		*\brief
		*	Records the fill of a buffer view with a value.
		*\param[in] commandBuffer
		*	The command buffer receiving the commands.
		*\param[in] dstView
		*	The cleared view.
		*\param[in] clearValue
		*	The value written in each 32 bits word.
		*\param[in] finalState
		*	The access state the view is transitioned to after the clear (no transition if default).
		*/
		CRG_API void clearBuffer( VkCommandBuffer commandBuffer
			, BufferViewId dstView
			, uint32_t clearValue
			, AccessState const & finalState = {} );
		/**
		*\brief
		*	Creates an action calling copyImage().
		*\param[in] srcView
		*	The source view.
		*\param[in] dstView
		*	The destination view.
		*\param[in] extent
		*	The copied extent.
		*\param[in] finalLayout
		*	The layout the destination view is transitioned to after the copy (no transition if undefined).
		*\return
		*	The action.
		*/
		CRG_API static ImplicitAction copyImage( ImageViewId srcView
			, ImageViewId dstView
			, Extent2D const & extent
			, ImageLayout finalLayout = ImageLayout::eUndefined );
		/**
		*\brief
		*	Creates an action calling blitImage().
		*\param[in] srcView
		*	The source view.
		*\param[in] dstView
		*	The destination view.
		*\param[in] srcRect
		*	The source area.
		*\param[in] dstRect
		*	The destination area.
		*\param[in] filter
		*	The filter applied if the blit is scaled.
		*\param[in] finalLayout
		*	The layout the destination view is transitioned to after the blit (no transition if undefined).
		*\return
		*	The action.
		*/
		CRG_API static ImplicitAction blitImage( ImageViewId srcView
			, ImageViewId dstView
			, Rect2D const & srcRect
			, Rect2D const & dstRect
			, FilterMode filter
			, ImageLayout finalLayout = ImageLayout::eUndefined );
		/**
		*\brief
		*	Creates an action clearing the attachment's view for the pass index, with the attachment's clear value.
		*\remarks
		*	The attachment is captured by reference, it must outlive the action.
		*\param[in] attach
		*	The attachment.
		*\param[in] finalLayout
		*	The layout the view is transitioned to after the clear (no transition if undefined).
		*\return
		*	The action.
		*/
		CRG_API static ImplicitAction clearAttachment( Attachment const & attach
			, ImageLayout finalLayout = ImageLayout::eUndefined );
		/**
		*\brief
		*	Creates an action clearing a colour image view.
		*\param[in] view
		*	The cleared view.
		*\param[in] clearValue
		*	The clear colour.
		*\param[in] finalLayout
		*	The layout the view is transitioned to after the clear (no transition if undefined).
		*\return
		*	The action.
		*/
		CRG_API static ImplicitAction clearAttachment( ImageViewId view
			, ClearColorValue const & clearValue
			, ImageLayout finalLayout = ImageLayout::eUndefined );
		/**
		*\brief
		*	Creates an action clearing a depth and/or stencil image view.
		*\param[in] view
		*	The cleared view.
		*\param[in] clearValue
		*	The clear depth and stencil values.
		*\param[in] finalLayout
		*	The layout the view is transitioned to after the clear (no transition if undefined).
		*\return
		*	The action.
		*/
		CRG_API static ImplicitAction clearAttachment( ImageViewId view
			, ClearDepthStencilValue const & clearValue
			, ImageLayout finalLayout = ImageLayout::eUndefined );
		/**
		*\brief
		*	Creates an action filling a buffer view with zeroes.
		*\param[in] dstView
		*	The cleared view.
		*\param[in] finalState
		*	The access state the view is transitioned to after the clear (no transition if default).
		*\return
		*	The action.
		*/
		CRG_API static ImplicitAction clearBuffer( BufferViewId dstView
			, AccessState const & finalState = {} );
		/**
		*\brief
		*	Creates an action filling a buffer view with a value.
		*\param[in] dstView
		*	The cleared view.
		*\param[in] clearValue
		*	The value written in each 32 bits word.
		*\param[in] finalState
		*	The access state the view is transitioned to after the clear (no transition if default).
		*\return
		*	The action.
		*/
		CRG_API static ImplicitAction clearBuffer( BufferViewId dstView
			, uint32_t clearValue
			, AccessState const & finalState = {} );
		/**
		*\brief
		*	Creates an action calling copyBuffer().
		*\param[in] srcView
		*	The source view.
		*\param[in] dstView
		*	The destination view.
		*\param[in] srcOffset
		*	The offset in the source buffer.
		*\param[in] dstOffset
		*	The offset in the destination buffer.
		*\param[in] size
		*	The copied size.
		*\param[in] finalState
		*	The access state the destination view is transitioned to after the copy (no transition if default).
		*\return
		*	The action.
		*/
		CRG_API static ImplicitAction copyBuffer( BufferViewId srcView
			, BufferViewId dstView
			, DeviceSize srcOffset, DeviceSize dstOffset
			, DeviceSize size
			, AccessState const & finalState = {} );
		/**
		*\return
		*	The resource handler.
		*/
		ResourceHandler & getHandler()const
		{
			return *m_handler;
		}
		/**
		*\return
		*	The pass indices state.
		*/
		PassIndexArray const & getIndexState()const
		{
			return m_state;
		}
		/**
		*\return
		*	The pipeline state of the previous pass.
		*/
		PipelineState const & getPrevPipelineState()const
		{
			return m_prevPipelineState;
		}
		/**
		*\return
		*	The pipeline state of the current pass.
		*/
		PipelineState const & getCurrPipelineState()const
		{
			return m_currPipelineState;
		}
		/**
		*\return
		*	The pipeline state of the next pass.
		*/
		PipelineState const & getNextPipelineState()const
		{
			return m_nextPipelineState;
		}
		/**
		*\return
		*	\p true if the memory barriers are currently batched.
		*/
		bool isBatching() const
		{
			return m_isBatching;
		}

	private:
		RecordContext( ResourceHandler & handler
			, ContextResourcesCache * resources );

	private:
		ResourceHandler * m_handler;
		ContextResourcesCache * m_resources;
		LayerLayoutStatesHandler m_images;
		AccessStateMap m_buffers;
		std::vector< ImplicitImageTransition > m_implicitImageTransitions;
		std::vector< ImplicitBufferTransition > m_implicitBufferTransitions;
		PassIndexArray m_state;
		PipelineState m_prevPipelineState{};
		PipelineState m_currPipelineState{};
		PipelineState m_nextPipelineState{};
		LayerLayoutStatesHandler m_nextImages;
		std::vector< VkImageMemoryBarrier > m_batchedImageBarriers;
		std::vector< VkBufferMemoryBarrier > m_batchedBufferBarriers;
		VkPipelineStageFlags m_batchSrcStages{};
		VkPipelineStageFlags m_batchDstStages{};
		bool m_isBatching{ false };
	};
}
