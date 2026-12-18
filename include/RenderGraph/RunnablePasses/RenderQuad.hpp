/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/RunnablePasses/RenderQuadHolder.hpp"
#include "RenderGraph/RunnablePasses/RenderPass.hpp"

namespace crg
{
	/**
	*\brief
	*	Runnable pass drawing a screen quad within a render pass.
	*\remarks
	*	The render pass is created from the frame pass target attachments (see RenderPassHolder),
	*	the pipelines and draw commands are handled by a RenderQuadHolder.
	*	Configured through rq::Config, usually built with RenderQuadBuilder.
	*	The pass is always resettable.
	*/
	class RenderQuad
		: public RunnablePass
	{
	public:
		template< typename ConfigT, typename BuilderT >
		friend class RenderQuadBuilderT;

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
		*\param[in] rqConfig
		*	The quad rendering configuration.
		*/
		CRG_API RenderQuad( FramePass const & pass
			, GraphContext & context
			, RunnableGraph & graph
			, ru::Config const & ruConfig
			, rq::Config rqConfig );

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

		/**
		*\return
		*	The pipeline layout.
		*/
		VkPipelineLayout getPipelineLayout()const
		{
			return m_renderQuad.getPipelineLayout();
		}

	private:
		void doRecordInto( RecordContext & context
			, VkCommandBuffer commandBuffer
			, uint32_t index );
		uint32_t doGetPassIndex()const;
		bool doIsEnabled()const;

	private:
		RenderQuadHolder m_renderQuad;
		RenderPassHolder m_renderPass;
	};

	/**
	*\brief
	*	Base class for RenderQuad builders.
	*\tparam ConfigT
	*	The configuration type, must be rq::Config or derive from it.
	*\tparam BuilderT
	*	The derived builder type (CRTP).
	*/
	template< typename ConfigT, typename BuilderT >
	class RenderQuadBuilderT
		: public PipelinePassBuilderT< BuilderT >
	{
		static_assert( std::is_same_v< ConfigT, rq::Config >
			|| std::is_base_of_v< rq::Config, ConfigT >
			, "RenderQuadBuilderT::ConfigT must derive from crg::rq::Config" );

	public:
		/**
		*\param[in] config
		*	The texture coordinates configuration. If not set, the quad vertices have no texture coordinates.
		*\return
		*	A reference to this builder.
		*/
		auto & texcoordConfig( Texcoord config )
		{
			m_config.texcoordConfig( std::move( config ) );
			return static_cast< BuilderT & >( *this );
		}
		/**
		*\param[in] config
		*	The render size, used for the viewport and scissor, and as minimal render area size.
		*\return
		*	A reference to this builder.
		*/
		auto & renderSize( Extent2D config )
		{
			m_config.renderSize( std::move( config ) );
			return static_cast< BuilderT & >( *this );
		}
		/**
		*\param[in] config
		*	The render position, used as viewport and scissor offset.
		*\return
		*	A reference to this builder.
		*/
		auto & renderPosition( Offset2D config )
		{
			m_config.renderPosition( std::move( config ) );
			return static_cast< BuilderT & >( *this );
		}
		/**
		*\param[in] config
		*	The depth stencil state.
		*\return
		*	A reference to this builder.
		*/
		auto & depthStencilState( VkPipelineDepthStencilStateCreateInfo config )
		{
			m_config.depthStencilState( std::move( config ) );
			return static_cast< BuilderT & >( *this );
		}
		/**
		*\param[in] config
		*	A pointer to the variable holding the current pass index (0 is used if null).
		*\return
		*	A reference to this builder.
		*/
		auto & passIndex( uint32_t const * config )
		{
			m_config.passIndex( config );
			return static_cast< BuilderT & >( *this );
		}
		/**
		*\param[in] config
		*	A pointer to the variable telling if the pass is enabled (always enabled if null).
		*\return
		*	A reference to this builder.
		*/
		auto & enabled( bool const * config )
		{
			m_config.enabled( config );
			return static_cast< BuilderT & >( *this );
		}
		/**
		*\param[in] config
		*	The callback checking the enable status of the pass, takes precedence over enabled().
		*\return
		*	A reference to this builder.
		*/
		auto & isEnabled( IsEnabledCallback config )
		{
			m_config.isEnabled( config );
			return static_cast< BuilderT & >( *this );
		}
		/**
		*\param[in] config
		*	The callback recording user commands, called after the pipeline and descriptor set are bound, before the draw call.
		*\return
		*	A reference to this builder.
		*/
		auto & recordInto( RecordCallback config )
		{
			m_config.recordInto( config );
			return static_cast< BuilderT & >( *this );
		}
		/**
		*\param[in] config
		*	The instances count, used by non indirect draws.
		*\return
		*	A reference to this builder.
		*/
		auto & instances( uint32_t config )
		{
			m_config.instances( config );
			return static_cast< BuilderT & >( *this );
		}
		/**
		*\brief
		*	Creates the RenderQuad.
		*\param[in] pass
		*	The parent frame pass.
		*\param[in] context
		*	The GPU context.
		*\param[in] graph
		*	The runnable graph.
		*\param[in] ruConfig
		*	The runnable pass configuration.
		*\return
		*	The created RenderQuad.
		*/
		std::unique_ptr< RenderQuad > build( FramePass const & pass
			, GraphContext & context
			, RunnableGraph & graph
			, ru::Config ruConfig = {} )
		{
			m_config.baseConfig( std::move( this->getBaseConfig() ) );
			return std::make_unique< RenderQuad >( pass
				, context
				, graph
				, std::move( ruConfig )
				, m_config );
		}

	private:
		ConfigT m_config;
	};

	/**
	*\brief
	*	Builder for RenderQuad.
	*/
	class RenderQuadBuilder
		: public RenderQuadBuilderT< rq::Config, RenderQuadBuilder >
	{
	};
}
