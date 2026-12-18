/*
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/RunnablePass.hpp"

namespace crg
{
	/**
	*\brief
	*	Creates and holds the Vulkan render passes and framebuffers for a frame pass, one per pass index.
	*\remarks
	*	The render pass attachments are the frame pass target attachments (colour, depth and stencil).
	*	Their layouts are deduced from the previous and next passes using them in the runnable graph.
	*	Used by RenderPass, RenderQuad and RenderMesh.
	*/
	class RenderPassHolder
	{
	public:
		/**
		*\brief
		*	A render pass attachment, with its layout states before and after the render pass.
		*/
		struct Entry
		{
			/**
			*\brief
			*	Constructor.
			*\param[in] pview
			*	The attachment image view.
			*\param[in] pinput
			*	The layout state at the beginning of the render pass.
			*\param[in] poutput
			*	The layout state at the end of the render pass.
			*/
			Entry( crg::ImageViewId pview
				, LayoutState pinput
				, LayoutState poutput )
				: view{ std::move( pview ) }
				, input{ std::move( pinput ) }
				, output{ std::move( poutput ) }
			{
			}

			/**
			*\brief
			*	The attachment image view.
			*/
			crg::ImageViewId view;
			/**
			*\brief
			*	The layout state at the beginning of the render pass (attachment initial layout).
			*/
			LayoutState input;
			/**
			*\brief
			*	The layout state at the end of the render pass (attachment final layout).
			*/
			LayoutState output;
		};

	public:
		RenderPassHolder( RenderPassHolder const & )noexcept = delete;
		RenderPassHolder & operator=( RenderPassHolder const & )noexcept = delete;
		RenderPassHolder( RenderPassHolder && )noexcept = delete;
		RenderPassHolder & operator=( RenderPassHolder && )noexcept = delete;
		/**
		*\brief
		*	Constructor.
		*\param[in] pass
		*	The parent frame pass.
		*\param[in] context
		*	The GPU context.
		*\param[in] graph
		*	The runnable graph.
		*\param[in] maxPassCount
		*	The maximum number of passes (pass indices).
		*\param[in] size
		*	The minimal render area size, enlarged to fit the target attachments.
		*/
		CRG_API RenderPassHolder( FramePass const & pass
			, GraphContext & context
			, RunnableGraph & graph
			, uint32_t maxPassCount
			, Extent2D size = {} );
		/**
		*\brief
		*	Destructor, destroys the render passes and framebuffers.
		*/
		CRG_API ~RenderPassHolder()noexcept;

		/**
		*\brief
		*	Creates the render pass and initialises the render area for given pass index, if needed.
		*\remarks
		*	The render pass is (re)created if it doesn't exist yet, if the current layouts of its attachments
		*	don't match the expected ones, or if the previous or next pipeline states have changed.
		*\param[in,out] context
		*	The record context.
		*\param[in] runnable
		*	The runnable pass owning this holder.
		*\param[in] passIndex
		*	The pass index.
		*\return
		*	\p true if the render pass has been (re)created.
		*/
		CRG_API bool initialise( RecordContext & context
			, crg::RunnablePass const & runnable
			, uint32_t passIndex );
		/**
		*\param[in] index
		*	The pass index.
		*\return
		*	The render pass begin informations for given pass index (the framebuffer is created if needed).
		*/
		CRG_API VkRenderPassBeginInfo getBeginInfo( uint32_t index )const;
		/**
		*\brief
		*	Begins the render pass for given pass index (vkCmdBeginRenderPass).
		*\remarks
		*	Updates the record context layouts of the attachments to their initial layout.
		*\param[in,out] context
		*	The record context.
		*\param[in] commandBuffer
		*	The command buffer.
		*\param[in] subpassContents
		*	The subpass contents.
		*\param[in] index
		*	The pass index.
		*/
		CRG_API void begin( RecordContext & context
			, VkCommandBuffer commandBuffer
			, VkSubpassContents subpassContents
			, uint32_t index );
		/**
		*\brief
		*	Ends the render pass begun by begin() (vkCmdEndRenderPass).
		*\remarks
		*	Updates the record context layouts of the attachments to their final layout.
		*\param[in,out] context
		*	The record context.
		*\param[in] commandBuffer
		*	The command buffer.
		*/
		CRG_API void end( RecordContext & context
			, VkCommandBuffer commandBuffer );
		/**
		*\return
		*	The colour blend state, built from the colour target attachments blend states.
		*\remarks
		*	The returned structure points to data held by this object.
		*/
		CRG_API VkPipelineColorBlendStateCreateInfo createBlendState();
		/**
		*\param[in] index
		*	The pass index.
		*\return
		*	The framebuffer for given pass index, created if needed.
		*/
		CRG_API VkFramebuffer getFramebuffer( uint32_t index )const;

		/**
		*\param[in] index
		*	The pass index.
		*\return
		*	The Vulkan render pass for given pass index.
		*/
		VkRenderPass getRenderPass( uint32_t index )const
		{
			return m_passes[index].renderPass;
		}

		/**
		*\return
		*	The render size given at construction.
		*/
		Extent2D const & getRenderSize()const
		{
			return m_size;
		}

		/**
		*\param[in] index
		*	The pass index.
		*\return
		*	The render area for given pass index.
		*/
		Rect2D const & getRenderArea( uint32_t index )const
		{
			return m_passes[index].renderArea;
		}

		/**
		*\param[in] index
		*	The pass index.
		*\return
		*	The attachments clear values for given pass index.
		*/
		std::vector< VkClearValue > const & getClearValues( uint32_t index )const
		{
			return m_passes[index].clearValues;
		}

		/**
		*\return
		*	The colour target attachments blend states.
		*/
		VkPipelineColorBlendAttachmentStateArray const & getBlendAttachs()const
		{
			return m_blendAttachs;
		}

	private:
		void doCreateRenderPass( RecordContext & context
			, crg::RunnablePass const & runnable
			, PipelineState const & previousState
			, PipelineState const & nextState
			, uint32_t passIndex );
		void doInitialiseRenderArea( uint32_t index );
		VkFramebuffer doCreateFramebuffer( uint32_t passIndex )const;

	private:
		struct PassData
		{
			VkRenderPass renderPass{};
			mutable VkFramebuffer frameBuffer{};
			Rect2D renderArea{};
			std::vector< Attachment const * > attachments{};
			std::vector< VkClearValue > clearValues{};
			std::vector< Entry > attaches{};
			PipelineState previousState{};
			PipelineState nextState{};

			void cleanup( crg::GraphContext & context )noexcept;
		};

		FramePass const & m_pass;
		GraphContext & m_context;
		RunnableGraph & m_graph;
		Extent2D m_size;
		std::vector< PassData > m_passes;
		PassData const * m_currentPass{};
		VkPipelineColorBlendAttachmentStateArray m_blendAttachs;
		uint32_t m_layers{};
		uint32_t m_index{};
		uint32_t m_count{ 1u };
	};
}
