/*
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/BufferViewData.hpp"
#include "RenderGraph/RunnablePass.hpp"
#include "RenderGraph/RunnablePasses/PipelineHolder.hpp"

namespace crg
{
	namespace cp
	{
		/**
		*\brief
		*	Tag type for GetGroupCountCallback.
		*/
		struct GroupCountT
		{
		};
		/**
		*\brief
		*	Callback retrieving a dispatch groups count.
		*/
		using GetGroupCountCallback = GetValueCallbackT< GroupCountT, uint32_t >;

		/**
		*\brief
		*	The ComputePass configuration.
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
				m_baseConfig.pushConstants( config );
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
			*	A pointer to the variable holding the current pass index. Replaces the getPassIndex() callback.
			*\return
			*	A reference to this object.
			*/
			auto & passIndex( uint32_t const * config )
			{
				m_getPassIndex = [config]()
				{
					return *config;
				};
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
			*	The callback recording user commands, called after the pipeline and descriptor set are bound, before the dispatch.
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
			*	The callback called when the pass is initialised, after the pipeline creation.
			*\return
			*	A reference to this object.
			*/
			auto & initialise( InitialiseCallback const & config )
			{
				m_initialise = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The callback recording user commands after the dispatch.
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
			*	The X dispatch groups count (default 1).
			*\return
			*	A reference to this object.
			*/
			auto & groupCountX( uint32_t config )
			{
				m_groupCountX = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The Y dispatch groups count (default 1).
			*\return
			*	A reference to this object.
			*/
			auto & groupCountY( uint32_t config )
			{
				m_groupCountY = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The Z dispatch groups count (default 1).
			*\return
			*	A reference to this object.
			*/
			auto & groupCountZ( uint32_t config )
			{
				m_groupCountZ = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The callback retrieving the X dispatch groups count, takes precedence over groupCountX().
			*\return
			*	A reference to this object.
			*/
			auto & getGroupCountX( GetGroupCountCallback const & config )
			{
				m_getGroupCountX = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The callback retrieving the Y dispatch groups count, takes precedence over groupCountY().
			*\return
			*	A reference to this object.
			*/
			auto & getGroupCountY( GetGroupCountCallback const & config )
			{
				m_getGroupCountY = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The callback retrieving the Z dispatch groups count, takes precedence over groupCountZ().
			*\return
			*	A reference to this object.
			*/
			auto & getGroupCountZ( GetGroupCountCallback const & config )
			{
				m_getGroupCountZ = config;
				return *this;
			}
			/**
			*\param[in] config
			*	The buffer used for indirect dispatch. If set, the pass is dispatched through vkCmdDispatchIndirect.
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
			*	The callback called when the pass is initialised.
			*/
			WrapperT< InitialiseCallback > m_initialise{};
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
			*	The callback retrieving the current pass index.
			*/
			WrapperT< GetPassIndexCallback > m_getPassIndex{};
			/**
			*\brief
			*	The callback recording user commands, before the dispatch.
			*/
			WrapperT< RecordCallback > m_recordInto{};
			/**
			*\brief
			*	The callback recording user commands, after the dispatch.
			*/
			WrapperT< RecordCallback > m_end{};
			/**
			*\brief
			*	The X dispatch groups count.
			*/
			WrapperT< uint32_t > m_groupCountX{};
			/**
			*\brief
			*	The Y dispatch groups count.
			*/
			WrapperT< uint32_t > m_groupCountY{};
			/**
			*\brief
			*	The Z dispatch groups count.
			*/
			WrapperT< uint32_t > m_groupCountZ{};
			/**
			*\brief
			*	The callback retrieving the X dispatch groups count.
			*/
			WrapperT< GetGroupCountCallback > m_getGroupCountX{};
			/**
			*\brief
			*	The callback retrieving the Y dispatch groups count.
			*/
			WrapperT< GetGroupCountCallback > m_getGroupCountY{};
			/**
			*\brief
			*	The callback retrieving the Z dispatch groups count.
			*/
			WrapperT< GetGroupCountCallback > m_getGroupCountZ{};
			/**
			*\brief
			*	The buffer used for indirect dispatch.
			*/
			WrapperT< IndirectBuffer > m_indirectBuffer{};
		};

		/**
		*\brief
		*	The resolved ComputePass configuration.
		*/
		template<>
		struct ConfigT< RawTypeT >
		{
			/**
			*\brief
			*	The callback called when the pass is initialised.
			*/
			RawTypeT< InitialiseCallback > initialise{};
			/**
			*\brief
			*	A pointer to the variable telling if the pass is enabled.
			*/
			RawTypeT< bool const * > enabled{ nullptr };
			/**
			*\brief
			*	The callback checking the enable status of the pass.
			*/
			std::optional< IsEnabledCallback > isEnabled{};
			/**
			*\brief
			*	The callback retrieving the current pass index.
			*/
			RawTypeT< GetPassIndexCallback > getPassIndex{};
			/**
			*\brief
			*	The callback recording user commands, before the dispatch.
			*/
			RawTypeT< RecordCallback > recordInto{};
			/**
			*\brief
			*	The callback recording user commands, after the dispatch.
			*/
			RawTypeT< RecordCallback > end{};
			/**
			*\brief
			*	The X dispatch groups count.
			*/
			RawTypeT< uint32_t > groupCountX{ 1u };
			/**
			*\brief
			*	The Y dispatch groups count.
			*/
			RawTypeT< uint32_t > groupCountY{ 1u };
			/**
			*\brief
			*	The Z dispatch groups count.
			*/
			RawTypeT< uint32_t > groupCountZ{ 1u };
			/**
			*\brief
			*	The callback retrieving the X dispatch groups count.
			*/
			std::optional< GetGroupCountCallback > getGroupCountX{};
			/**
			*\brief
			*	The callback retrieving the Y dispatch groups count.
			*/
			std::optional< GetGroupCountCallback > getGroupCountY{};
			/**
			*\brief
			*	The callback retrieving the Z dispatch groups count.
			*/
			std::optional< GetGroupCountCallback > getGroupCountZ{};
			/**
			*\brief
			*	The buffer used for indirect dispatch.
			*/
			RawTypeT< IndirectBuffer > indirectBuffer{ defaultV< IndirectBuffer > };
		};

		/**
		*\brief
		*	The user ComputePass configuration.
		*/
		using Config = ConfigT< std::optional >;
		/**
		*\brief
		*	The resolved ComputePass configuration.
		*/
		using ConfigData = ConfigT< RawTypeT >;
	}

	/**
	*\brief
	*	Default value getter for cp::GetGroupCountCallback.
	*/
	template<>
	struct DefaultValueGetterT < cp::GetGroupCountCallback >
	{
		/**
		*\return
		*	A callback returning 0.
		*/
		static cp::GetGroupCountCallback get()
		{
			cp::GetGroupCountCallback const result{ []()
				{
					return 0u;
				} };
			return result;
		}
	};

	/**
	*\brief
	*	Default value getter for cp::Config.
	*/
	template<>
	struct DefaultValueGetterT< cp::Config >
	{
		/**
		*\return
		*	A default constructed cp::Config.
		*/
		static cp::Config get()
		{
			cp::Config const result{ []()
				{
					return cp::Config{};
				}() };
			return result;
		}
	};

	/**
	*\brief
	*	Runnable pass recording a compute dispatch (vkCmdDispatch or vkCmdDispatchIndirect).
	*\remarks
	*	The compute pipeline and the pass descriptor set are handled by a PipelineHolder,
	*	the descriptor set being built from the frame pass attachments.
	*	Configured through cp::Config (program, groups counts or indirect buffer, callbacks).
	*/
	class ComputePass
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
		*	The runnable pass configuration.
		*\param[in] cpConfig
		*	The compute pass configuration.
		*/
		CRG_API ComputePass( FramePass const & pass
			, GraphContext & context
			, RunnableGraph & graph
			, ru::Config const & ruConfig = {}
			, cp::Config cpConfig = {} );
		/**
		*\brief
		*	Resets the pipeline for given pass index, with a new program, and recreates it.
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
		CRG_API VkPipelineLayout getPipelineLayout()const;

	private:
		void doInitialise( uint32_t index );
		uint32_t doGetPassIndex()const;
		bool doIsEnabled()const;
		void doRecordInto( RecordContext & context
			, VkCommandBuffer commandBuffer
			, uint32_t index );
		void doCreatePipeline( uint32_t index );

	private:
		cp::ConfigData m_cpConfig;
		PipelineHolder m_pipeline;
	};
}
