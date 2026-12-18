/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/RunnablePasses/RenderQuadConfig.hpp"
#include "RenderGraph/RunnablePasses/PipelineHolder.hpp"

namespace crg
{
	/**
	*\brief
	*	Creates and holds the graphics pipelines used to draw a screen quad, and records the draw commands.
	*\remarks
	*	The quad is drawn as a single triangle (3 vertices) covering the render area, from a vertex buffer
	*	created by the runnable graph, either through vkCmdDraw (with the configured instance count)
	*	or vkCmdDrawIndirect if an indirect buffer is configured.
	*	Configured through rq::Config.
	*	Used by RenderQuad, which also handles the render pass.
	*/
	class RenderQuadHolder
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] pass
		*	The parent frame pass.
		*\param[in] context
		*	The GPU context.
		*\param[in] graph
		*	The runnable graph.
		*\param[in] config
		*	The quad rendering configuration.
		*\param[in] maxPassCount
		*	The maximum number of passes (pass indices).
		*/
		CRG_API RenderQuadHolder( FramePass const & pass
			, GraphContext & context
			, RunnableGraph & graph
			, rq::Config config
			, uint32_t maxPassCount );

		/**
		*\brief
		*	Initialises the pipeline holder and the pipeline states (and creates the quad vertex buffer), on first call,
		*	resets them if the render pass has changed, then creates the pipeline for given pass index if needed.
		*\param[in] renderSize
		*	The render size, used for the viewport and scissor.
		*\param[in] renderPass
		*	The render pass the pipeline is used with.
		*\param[in] blendState
		*	The colour blend state.
		*\param[in] index
		*	The pass index.
		*/
		CRG_API void initialise( Extent2D const & renderSize
			, VkRenderPass renderPass
			, VkPipelineColorBlendStateCreateInfo blendState
			, uint32_t index );
		/**
		*\brief
		*	Resets the pipeline for given pass index and the pipeline states, for a new render pass,
		*	then recreates the pipeline.
		*\param[in] renderSize
		*	The render size, used for the viewport and scissor.
		*\param[in] renderPass
		*	The new render pass.
		*\param[in] blendState
		*	The colour blend state.
		*\param[in] index
		*	The pass index.
		*/
		CRG_API void resetRenderPass( Extent2D const & renderSize
			, VkRenderPass renderPass
			, VkPipelineColorBlendStateCreateInfo blendState
			, uint32_t index );
		/**
		*\brief
		*	Replaces the additional descriptor set layouts and push constants ranges, and resets the pipelines.
		*\remarks
		*	If already initialised, the pipeline for given pass index is recreated.
		*\param[in] layouts
		*	The new additional descriptor set layouts.
		*\param[in] ranges
		*	The new push constants ranges.
		*\param[in] config
		*	The new program (if empty, the current ones are kept).
		*\param[in] index
		*	The pass index.
		*/
		CRG_API void resetPipelineLayout( std::vector< VkDescriptorSetLayout > const & layouts
			, std::vector< VkPushConstantRange > const & ranges
			, VkPipelineShaderStageCreateInfoArray const & config
			, uint32_t index );
		/**
		*\brief
		*	Resets the pipeline for given pass index, with a new program.
		*\remarks
		*	If already initialised, the pipeline is recreated.
		*\param[in] config
		*	The new program (if empty, the current one is kept).
		*\param[in] index
		*	The pass index.
		*/
		CRG_API void resetPipeline( VkPipelineShaderStageCreateInfoArray config
			, uint32_t index );
		/**
		*\brief
		*	Records the draw commands.
		*\remarks
		*	Binds the pipeline and descriptor set, calls the user record callback,
		*	binds the vertex buffer and records the draw call.
		*\param[in,out] context
		*	The record context.
		*\param[in] commandBuffer
		*	The command buffer.
		*\param[in] index
		*	The pass index.
		*/
		CRG_API void record( RecordContext & context
			, VkCommandBuffer commandBuffer
			, uint32_t index );
		/**
		*\brief
		*	Calls the user end callback.
		*\param[in,out] context
		*	The record context.
		*\param[in] commandBuffer
		*	The command buffer.
		*\param[in] index
		*	The pass index.
		*/
		CRG_API void end( RecordContext & context
			, VkCommandBuffer commandBuffer
			, uint32_t index )const;
		/**
		*\return
		*	The current pass index, as given by the configuration.
		*/
		CRG_API uint32_t getPassIndex()const;
		/**
		*\return
		*	\p true if the pass is enabled, as given by the configuration.
		*/
		CRG_API bool isEnabled()const;

		/**
		*\return
		*	The quad vertex buffer input state.
		*\remarks
		*	Must only be called once initialised.
		*/
		VkPipelineVertexInputStateCreateInfo const & getInputState()const
		{
			return m_vertexBuffer->inputState;
		}

		/**
		*\return
		*	The pipeline layout.
		*/
		VkPipelineLayout getPipelineLayout()const
		{
			return m_pipeline.getPipelineLayout();
		}

		/**
		*\return
		*	\p true if initialise() has been called.
		*/
		bool isInitialised()const
		{
			return m_vertexBuffer != nullptr;
		}

	private:
		void doPreparePipelineStates( Extent2D const & renderSize
			, VkRenderPass renderPass
			, VkPipelineColorBlendStateCreateInfo blendState );
		void doCreatePipeline( uint32_t passIndex );
		VkPipelineViewportStateCreateInfo doCreateViewportState( Extent2D const & renderSize
			, VkViewport & viewport
			, VkRect2D & scissor )const;

	private:
		rq::ConfigData m_config;
		RunnableGraph & m_graph;
		PipelineHolder m_pipeline;
		bool m_useTexCoord{ true };
		VertexBuffer const * m_vertexBuffer{};
		VkRenderPass m_renderPass{};
		Extent2D m_renderSize{};
		VkViewport m_viewport{};
		VkRect2D m_scissor{};
		VkPipelineViewportStateCreateInfo m_vpState{};
		VkPipelineInputAssemblyStateCreateInfo m_iaState{};
		VkPipelineMultisampleStateCreateInfo m_msState{};
		VkPipelineRasterizationStateCreateInfo m_rsState{};
		VkPipelineColorBlendStateCreateInfo m_blendState{};
		VkPipelineColorBlendAttachmentStateArray m_blendAttachs{};
	};
}
