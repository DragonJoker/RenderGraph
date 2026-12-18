/*
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/RunnablePass.hpp"
#include "RenderGraph/WriteDescriptorSet.hpp"

#include <optional>

namespace crg
{
	/**
	*\brief
	*	Creates the pipeline programs on demand, one per pass index.
	*/
	struct ProgramCreator
	{
		/**
		*\brief
		*	The maximum number of programs (and pipelines).
		*/
		uint32_t maxCount{};
		/**
		*\brief
		*	The callback creating the program for a given pass index.
		*/
		std::function< VkPipelineShaderStageCreateInfoArray( uint32_t ) > create;
	};

	/**
	*\brief
	*	Default value getter for std::vector< VkPipelineShaderStageCreateInfoArray >.
	*/
	template<>
	struct DefaultValueGetterT< std::vector< VkPipelineShaderStageCreateInfoArray > >
	{
		/**
		*\brief
		*	The default value.
		*/
		static inline std::vector< VkPipelineShaderStageCreateInfoArray > const value{};

		/**
		*\return
		*	The default value.
		*/
		static std::vector< VkPipelineShaderStageCreateInfoArray > get()
		{
			return value;
		}
	};
	
	/**
	*\brief
	*	Default value getter for std::vector< VkDescriptorSetLayout >.
	*/
	template<>
	struct DefaultValueGetterT< std::vector< VkDescriptorSetLayout > >
	{
		/**
		*\brief
		*	The default value.
		*/
		static inline std::vector< VkDescriptorSetLayout > const value{};

		/**
		*\return
		*	The default value.
		*/
		static std::vector< VkDescriptorSetLayout > get()
		{
			return value;
		}
	};

	/**
	*\brief
	*	Default value getter for Extent2D.
	*/
	template<>
	struct DefaultValueGetterT< Extent2D >
	{
		/**
		*\brief
		*	The default value.
		*/
		static inline Extent2D const value{};

		/**
		*\return
		*	The default value.
		*/
		static Extent2D get()
		{
			return value;
		}
	};

	/**
	*\brief
	*	Default value getter for Offset2D.
	*/
	template<>
	struct DefaultValueGetterT< Offset2D >
	{
		/**
		*\brief
		*	The default value.
		*/
		static inline Offset2D const value{};

		/**
		*\return
		*	The default value.
		*/
		static Offset2D get()
		{
			return value;
		}
	};

	/**
	*\brief
	*	Default value getter for ProgramCreator.
	*/
	template<>
	struct DefaultValueGetterT< ProgramCreator >
	{
		/**
		*\brief
		*	The default value.
		*/
		static inline ProgramCreator const value{};

		/**
		*\return
		*	The default value.
		*/
		static ProgramCreator get()
		{
			return value;
		}
	};

	/**
	*\brief
	*	Default value getter for VkPipelineDepthStencilStateCreateInfo.
	*/
	template<>
	struct DefaultValueGetterT< VkPipelineDepthStencilStateCreateInfo >
	{
		/**
		*\brief
		*	The default value.
		*/
		static inline VkPipelineDepthStencilStateCreateInfo const value{ VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO
			, nullptr
			, 0u
			, VK_FALSE
			, VK_FALSE
			, {}
			, {}
			, {}
			, {}
			, {}
			, {}
			, {} };

		/**
		*\return
		*	The default value.
		*/
		static VkPipelineDepthStencilStateCreateInfo get()
		{
			return value;
		}
	};

	/**
	*\brief
	*	Default value getter for VkPushConstantRangeArray.
	*/
	template<>
	struct DefaultValueGetterT< VkPushConstantRangeArray >
	{
		/**
		*\brief
		*	The default value.
		*/
		static inline VkPushConstantRangeArray const value{};

		/**
		*\return
		*	The default value.
		*/
		static VkPushConstantRangeArray get()
		{
			return value;
		}
	};

	/**
	*\brief
	*	Default value getter for uint32_t const *.
	*/
	template<>
	struct DefaultValueGetterT< uint32_t const * >
	{
		/**
		*\brief
		*	The default value.
		*/
		static inline uint32_t const * const value{};

		/**
		*\return
		*	The default value.
		*/
		static uint32_t const * get()
		{
			return value;
		}
	};

	/**
	*\brief
	*	Default value getter for bool const *.
	*/
	template<>
	struct DefaultValueGetterT< bool const * >
	{
		/**
		*\brief
		*	The default value.
		*/
		static inline bool const * const value{};

		/**
		*\return
		*	The default value.
		*/
		static bool const * get()
		{
			return value;
		}
	};

	namespace pp
	{
		/**
		*\brief
		*	The pipeline configuration (programs, descriptor set layouts, push constants).
		*\tparam WrapperT
		*	The members wrapper: std::optional for the user configuration (pp::Config),
		*	RawTypeT for the resolved data (pp::ConfigData).
		*/
		template< template< typename ValueT > typename WrapperT >
		struct ConfigT
		{
			/**
			*\brief
			*	Move constructor.
			*/
			ConfigT( ConfigT && )noexcept = default;
			/**
			*\brief
			*	Move assignment operator.
			*/
			ConfigT & operator=( ConfigT && )noexcept = default;
			/**
			*\brief
			*	Copy constructor.
			*/
			ConfigT( ConfigT const & ) = default;
			/**
			*\brief
			*	Copy assignment operator.
			*/
			ConfigT & operator=( ConfigT const & ) = default;
			/**
			*\brief
			*	Constructor.
			*\param[in] programs
			*	The pipeline programs, one per pass index, or a single one shared by all pass indices.
			*\param[in] programCreator
			*	The pipeline programs creator, used instead of \p programs when set.
			*\param[in] layouts
			*	The additional descriptor set layouts, bound after the pass descriptor set.
			*\param[in] pushConstants
			*	The push constants ranges.
			*/
			explicit ConfigT( WrapperT< std::vector< VkPipelineShaderStageCreateInfoArray > > programs = {}
				, WrapperT< ProgramCreator > programCreator = {}
				, WrapperT< std::vector< VkDescriptorSetLayout > > layouts = {}
				, WrapperT< VkPushConstantRangeArray > pushConstants = {} )
				: m_programs{ std::move( programs ) }
				, m_programCreator{ std::move( programCreator ) }
				, m_layouts{ std::move( layouts ) }
				, m_pushConstants{ std::move( pushConstants ) }
			{
			}
			/**
			*\param[in] config
			*	The pipeline program, shared by all pass indices.
			*\return
			*	A reference to this object.
			*/
			auto & program( VkPipelineShaderStageCreateInfoArray const & config )
			{
				m_programs = { config };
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
				m_programs = config;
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
				m_programCreator = config;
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
				m_layouts = { config };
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
				m_layouts = config;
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
				pushConstants( VkPushConstantRangeArray{ config } );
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
				m_pushConstants = config;
				return *this;
			}

			/**
			*\brief
			*	The pipeline programs.
			*/
			WrapperT< std::vector< VkPipelineShaderStageCreateInfoArray > > m_programs;
			/**
			*\brief
			*	The pipeline programs creator.
			*/
			WrapperT< ProgramCreator > m_programCreator;
			/**
			*\brief
			*	The additional descriptor set layouts.
			*/
			WrapperT< std::vector< VkDescriptorSetLayout > > m_layouts;
			/**
			*\brief
			*	The push constants ranges.
			*/
			WrapperT< VkPushConstantRangeArray > m_pushConstants;
		};

		/**
		*\brief
		*	The user pipeline configuration, unset members get default values.
		*/
		using Config = ConfigT< std::optional >;
		/**
		*\brief
		*	The resolved pipeline configuration.
		*/
		using ConfigData = ConfigT< RawTypeT >;
	}

	/**
	*\brief
	*	Default value getter for pp::Config.
	*/
	template<>
	struct DefaultValueGetterT< pp::Config >
	{
		/**
		*\brief
		*	The default value.
		*/
		static inline pp::Config const value{ [](){ return pp::Config{}; }() };

		/**
		*\return
		*	The default value.
		*/
		static pp::Config get()
		{
			return value;
		}
	};
}
