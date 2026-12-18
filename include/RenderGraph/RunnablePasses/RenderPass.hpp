/*
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/RunnablePasses/RenderPassHolder.hpp"

namespace crg
{
	/**
	*\brief
	*	Computes the descriptor pool sizes needed to allocate descriptor sets for the given bindings.
	*\param[in] bindings
	*	The descriptor set layout bindings.
	*\param[in] maxSets
	*	The number of descriptor sets to allocate.
	*\return
	*	One pool size per descriptor type, with the descriptors counts summed and multiplied by \p maxSets.
	*/
	CRG_API VkDescriptorPoolSizeArray getBindingsSizes( VkDescriptorSetLayoutBindingArray const & bindings
		, uint32_t maxSets );

	/**
	*\brief
	*	Converts an array of library types to an array of Vulkan types, by casting each element.
	*\tparam VkType
	*	The Vulkan type.
	*\tparam LibType
	*	The library type, must be convertible to \p VkType const &.
	*\param[in] input
	*	The source array.
	*\return
	*	The converted array.
	*/
	template< typename VkType, typename LibType >
	inline std::vector< VkType > makeVkArray( std::vector< LibType > const & input )
	{
		std::vector< VkType > result;
		result.reserve( input.size() );

		for ( auto const & element : input )
		{
			result.emplace_back( static_cast< VkType const & >( element ) );
		}

		return result;
	}

	/**
	*\brief
	*	Tag type for GetSubpassContentsCallback.
	*/
	struct SubpassContentsT;
	/**
	*\brief
	*	Callback retrieving the subpass contents used when beginning a render pass.
	*/
	using GetSubpassContentsCallback = GetValueCallbackT< SubpassContentsT, VkSubpassContents >;
	/**
	*\brief
	*	Default value getter for GetSubpassContentsCallback.
	*/
	template<>
	struct DefaultValueGetterT< GetSubpassContentsCallback >
	{
		/**
		*\return
		*	A callback returning VK_SUBPASS_CONTENTS_INLINE.
		*/
		static GetSubpassContentsCallback get()
		{
			GetSubpassContentsCallback const result{ [](){ return VK_SUBPASS_CONTENTS_INLINE; } };
			return result;
		}
	};

	/**
	*\brief
	*	Runnable pass recording a user defined render pass.
	*\remarks
	*	The VkRenderPass and VkFramebuffer are created from the frame pass target attachments, through a RenderPassHolder.
	*	When recording, the pass begins the render pass, calls the user provided record callback, and ends the render pass.
	*	Configured through RenderPass::Callbacks (initialise, record, subpass contents, pass index and enabled callbacks).
	*/
	class RenderPass
		: public RunnablePass
	{
	public:
		template< typename ConfigT, typename BuilderT >
		friend class RenderQuadBuilderT;

		/**
		*\brief
		*	The callbacks used to customise a RenderPass.
		*/
		struct Callbacks
		{
			/**
			*\brief
			*	Default constructor, all callbacks get their default value.
			*/
			CRG_API Callbacks();

			/**
			*\brief
			*	Sets the callback called when the render pass has been (re)created.
			*\param[in] config
			*	The callback, receiving the pass index.
			*\return
			*	A reference to this object.
			*/
			Callbacks & onInitialise( std::function< void( uint32_t passIndex ) > config )
			{
				initialise = InitialiseCallback{ std::move( config ) };
				return *this;
			}

			/**
			*\brief
			*	Sets the callback recording the commands, within the render pass.
			*\param[in] config
			*	The callback.
			*\return
			*	A reference to this object.
			*/
			Callbacks & onRecord( std::function< void( RecordContext &, VkCommandBuffer, uint32_t ) > config )
			{
				record = RecordCallback{ std::move( config ) };
				return *this;
			}

			/**
			*\brief
			*	Sets the callback retrieving the subpass contents, used when beginning the render pass.
			*\param[in] config
			*	The callback.
			*\return
			*	A reference to this object.
			*/
			Callbacks & onGetSubpassContents( std::function< VkSubpassContents() > config )
			{
				getSubpassContents = GetSubpassContentsCallback{ std::move( config ) };
				return *this;
			}

			/**
			*\brief
			*	Sets the callback retrieving the current pass index.
			*\param[in] config
			*	The callback.
			*\return
			*	A reference to this object.
			*/
			Callbacks & onGetPassIndex( std::function< uint32_t() > config )
			{
				getPassIndex = GetPassIndexCallback{ std::move( config ) };
				return *this;
			}

			/**
			*\brief
			*	Sets the callback telling if the pass is enabled.
			*\param[in] config
			*	The callback.
			*\return
			*	A reference to this object.
			*/
			Callbacks & onIsEnabled( std::function< bool() > config )
			{
				isEnabled = IsEnabledCallback{ std::move( config ) };
				return *this;
			}

			// RenderPass specifics
			/**
			*\brief
			*	Called when the render pass has been (re)created.
			*/
			InitialiseCallback initialise{ defaultV< InitialiseCallback > };
			/**
			*\brief
			*	Records the commands, within the render pass.
			*/
			RecordCallback record{ defaultV< RecordCallback > };
			/**
			*\brief
			*	Retrieves the subpass contents.
			*/
			GetSubpassContentsCallback getSubpassContents{ defaultV< GetSubpassContentsCallback > };
			// Passed to RunnablePass
			/**
			*\brief
			*	Retrieves the current pass index.
			*/
			GetPassIndexCallback getPassIndex{ defaultV< GetPassIndexCallback > };
			/**
			*\brief
			*	Tells if the pass is enabled.
			*/
			IsEnabledCallback isEnabled{ defaultV< IsEnabledCallback > };
		};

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
		*\param[in] callbacks
		*	The render pass callbacks.
		*\param[in] size
		*	The minimal render area size, enlarged to fit the target attachments.
		*\param[in] ruConfig
		*	The runnable pass configuration.
		*/
		CRG_API RenderPass( FramePass const & pass
			, GraphContext & context
			, RunnableGraph & graph
			, Callbacks callbacks
			, Extent2D size = {}
			, ru::Config const & ruConfig = {} );

		/**
		*\param[in] passIndex
		*	The pass index.
		*\return
		*	The Vulkan render pass for given pass index.
		*/
		VkRenderPass getRenderPass( uint32_t passIndex )const
		{
			return m_holder.getRenderPass( passIndex );
		}

	protected:
		/**
		*\return
		*	The colour blend state, built from the colour target attachments blend states.
		*/
		VkPipelineColorBlendStateCreateInfo doCreateBlendState()
		{
			return m_holder.createBlendState();
		}

		/**
		*\return
		*	The colour target attachments blend states.
		*/
		VkPipelineColorBlendAttachmentStateArray const & doGetBlendAttachs()const
		{
			return m_holder.getBlendAttachs();
		}

		/**
		*\return
		*	The render pass holder.
		*/
		RenderPassHolder const & doGetHolder()const
		{
			return m_holder;
		}

	private:
		void doRecordInto( RecordContext & context
			, VkCommandBuffer commandBuffer
			, uint32_t index );

	private:
		Callbacks m_rpCallbacks;
		RenderPassHolder m_holder;
	};
}
