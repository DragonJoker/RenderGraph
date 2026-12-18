/*
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/RunnablePasses/PipelineConfig.hpp"

namespace crg
{
	/**
	*\brief
	*	Creates and holds the Vulkan pipelines, pipeline layout and descriptor sets for a frame pass.
	*\remarks
	*	The pass descriptor set layout is built from the frame pass uniforms, sampled images, inputs, inouts and outputs
	*	(only the attachments that are descriptors), and is the first set of the pipeline layout.
	*	One pipeline is held per program, one descriptor set per pass index.
	*	Configured through pp::Config.
	*/
	class PipelineHolder
	{
	public:
		PipelineHolder( PipelineHolder const & )noexcept = delete;
		PipelineHolder & operator=( PipelineHolder const & )noexcept = delete;
		PipelineHolder( PipelineHolder && )noexcept = delete;
		PipelineHolder & operator=( PipelineHolder && )noexcept = delete;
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
		*	The pipeline configuration.
		*\param[in] bindingPoint
		*	The pipeline bind point (graphics or compute).
		*\param[in] maxPassCount
		*	The maximum number of passes (pass indices), and therefore of descriptor sets.
		*/
		CRG_API PipelineHolder( FramePass const & pass
			, GraphContext & context
			, RunnableGraph & graph
			, pp::Config config
			, VkPipelineBindPoint bindingPoint
			, uint32_t maxPassCount );
		/**
		*\brief
		*	Destructor, calls cleanup().
		*/
		CRG_API virtual ~PipelineHolder()noexcept;

		/**
		*\brief
		*	Creates the descriptor set layout, the pipeline layout and the descriptor pool, if not already done.
		*/
		CRG_API void initialise();
		/**
		*\brief
		*	Destroys the descriptor sets, descriptor pool, pipelines, pipeline layout and descriptor set layout.
		*/
		CRG_API void cleanup()noexcept;
		/**
		*\brief
		*	Retrieves the program for given pass index.
		*\remarks
		*	If a program creator is configured, the program is (re)created through it.
		*	If only one program exists, it is returned whatever the index.
		*\param[in] index
		*	The pass index.
		*\return
		*	The program.
		*/
		CRG_API VkPipelineShaderStageCreateInfoArray const & getProgram( uint32_t index );
		/**
		*\brief
		*	Retrieves the pipeline for given pass index.
		*\remarks
		*	If only one program exists, the single pipeline is returned whatever the index.
		*\param[in] index
		*	The pass index.
		*\return
		*	A reference to the pipeline handle, which may be null if not created yet.
		*/
		CRG_API VkPipeline & getPipeline( uint32_t index );
		/**
		*\brief
		*	Creates the graphics pipeline for given pass index.
		*\param[in] index
		*	The pass index.
		*\param[in] name
		*	The pipeline debug name.
		*\param[in] createInfo
		*	The pipeline creation informations.
		*/
		CRG_API void createPipeline( uint32_t index
			, std::string const & name
			, VkGraphicsPipelineCreateInfo const & createInfo );
		/**
		*\brief
		*	Creates the graphics pipeline for given pass index, named after the frame pass group name.
		*\param[in] index
		*	The pass index.
		*\param[in] createInfo
		*	The pipeline creation informations.
		*/
		CRG_API void createPipeline( uint32_t index
			, VkGraphicsPipelineCreateInfo const & createInfo );
		/**
		*\brief
		*	Creates the compute pipeline for given pass index.
		*\param[in] index
		*	The pass index.
		*\param[in] name
		*	The pipeline debug name.
		*\param[in] createInfo
		*	The pipeline creation informations.
		*/
		CRG_API void createPipeline( uint32_t index
			, std::string const & name
			, VkComputePipelineCreateInfo const & createInfo );
		/**
		*\brief
		*	Creates the compute pipeline for given pass index, named after the frame pass group name.
		*\param[in] index
		*	The pass index.
		*\param[in] createInfo
		*	The pipeline creation informations.
		*/
		CRG_API void createPipeline( uint32_t index
			, VkComputePipelineCreateInfo const & createInfo );
		/**
		*\brief
		*	Binds the pipeline and the pass descriptor set for given pass index.
		*\remarks
		*	The descriptor set is (re)created if needed.
		*\param[in] context
		*	The record context.
		*\param[in] commandBuffer
		*	The command buffer.
		*\param[in] index
		*	The pass index.
		*/
		CRG_API void recordInto( RecordContext const & context
			, VkCommandBuffer commandBuffer
			, uint32_t index );
		/**
		*\brief
		*	Replaces the additional descriptor set layouts and push constants ranges, and resets all the pipelines.
		*\remarks
		*	The previous pipeline layout and pipelines are destroyed through the context deletion queue.
		*	The pipeline layout is recreated immediately if it existed, the pipelines will be recreated when needed.
		*\param[in] layouts
		*	The new additional descriptor set layouts.
		*\param[in] ranges
		*	The new push constants ranges.
		*\param[in] config
		*	The new program, applied to every pipeline (if not empty).
		*/
		CRG_API void resetPipelineLayout( std::vector< VkDescriptorSetLayout > const & layouts
			, std::vector< VkPushConstantRange > const & ranges
			, VkPipelineShaderStageCreateInfoArray const & config );
		/**
		*\brief
		*	Resets the pipeline for given pass index, it will be recreated when needed.
		*\remarks
		*	The previous pipeline is destroyed through the context deletion queue.
		*\param[in] config
		*	The new program (if empty, the current one is kept).
		*\param[in] index
		*	The pass index.
		*/
		CRG_API void resetPipeline( VkPipelineShaderStageCreateInfoArray config
			, uint32_t index );
		/**
		*\brief
		*	Creates the descriptor set for given pass index, if it doesn't exist or if the bound resources have changed.
		*\param[in] index
		*	The pass index.
		*/
		CRG_API void createDescriptorSet( uint32_t index );

		/**
		*\param[in] index
		*	The pass index.
		*\return
		*	The descriptor set for given pass index, created if needed.
		*/
		VkDescriptorSet getDescriptorSet( uint32_t index )
		{
			createDescriptorSet( index );
			return m_descriptorSets[index].set;
		}

		/**
		*\return
		*	The pipeline layout.
		*/
		VkPipelineLayout getPipelineLayout()const
		{
			return m_pipelineLayout;
		}

		/**
		*\return
		*	The parent frame pass.
		*/
		FramePass const & getPass()const
		{
			return m_pass;
		}

		/**
		*\return
		*	The GPU context.
		*/
		GraphContext & getContext()const
		{
			return m_context;
		}

	private:
		void doFillDescriptorBindings();
		void doCreateDescriptorSetLayout();
		void doCreatePipelineLayout();
		void doCreateDescriptorPool();

	protected:
		/**
		*\brief
		*	A descriptor set, with its writes.
		*/
		struct DescriptorSet
		{
			/**
			*\brief
			*	The descriptor writes.
			*/
			WriteDescriptorSetArray writes{};
			/**
			*\brief
			*	The descriptor set.
			*/
			VkDescriptorSet set{};
			/**
			*\brief
			*	The hash of the bound resources, used to detect changes.
			*/
			size_t hash{};
		};

	private:
		FramePass const & m_pass;
		GraphContext & m_context;
		RunnableGraph & m_graph;
		pp::ConfigData m_baseConfig;
		VkPipelineBindPoint m_bindingPoint;
		VkDescriptorSetLayoutBindingArray m_descriptorBindings;
		VkDescriptorSetLayout m_descriptorSetLayout{};
		VkPipelineLayout m_pipelineLayout{};
		VkDescriptorPool m_descriptorSetPool{};
		std::vector< DescriptorSet > m_descriptorSets;
		std::vector< VkPipeline > m_pipelines{};
	};

	/**
	*\brief
	*	Base class for the builders of pipeline based passes, holding the pipeline configuration.
	*\tparam BuilderT
	*	The derived builder type (CRTP).
	*/
	template< typename BuilderT >
	class PipelinePassBuilderT
	{
	public:
		/**
		*\param[in] config
		*	The pipeline program, shared by all pass indices.
		*\return
		*	A reference to this builder.
		*/
		BuilderT & program( VkPipelineShaderStageCreateInfoArray const & config )
		{
			m_baseConfig.programs( { config } );
			return static_cast< BuilderT & >( *this );
		}
		/**
		*\param[in] config
		*	The pipeline programs, one per pass index.
		*\return
		*	A reference to this builder.
		*/
		BuilderT & programs( std::vector< VkPipelineShaderStageCreateInfoArray > const & config )
		{
			m_baseConfig.programs( config );
			return static_cast< BuilderT & >( *this );
		}
		/**
		*\param[in] config
		*	The pipeline program creator.
		*\return
		*	A reference to this builder.
		*/
		BuilderT & programCreator( ProgramCreator const & config )
		{
			m_baseConfig.programCreator( config );
			return static_cast< BuilderT & >( *this );
		}
		/**
		*\param[in] config
		*	The push constants range for the pipeline.
		*\return
		*	A reference to this builder.
		*/
		auto & pushConstants( VkPushConstantRange const & config )
		{
			m_baseConfig.pushConstants( config );
			return static_cast< BuilderT & >( *this );
		}
		/**
		*\param[in] config
		*	The push constants ranges for the pipeline.
		*\return
		*	A reference to this builder.
		*/
		auto & pushConstants( VkPushConstantRangeArray const & config )
		{
			m_baseConfig.pushConstants( config );
			return static_cast< BuilderT & >( *this );
		}
		/**
		*\param[in] config
		*	The additional descriptor set layout, bound after the pass descriptor set.
		*\return
		*	A reference to this builder.
		*/
		auto & layout( VkDescriptorSetLayout const & config )
		{
			m_baseConfig.layout( config );
			return static_cast< BuilderT & >( *this );
		}
		/**
		*\param[in] config
		*	The additional descriptor set layouts, bound after the pass descriptor set.
		*\return
		*	A reference to this builder.
		*/
		auto & layouts( std::vector< VkDescriptorSetLayout > const & config )
		{
			m_baseConfig.layouts( config );
			return static_cast< BuilderT & >( *this );
		}

		/**
		*\return
		*	The pipeline configuration.
		*/
		pp::Config const & getBaseConfig()const noexcept
		{
			return m_baseConfig;
		}

	private:
		pp::Config m_baseConfig;
	};

	/**
	*\brief
	*	Builder holding a pipeline configuration.
	*/
	class PipelinePassBuilder
		: public PipelinePassBuilderT< PipelinePassBuilder >
	{
	};
}
