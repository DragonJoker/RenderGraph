/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/RunnableGraph.hpp"
#include "RenderGraph/RunnablePasses/PipelineConfig.hpp"

namespace crg
{
	/**
	*\brief
	*	Tag type for GetIndexCountCallback.
	*/
	struct IndexCountT
	{
	};
	/**
	*\brief
	*	Tag type for GetVertexCountCallback.
	*/
	struct VertexCountT
	{
	};
	/**
	*\brief
	*	Tag type for GetIndexTypeCallback.
	*/
	struct IndexTypeT
	{
	};
	/**
	*\brief
	*	Tag type for GetCullModeCallback.
	*/
	struct CullModeT
	{
	};

	/**
	*\brief
	*	Callback retrieving the index count of a mesh, used by non indirect indexed draws.
	*/
	using GetIndexCountCallback = GetValueCallbackT< IndexCountT, uint32_t >;
	/**
	*\brief
	*	Callback retrieving the vertex count of a mesh.
	*/
	using GetVertexCountCallback = GetValueCallbackT< VertexCountT, uint32_t >;
	/**
	*\brief
	*	Callback retrieving the index type of a mesh.
	*/
	using GetIndexTypeCallback = GetValueCallbackT< IndexTypeT, VkIndexType >;
	/**
	*\brief
	*	Callback retrieving the rasterizer cull mode of a mesh.
	*/
	using GetCullModeCallback = GetValueCallbackT< CullModeT, VkCullModeFlags >;

