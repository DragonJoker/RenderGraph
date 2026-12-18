/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/BufferViewData.hpp"
#include "RenderGraph/RunnableGraph.hpp"
#include "RenderGraph/RunnablePasses/PipelineConfig.hpp"

namespace crg
{
	namespace rq
	{
		/**
		*\brief
		*	The RenderQuad configuration.
		*\tparam WrapperT
		*	The members wrapper (std::optional for the user configuration, unset members get default values).
		*/
		template< template< typename ValueT > typename WrapperT >
		struct ConfigT
		{
			/**
			*\param[in] config
			*	The pipeline program, shared by all pass indices.
			*\return
			*	A reference to this object.
			*/
			auto & program( VkPipelineShaderStageCreateInfoArray const & config )
			{
				m_baseConfig.program( config );
				return *this;
			}
			/**
			*\param[in] config
			*	The pipeline programs, one per pass index.
			*\return
			*	A reference to this object.
			*/
			auto & programs( std::vector< VkPipelineShaderStageCreateInfoArray > const & config )
			{
				m_baseConfig.programs( config );
				return *this;
			}
			/**
			*\param[in] config
			*	The pipeline program creator.
			*\return
			*	A reference to this object.
			*/
			auto & programCreator( ProgramCreator const & config )
			{
				m_baseConfig.programCreator( config );
				return *this;
			}
			/**
			*\param[in] config
			*	The additional descriptor set layout, bound after the pass descriptor set.
			*\return
			*	A reference to this object.
			*/
			auto & layout( VkDescriptorSetLayout const & config )
			{
				m_baseConfig.layout( config );
				return *this;
			}
			/**
			*\param[in] config
			*	The additional descriptor set layouts, bound after the pass descriptor set.
			*\return
			*	A reference to this object.
			*/
			auto & layouts( std::vector< VkDescriptorSetLayout > const & config )
			{
				m_baseConfig.layouts( config );
				return *this;
			}
			/**
			*\param[in] config
			*	The push constants range.
			*\return
			*	A reference to this object.
			*/
			auto & pushConstants( VkPushConstantRange const & config )
			{
				m_baseConfig.pushConstants( VkPushConstantRangeArray{ config } );
				return *this;
			}
			/**
			*\param[in] config
			*	The push constants ranges.
			*\return
			*	A reference to this object.
			*/
			auto & pushConstants( VkPushConstantRangeArray const & config )
			{
				m_baseConfig.pushConstants( config );
				return *this;
			}
			/**
			*\param[in] config
			*	The pipeline configuration.
			*\return
			*	A reference to this object.
			*/
			auto & baseConfig( pp::Config const & config )
			{
				m_baseConfig = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The texture coordinates configuration. If not set, the quad vertices have no texture coordinates.
			*\return
			*	A reference to this object.
			*/
			auto & texcoordConfig( Texcoord const & config )
			{
				m_texcoordConfig = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The render size, used for the viewport and scissor, and as minimal render area size.
			*\return
			*	A reference to this object.
			*/
			auto & renderSize( Extent2D const & config )
			{
				m_renderSize = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The render position, used as viewport and scissor offset.
			*\return
			*	A reference to this object.
			*/
			auto & renderPosition( Offset2D const & config )
			{
				m_renderPosition = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The depth stencil state.
			*\return
			*	A reference to this object.
			*/
			auto & depthStencilState( VkPipelineDepthStencilStateCreateInfo const & config )
			{
				m_depthStencilState = config;
				return *this;
			}
			/**
			*\param[in] config
			*	A pointer to the variable holding the current pass index (0 is used if null).
			*\return
			*	A reference to this object.
			*/
			auto & passIndex( uint32_t const * config )
			{
				m_passIndex = config;
				return *this;
			}
			/**
			*\param[in] config
			*	A pointer to the variable telling if the pass is enabled (always enabled if null).
			*\return
			*	A reference to this object.
			*/
			auto & enabled( bool const * config )
			{
				m_enabled = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The callback checking the enable status of the pass, takes precedence over enabled().
			*\return
			*	A reference to this object.
			*/
			auto & isEnabled( IsEnabledCallback const & config )
			{
				m_isEnabled = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The callback recording user commands, called after the pipeline and descriptor set are bound, before the draw call.
			*\return
			*	A reference to this object.
			*/
			auto & recordInto( RecordCallback const & config )
			{
				m_recordInto = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The callback called after the render pass has ended.
			*\return
			*	A reference to this object.
			*/
			auto & end( RecordCallback const & config )
			{
				m_end = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The instances count, used by non indirect draws.
			*\return
			*	A reference to this object.
			*/
			auto & instances( uint32_t config )
			{
				m_instances = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The indirect buffer. If set, the quad is drawn through vkCmdDrawIndirect.
			*\return
			*	A reference to this object.
			*/
			auto & indirectBuffer( IndirectBuffer const & config )
			{
				m_indirectBuffer = config;
				return *this;
			}

			/**
			*\brief
			*	The pipeline configuration.
			*/
			pp::ConfigT< WrapperT > m_baseConfig{};
			/**
			*\brief
			*	The texture coordinates configuration.
			*/
			WrapperT< Texcoord > m_texcoordConfig{};
			/**
			*\brief
			*	The render position.
			*/
			WrapperT< Offset2D > m_renderPosition{};
			/**
			*\brief
			*	The depth stencil state.
			*/
			WrapperT< VkPipelineDepthStencilStateCreateInfo > m_depthStencilState{};
			/**
			*\brief
			*	A pointer to the variable holding the current pass index.
			*/
			WrapperT< uint32_t const * > m_passIndex{};
			/**
			*\brief
			*	A pointer to the variable telling if the pass is enabled.
			*/
			WrapperT< bool const * > m_enabled{};
			/**
			*\brief
			*	The callback checking the enable status of the pass.
			*/
			WrapperT< IsEnabledCallback > m_isEnabled{};
			/**
			*\brief
			*	The callback recording user commands.
			*/
			WrapperT< RecordCallback > m_recordInto{};
			/**
			*\brief
			*	The callback called after the render pass has ended.
			*/
			WrapperT< RecordCallback > m_end{};
			/**
			*\brief
			*	The instances count.
			*/
			WrapperT< uint32_t > m_instances{};
			/**
			*\brief
			*	The render size.
			*/
			WrapperT< Extent2D > m_renderSize{};
			/**
			*\brief
			*	The indirect buffer.
			*/
			WrapperT< IndirectBuffer > m_indirectBuffer{};
		};

		/**
		*\brief
		*	The resolved RenderQuad configuration, used by RenderQuadHolder.
		*/
		template<>
		struct ConfigT< RawTypeT >
		{
			/**
			*\brief
			*	The texture coordinates configuration.
			*/
			RawTypeT< Texcoord > texcoordConfig;
			/**
			*\brief
			*	The render position.
			*/
			RawTypeT< Offset2D > renderPosition;
			/**
			*\brief
			*	The depth stencil state.
			*/
			RawTypeT< VkPipelineDepthStencilStateCreateInfo > depthStencilState;
			/**
			*\brief
			*	A pointer to the variable holding the current pass index.
			*/
			RawTypeT< uint32_t const * > passIndex;
			/**
			*\brief
			*	A pointer to the variable telling if the pass is enabled.
			*/
			RawTypeT< bool const * > enabled;
			/**
			*\brief
			*	The callback checking the enable status of the pass.
			*/
			std::optional< IsEnabledCallback > isEnabled;
			/**
			*\brief
			*	The callback recording user commands.
			*/
			RawTypeT< RecordCallback > recordInto;
			/**
			*\brief
			*	The callback called after the render pass has ended.
			*/
			RawTypeT< RecordCallback > end;
			/**
			*\brief
			*	The instances count.
			*/
			RawTypeT< uint32_t > m_instances;
			/**
			*\brief
			*	The indirect buffer.
			*/
			RawTypeT< IndirectBuffer > indirectBuffer{ BufferViewId{}, 0u };
		};

		/**
		*\brief
		*	The user RenderQuad configuration.
		*/
		using Config = ConfigT< std::optional >;
		/**
		*\brief
		*	The resolved RenderQuad configuration.
		*/
		using ConfigData = ConfigT< RawTypeT >;
	}

	/**
	*\brief
	*	Default value getter for rq::Config.
	*/
	template<>
	struct DefaultValueGetterT< rq::Config >
	{
		/**
		*\return
		*	A default constructed rq::Config.
		*/
		static rq::Config get()
		{
			rq::Config const result{ []()
				{
					return rq::Config{};
				}() };
			return result;
		}
	};
}
