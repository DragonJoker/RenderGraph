/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/RunnablePasses/RenderMeshHolder.hpp"
#include "RenderGraph/RunnablePasses/RenderPass.hpp"

namespace crg
{
	/**
	*\brief
	*	Runnable pass drawing a mesh within a render pass.
	*\remarks
	*	The render pass is created from the frame pass target attachments (see RenderPassHolder),
	*	the pipelines and draw commands are handled by a RenderMeshHolder.
	*	Configured through rm::Config.
	*	The pass is always resettable.
	*/
	class RenderMesh
		: public RunnablePass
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
		*\param[in] ruConfig
		*	The runnable pass configuration (its resettable flag is ignored, the pass is always resettable).
		*\param[in] rmConfig
		*	The mesh rendering configuration.
		*/
		CRG_API RenderMesh( FramePass const & pass
			, GraphContext & context
			, RunnableGraph & graph
			, ru::Config const & ruConfig
			, rm::Config rmConfig );
		/**
		*\brief
		*	Destructor.
		*/
		~RenderMesh()noexcept override = default;

		/**
		*\brief
		*	Replaces the additional descriptor set layouts and push constants ranges, and resets the pipelines.
		*\remarks
		*	The command buffer for given pass index is reset and, if it existed, the current pass is re-recorded.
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
		*	The command buffer for given pass index is reset, and the current pass is re-recorded.
		*\param[in] config
		*	The new program (if empty, the current one is kept).
		*\param[in] index
		*	The pass index.
		*/
		CRG_API void resetPipeline( VkPipelineShaderStageCreateInfoArray config
			, uint32_t index );

	private:
		void doRecordInto( RecordContext & context
			, VkCommandBuffer commandBuffer
			, uint32_t index );

	private:
		RenderMeshHolder m_renderMesh;
		RenderPassHolder m_renderPass;
	};
}