	namespace rm
	{
		/**
		*\brief
		*	The RenderMesh configuration.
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
			*	The callback retrieving the current pass index.
			*\return
			*	A reference to this object.
			*/
			auto & getPassIndex( GetPassIndexCallback const & config )
			{
				m_getPassIndex = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The callback checking the enable status of the pass.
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
			*	The vertex buffer, and its vertex input state.
			*\return
			*	A reference to this object.
			*/
			auto & vertexBuffer( VertexBuffer const & config )
			{
				m_vertexBuffer = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The index buffer. If set, the mesh is drawn through an indexed draw call.
			*\return
			*	A reference to this object.
			*/
			auto & indexBuffer( IndexBuffer const & config )
			{
				m_indexBuffer = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The indirect buffer. If set, the mesh is drawn through an indirect draw call.
			*\return
			*	A reference to this object.
			*/
			auto & indirectBuffer( IndirectBuffer const & config )
			{
				m_indirectBuffer = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The callback retrieving the index count, used by non indirect indexed draws.
			*\return
			*	A reference to this object.
			*/
			auto & getIndexCount( GetIndexCountCallback const & config )
			{
				m_getIndexCount = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The callback retrieving the vertex count, used by non indirect, non indexed draws.
			*\return
			*	A reference to this object.
			*/
			auto & getVertexCount( GetVertexCountCallback const & config )
			{
				m_getVertexCount = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The callback retrieving the index type.
			*\return
			*	A reference to this object.
			*/
			auto & getIndexType( GetIndexTypeCallback const & config )
			{
				m_getIndexType = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The callback retrieving the rasterizer cull mode (evaluated once, at pass construction).
			*\return
			*	A reference to this object.
			*/
			auto & getCullMode( GetCullModeCallback const & config )
			{
				m_getCullMode = config;
				return *this;
			}

			/**
			*\brief
			*	The pipeline configuration.
			*/
			pp::ConfigT< WrapperT > m_baseConfig{};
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
			*	The callback retrieving the current pass index.
			*/
			WrapperT< GetPassIndexCallback > m_getPassIndex{};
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
			*	The callback retrieving the index count.
			*/
			WrapperT< GetIndexCountCallback > m_getIndexCount{};
			/**
			*\brief
			*	The callback retrieving the vertex count.
			*/
			WrapperT< GetVertexCountCallback > m_getVertexCount{};
			/**
			*\brief
			*	The callback retrieving the index type.
			*/
			WrapperT< GetIndexTypeCallback > m_getIndexType{};
			/**
			*\brief
			*	The callback retrieving the cull mode.
			*/
			WrapperT< GetCullModeCallback > m_getCullMode{};
			/**
			*\brief
			*	The render size.
			*/
			WrapperT< Extent2D > m_renderSize{};
			/**
			*\brief
			*	The vertex buffer.
			*/
			WrapperT< VertexBuffer > m_vertexBuffer{};
			/**
			*\brief
			*	The index buffer.
			*/
			WrapperT< IndexBuffer > m_indexBuffer{};
			/**
			*\brief
			*	The indirect buffer.
			*/
			WrapperT< IndirectBuffer > m_indirectBuffer{};
		};

		/**
		*\brief
		*	The resolved RenderMesh configuration, used by RenderMeshHolder.
		*/
		template<>
		struct ConfigT< RawTypeT >
		{
			/**
			*\brief
			*	The render position.
			*/
			RawTypeT< Offset2D > renderPosition{};
			/**
			*\brief
			*	The depth stencil state.
			*/
			RawTypeT< VkPipelineDepthStencilStateCreateInfo > depthStencilState{};
			/**
			*\brief
			*	The callback retrieving the current pass index.
			*/
			RawTypeT< GetPassIndexCallback > getPassIndex{};
			/**
			*\brief
			*	The callback checking the enable status of the pass.
			*/
			RawTypeT< IsEnabledCallback > isEnabled{};
			/**
			*\brief
			*	The callback recording user commands.
			*/
			RawTypeT< RecordCallback > recordInto{};
			/**
			*\brief
			*	The callback called after the render pass has ended.
			*/
			RawTypeT< RecordCallback > end{};
			/**
			*\brief
			*	The callback retrieving the index count.
			*/
			RawTypeT< GetIndexCountCallback > getIndexCount{};
			/**
			*\brief
			*	The callback retrieving the vertex count.
			*/
			RawTypeT< GetVertexCountCallback > getVertexCount{};
			/**
			*\brief
			*	The callback retrieving the index type.
			*/
			RawTypeT< GetIndexTypeCallback > getIndexType{};
			/**
			*\brief
			*	The callback retrieving the cull mode.
			*/
			RawTypeT< GetCullModeCallback > getCullMode{};
			/**
			*\brief
			*	The vertex buffer.
			*/
			RawTypeT< VertexBuffer > vertexBuffer{};
			/**
			*\brief
			*	The index buffer.
			*/
			RawTypeT< IndexBuffer > indexBuffer{};
			/**
			*\brief
			*	The indirect buffer.
			*/
			RawTypeT< IndirectBuffer > indirectBuffer{ defaultV< IndirectBuffer > };
		};

		/**
		*\brief
		*	The user RenderMesh configuration.
		*/
		using Config = ConfigT< std::optional >;
		/**
		*\brief
		*	The resolved RenderMesh configuration.
		*/
		using ConfigData = ConfigT< RawTypeT >;
	}

	/**
	*\brief
	*	Default value getter for GetIndexCountCallback.
	*/
	template<>
	struct DefaultValueGetterT< GetIndexCountCallback >
	{
		/**
		*\return
		*	A callback returning 1.
		*/
		static GetIndexCountCallback get()
		{
			GetIndexCountCallback const result{ [](){ return 1u; } };
			return result;
		}
	};

	/**
	*\brief
	*	Default value getter for GetVertexCountCallback.
	*/
	template<>
	struct DefaultValueGetterT< GetVertexCountCallback >
	{
		/**
		*\return
		*	A callback returning 1.
		*/
		static GetVertexCountCallback get()
		{
			GetVertexCountCallback const result{ [](){ return 1u; } };
			return result;
		}
	};

	/**
	*\brief
	*	Default value getter for GetIndexTypeCallback.
	*/
	template<>
	struct DefaultValueGetterT< GetIndexTypeCallback >
	{
		/**
		*\return
		*	A callback returning VK_INDEX_TYPE_UINT32.
		*/
		static GetIndexTypeCallback get()
		{
			GetIndexTypeCallback const result{ [](){ return VK_INDEX_TYPE_UINT32; } };
			return result;
		}
	};

	/**
	*\brief
	*	Default value getter for GetCullModeCallback.
	*/
	template<>
	struct DefaultValueGetterT< GetCullModeCallback >
	{
		/**
		*\return
		*	A callback returning VK_CULL_MODE_NONE.
		*/
		static GetCullModeCallback get()
		{
			GetCullModeCallback const result{ [](){ return VK_CULL_MODE_NONE; } };
			return result;
		}
	};
}
