/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/Attachment.hpp"
#include "RenderGraph/WriteDescriptorSet.hpp"

#include <functional>
#include <optional>
#include <unordered_map>

namespace crg
{
	/**
	*\brief
	*	Callback used to create the RunnablePass matching a FramePass, when the graph is compiled.
	*\remarks
	*	Receives the frame pass, the graph context, and the runnable graph, and returns the created runnable pass.
	*/
	using RunnablePassCreator = std::function< RunnablePassPtr( FramePass const &
		, GraphContext &
		, RunnableGraph & ) >;
	/**
	*\brief
	*	A pass in the frame graph, described by its attachments.
	*\remarks
	*	The attachments declared on a pass (inputs, outputs, in/outs, targets...) are used by the graph to compute
	*	the dependencies between passes, and the needed image layouts transitions and memory barriers.
	*\remarks
	*	"Multi-pass" overloads take an array of views, one view per pass index (the runnable pass can be recorded
	*	in several variants, selected by the pass index), while "single-pass" overloads take a single view,
	*	used for every pass index.
	*\remarks
	*	Passes are created through FramePassGroup::createPass (or FrameGraph::createPass).
	*/
	struct FramePass
	{
	public:
		/**
		*\brief
		*	A sampled image attachment, along with the description of its sampler.
		*/
		struct SampledAttachment
		{
			/**
			*\param[in] attach
			*	The sampled attachment.
			*\param[in] sampler
			*	The sampler description.
			*/
			SampledAttachment( Attachment const * attach, SamplerDesc sampler )noexcept
				: attach{ attach }
				, sampler{ std::move( sampler ) }
			{
			}

			/**
			*\brief
			*	The sampled attachment.
			*/
			Attachment const * attach;
			/**
			*\brief
			*	The sampler description.
			*/
			SamplerDesc sampler;
		};

	public:
		/**
		*\name
		*	Dependencies.
		*/
		/**@{*/
		/**
		*\brief
		*	Gets the parent attachment of the given one.
		*\remarks
		*	The parent attachment is the attachment (usually from another pass) from which the given one
		*	was created, when using one of the overloads taking an Attachment.
		*\param[in] attach
		*	The child attachment, owned by this pass.
		*\return
		*	The parent attachment, \p nullptr if \p attach has no parent or is not owned by this pass.
		*/
		CRG_API Attachment const * getParentAttachment( Attachment const & attach )const;
		/**@}*/
#pragma region Attachments
		/**
		*\name
		*	Attachments
		*/
		/**@{*/
#	pragma region Uniform
		/**
		*\name
		*	Uniform
		*/
		/**@{*/
		/**
		*\brief
		*	Creates a uniform buffer multi-pass attachment.
		*\param[in] buffers
		*	The buffer views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*/
		CRG_API void addInputUniformBuffer( BufferViewIdArray buffers
			, uint32_t binding );
		/**
		*\brief
		*	Creates a uniform buffer multi-pass attachment.
		*\remarks
		*	Enum binding overload of addInputUniformBuffer.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] buffers
		*	The buffer views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*/
		template< typename EnumT >
		void addInputUniformBufferT( BufferViewIdArray buffers
			, EnumT binding )
		{
			addInputUniformBuffer( std::move( buffers ), uint32_t( binding ) );
		}
		/**
		*\brief
		*	Creates a uniform buffer single-pass attachment.
		*\param[in] buffer
		*	The buffer view.
		*\param[in] binding
		*	The descriptor binding index.
		*/
		void addInputUniformBuffer( BufferViewId buffer
			, uint32_t binding )
		{
			addInputUniformBuffer( BufferViewIdArray{ buffer }, binding );
		}
		/**
		*\brief
		*	Creates a uniform buffer single-pass attachment.
		*\remarks
		*	Enum binding overload of addInputUniformBuffer.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] buffer
		*	The buffer view.
		*\param[in] binding
		*	The descriptor binding index.
		*/
		template< typename EnumT >
		void addInputUniformBufferT( BufferViewId buffer
			, EnumT binding )
		{
			addInputUniformBufferT( BufferViewIdArray{ buffer }, binding );
		}
		/**
		*\brief
		*	Creates a sampled image multi-pass attachment.
		*\remarks
		*	The image will be in VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL layout during the pass.
		*\param[in] views
		*	The image views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] samplerDesc
		*	The sampler description.
		*/
		CRG_API void addInputSampledImage( ImageViewIdArray views
			, uint32_t binding
			, SamplerDesc samplerDesc = SamplerDesc{} );
		/**
		*\brief
		*	Creates a sampled image multi-pass attachment.
		*\remarks
		*	Enum binding overload of addInputSampledImage.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] views
		*	The image views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] samplerDesc
		*	The sampler description.
		*/
		template< typename EnumT >
		void addInputSampledImageT( ImageViewIdArray views
			, EnumT binding
			, SamplerDesc samplerDesc = SamplerDesc{} )
		{
			addInputSampledImage( std::move( views ), uint32_t( binding ), std::move( samplerDesc ) );
		}
		/**
		*\brief
		*	Creates a sampled image single-pass attachment.
		*\remarks
		*	The image will be in VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL layout during the pass.
		*\param[in] view
		*	The image view.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] samplerDesc
		*	The sampler description.
		*/
		void addInputSampledImage( ImageViewId view
			, uint32_t binding
			, SamplerDesc samplerDesc = SamplerDesc{} )
		{
			addInputSampledImage( ImageViewIdArray{ view }, binding, std::move( samplerDesc ) );
		}
		/**
		*\brief
		*	Creates a sampled image single-pass attachment.
		*\remarks
		*	Enum binding overload of addInputSampledImage.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] view
		*	The image view.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] samplerDesc
		*	The sampler description.
		*/
		template< typename EnumT >
		void addInputSampledImageT( ImageViewId view
			, EnumT binding
			, SamplerDesc samplerDesc = SamplerDesc{} )
		{
			addInputSampledImageT( ImageViewIdArray{ view }, binding, std::move( samplerDesc ) );
		}
		/**
		*\brief
		*	Creates an input uniform buffer attachment, from an existing buffer attachment.
		*\param[in] attach
		*	The parent buffer attachment (usually an output of a previous pass).
		*\param[in] binding
		*	The descriptor binding index.
		*/
		CRG_API void addInputUniform( Attachment const & attach
			, uint32_t binding );
		/**
		*\brief
		*	Creates an input uniform buffer attachment, from an existing buffer attachment.
		*\remarks
		*	Enum binding overload of addInputUniform.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] attach
		*	The parent buffer attachment (usually an output of a previous pass).
		*\param[in] binding
		*	The descriptor binding index.
		*/
		template< typename EnumT >
		void addInputUniformT( Attachment const & attach
			, EnumT binding )
		{
			addInputUniform( attach, uint32_t( binding ) );
		}
		/**
		*\brief
		*	Creates a sampled image attachment, from an existing image attachment.
		*\remarks
		*	The image will be in VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL layout during the pass.
		*\param[in] attach
		*	The parent image attachment (usually an output of a previous pass).
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] samplerDesc
		*	The sampler description.
		*/
		CRG_API void addInputSampled( Attachment const & attach
			, uint32_t binding
			, SamplerDesc samplerDesc = SamplerDesc{} );
		/**
		*\brief
		*	Creates a sampled image attachment, from an existing image attachment.
		*\remarks
		*	Enum binding overload of addInputSampled.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] attach
		*	The parent image attachment (usually an output of a previous pass).
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] samplerDesc
		*	The sampler description.
		*/
		template< typename EnumT >
		void addInputSampledT( Attachment const & attach
			, EnumT binding
			, SamplerDesc samplerDesc = SamplerDesc{} )
		{
			addInputSampled( attach, uint32_t( binding ), std::move( samplerDesc ) );
		}
		/**@}*/
#	pragma endregion
#	pragma region Storage
		/**
		*\name
		*	Storage
		*/
		/**@{*/
		/**
		*\brief
		*	Creates an input storage buffer multi-pass attachment.
		*\param[in] buffers
		*	The buffer views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*/
		CRG_API void addInputStorageBuffer( BufferViewIdArray buffers
			, uint32_t binding );
		/**
		*\brief
		*	Creates an input storage buffer multi-pass attachment.
		*\remarks
		*	Enum binding overload of addInputStorageBuffer.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] buffers
		*	The buffer views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*/
		template< typename EnumT >
		void addInputStorageBufferT( BufferViewIdArray buffers
			, EnumT binding )
		{
			addInputStorageBuffer( std::move( buffers ), uint32_t( binding ) );
		}
		/**
		*\brief
		*	Creates an input storage buffer single-pass attachment.
		*\param[in] buffer
		*	The buffer view.
		*\param[in] binding
		*	The descriptor binding index.
		*/
		void addInputStorageBuffer( BufferViewId buffer
			, uint32_t binding )
		{
			addInputStorageBuffer( BufferViewIdArray{ buffer }, binding );
		}
		/**
		*\brief
		*	Creates an input storage buffer single-pass attachment.
		*\remarks
		*	Enum binding overload of addInputStorageBuffer.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] buffer
		*	The buffer view.
		*\param[in] binding
		*	The descriptor binding index.
		*/
		template< typename EnumT >
		void addInputStorageBufferT( BufferViewId buffer
			, EnumT binding )
		{
			addInputStorageBufferT( BufferViewIdArray{ buffer }, binding );
		}
		/**
		*\brief
		*	Creates an input storage image multi-pass attachment.
		*\remarks
		*	The image will be in VK_IMAGE_LAYOUT_GENERAL layout during the pass.
		*\param[in] views
		*	The image views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*/
		CRG_API void addInputStorageImage( ImageViewIdArray views
			, uint32_t binding );
		/**
		*\brief
		*	Creates an input storage image multi-pass attachment.
		*\remarks
		*	Enum binding overload of addInputStorageImage.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] views
		*	The image views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*/
		template< typename EnumT >
		void addInputStorageImageT( ImageViewIdArray views
			, EnumT binding )
		{
			addInputStorageImage( std::move( views ), uint32_t( binding ) );
		}
		/**
		*\brief
		*	Creates an input storage image single-pass attachment.
		*\remarks
		*	The image will be in VK_IMAGE_LAYOUT_GENERAL layout during the pass.
		*\param[in] view
		*	The image view.
		*\param[in] binding
		*	The descriptor binding index.
		*/
		void addInputStorageImage( ImageViewId view
			, uint32_t binding )
		{
			addInputStorageImage( ImageViewIdArray{ view }, binding );
		}
		/**
		*\brief
		*	Creates an input storage image single-pass attachment.
		*\remarks
		*	Enum binding overload of addInputStorageImage.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] view
		*	The image view.
		*\param[in] binding
		*	The descriptor binding index.
		*/
		template< typename EnumT >
		void addInputStorageImageT( ImageViewId view
			, EnumT binding )
		{
			addInputStorageImageT( ImageViewIdArray{ view }, binding );
		}
		/**
		*\brief
		*	Creates an input storage attachment, from an existing image or buffer attachment.
		*\remarks
		*	For images, the image will be in VK_IMAGE_LAYOUT_GENERAL layout during the pass.
		*\param[in] attach
		*	The parent attachment (usually an output of a previous pass).
		*\param[in] binding
		*	The descriptor binding index.
		*/
		CRG_API void addInputStorage( Attachment const & attach
			, uint32_t binding );
		/**
		*\brief
		*	Creates an input storage attachment, from an existing image or buffer attachment.
		*\remarks
		*	Enum binding overload of addInputStorage.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] attach
		*	The parent attachment (usually an output of a previous pass).
		*\param[in] binding
		*	The descriptor binding index.
		*/
		template< typename EnumT >
		void addInputStorageT( Attachment const & attach
			, EnumT binding )
		{
			addInputStorage( attach, uint32_t( binding ) );
		}
		/**
		*\brief
		*	Creates an input/output storage attachment, from an existing image or buffer attachment.
		*\remarks
		*	For images, the image will be in VK_IMAGE_LAYOUT_GENERAL layout during the pass.
		*\param[in] attach
		*	The parent attachment (usually an output of a previous pass).
		*\param[in] binding
		*	The descriptor binding index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addInOutStorage( Attachment const & attach
			, uint32_t binding );
		/**
		*\brief
		*	Creates an input/output storage attachment, from an existing image or buffer attachment.
		*\remarks
		*	Enum binding overload of addInOutStorage.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] attach
		*	The parent attachment (usually an output of a previous pass).
		*\param[in] binding
		*	The descriptor binding index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		template< typename EnumT >
		Attachment const * addInOutStorageT( Attachment const & attach
			, EnumT binding )
		{
			return addInOutStorage( attach, uint32_t( binding ) );
		}
		/**
		*\brief
		*	Creates an output storage buffer multi-pass attachment.
		*\param[in] buffers
		*	The buffer views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addOutputStorageBuffer( BufferViewIdArray buffers
			, uint32_t binding );
		/**
		*\brief
		*	Creates an output storage buffer multi-pass attachment.
		*\remarks
		*	Enum binding overload of addOutputStorageBuffer.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] buffers
		*	The buffer views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		template< typename EnumT >
		Attachment const * addOutputStorageBufferT( BufferViewIdArray buffers
			, EnumT binding )
		{
			return addOutputStorageBuffer( std::move( buffers ), uint32_t( binding ) );
		}
		/**
		*\brief
		*	Creates an output storage buffer single-pass attachment.
		*\param[in] buffer
		*	The buffer view.
		*\param[in] binding
		*	The descriptor binding index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		Attachment const * addOutputStorageBuffer( BufferViewId buffer
			, uint32_t binding )
		{
			return addOutputStorageBuffer( BufferViewIdArray{ buffer }, binding );
		}
		/**
		*\brief
		*	Creates an output storage buffer single-pass attachment.
		*\remarks
		*	Enum binding overload of addOutputStorageBuffer.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] buffer
		*	The buffer view.
		*\param[in] binding
		*	The descriptor binding index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		template< typename EnumT >
		Attachment const * addOutputStorageBufferT( BufferViewId buffer
			, EnumT binding )
		{
			return addOutputStorageBufferT( BufferViewIdArray{ buffer }, binding );
		}
		/**
		*\brief
		*	Creates an output storage buffer multi-pass attachment that will be cleared at the beginning of the pass.
		*\param[in] buffers
		*	The buffer views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addClearableOutputStorageBuffer( BufferViewIdArray buffers
			, uint32_t binding );
		/**
		*\brief
		*	Creates an output storage buffer multi-pass attachment that will be cleared at the beginning of the pass.
		*\remarks
		*	Enum binding overload of addClearableOutputStorageBuffer.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] buffers
		*	The buffer views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		template< typename EnumT >
		Attachment const * addClearableOutputStorageBufferT( BufferViewIdArray buffers
			, EnumT binding )
		{
			return addClearableOutputStorageBuffer( std::move( buffers ), uint32_t( binding ) );
		}
		/**
		*\brief
		*	Creates an output storage buffer single-pass attachment that will be cleared at the beginning of the pass.
		*\param[in] buffer
		*	The buffer view.
		*\param[in] binding
		*	The descriptor binding index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		Attachment const * addClearableOutputStorageBuffer( BufferViewId buffer
			, uint32_t binding )
		{
			return addClearableOutputStorageBuffer( BufferViewIdArray{ buffer }, binding );
		}
		/**
		*\brief
		*	Creates an output storage buffer single-pass attachment that will be cleared at the beginning of the pass.
		*\remarks
		*	Enum binding overload of addClearableOutputStorageBuffer.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] buffer
		*	The buffer view.
		*\param[in] binding
		*	The descriptor binding index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		template< typename EnumT >
		Attachment const * addClearableOutputStorageBufferT( BufferViewId buffer
			, EnumT binding )
		{
			return addClearableOutputStorageBufferT( BufferViewIdArray{ buffer }, binding );
		}
		/**
		*\brief
		*	Creates an output storage image multi-pass attachment.
		*\remarks
		*	The image will be in VK_IMAGE_LAYOUT_GENERAL layout during the pass.
		*\param[in] view
		*	The image views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addOutputStorageImage( ImageViewIdArray view
			, uint32_t binding );
		/**
		*\brief
		*	Creates an output storage image multi-pass attachment.
		*\remarks
		*	Enum binding overload of addOutputStorageImage.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] views
		*	The image views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		template< typename EnumT >
		Attachment const * addOutputStorageImageT( ImageViewIdArray views
			, EnumT binding )
		{
			return addOutputStorageImage( std::move( views ), uint32_t( binding ) );
		}
		/**
		*\brief
		*	Creates an output storage image single-pass attachment.
		*\remarks
		*	The image will be in VK_IMAGE_LAYOUT_GENERAL layout during the pass.
		*\param[in] view
		*	The image view.
		*\param[in] binding
		*	The descriptor binding index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		Attachment const * addOutputStorageImage( ImageViewId view
			, uint32_t binding )
		{
			return addOutputStorageImage( ImageViewIdArray{ view }, binding );
		}
		/**
		*\brief
		*	Creates an output storage image single-pass attachment.
		*\remarks
		*	Enum binding overload of addOutputStorageImage.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] view
		*	The image view.
		*\param[in] binding
		*	The descriptor binding index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		template< typename EnumT >
		Attachment const * addOutputStorageImageT( ImageViewId view
			, EnumT binding )
		{
			return addOutputStorageImageT( ImageViewIdArray{ view }, binding );
		}
		/**
		*\brief
		*	Creates an output storage image multi-pass attachment that will be cleared at the beginning of the pass.
		*\remarks
		*	The image will be in VK_IMAGE_LAYOUT_GENERAL layout during the pass.
		*\param[in] views
		*	The image views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] clearValue
		*	The value used to clear the image.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addClearableOutputStorageImage( ImageViewIdArray views
			, uint32_t binding
			, ClearValue clearValue = ClearValue{} );
		/**
		*\brief
		*	Creates an output storage image multi-pass attachment that will be cleared at the beginning of the pass.
		*\remarks
		*	Enum binding overload of addClearableOutputStorageImage.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] views
		*	The image views, one per pass index.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] clearValue
		*	The value used to clear the image.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		template< typename EnumT >
		Attachment const * addClearableOutputStorageImageT( ImageViewIdArray views
			, EnumT binding
			, ClearValue clearValue = ClearValue{} )
		{
			return addClearableOutputStorageImage( std::move( views )
				, uint32_t( binding )
				, std::move( clearValue ) );
		}
		/**
		*\brief
		*	Creates an output storage image single-pass attachment that will be cleared at the beginning of the pass.
		*\remarks
		*	The image will be in VK_IMAGE_LAYOUT_GENERAL layout during the pass.
		*\param[in] view
		*	The image view.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] clearValue
		*	The value used to clear the image.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		Attachment const * addClearableOutputStorageImage( ImageViewId view
			, uint32_t binding
			, ClearValue clearValue = ClearValue{} )
		{
			return addClearableOutputStorageImage( ImageViewIdArray{ view }
				, binding
				, std::move( clearValue ) );
		}
		/**
		*\brief
		*	Creates an output storage image single-pass attachment that will be cleared at the beginning of the pass.
		*\remarks
		*	Enum binding overload of addClearableOutputStorageImage.
		*\tparam EnumT
		*	The enum type of the binding.
		*\param[in] view
		*	The image view.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] clearValue
		*	The value used to clear the image.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		template< typename EnumT >
		Attachment const * addClearableOutputStorageImageT( ImageViewId view
			, EnumT binding
			, ClearValue clearValue = ClearValue{} )
		{
			return addClearableOutputStorageImageT( ImageViewIdArray{ view }
				, binding
				, std::move( clearValue ) );
		}
		/**@}*/
#	pragma endregion
#	pragma region Transfer
		/**
		*\name
		*	Transfer
		*/
		/**@{*/
		/**
		*\brief
		*	Creates a transfer input buffer multi-pass attachment, from external buffer views.
		*\remarks
		*	The buffer is used as a transfer source (VK_ACCESS_TRANSFER_READ_BIT).
		*\param[in] views
		*	The buffer views, one per pass index.
		*/
		CRG_API void addInputTransferBuffer( BufferViewIdArray views );
		/**
		*\brief
		*	Creates a transfer input buffer single-pass attachment, from an external buffer view.
		*\remarks
		*	The buffer is used as a transfer source (VK_ACCESS_TRANSFER_READ_BIT).
		*\param[in] view
		*	The buffer view.
		*/
		void addInputTransferBuffer( BufferViewId view )
		{
			addInputTransferBuffer( BufferViewIdArray{ view } );
		}
		/**
		*\brief
		*	Creates a transfer input image multi-pass attachment, from external image views.
		*\remarks
		*	The image will be in VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL layout during the pass.
		*\param[in] views
		*	The image views, one per pass index.
		*/
		CRG_API void addInputTransferImage( ImageViewIdArray views );
		/**
		*\brief
		*	Creates a transfer input image single-pass attachment, from an external image view.
		*\remarks
		*	The image will be in VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL layout during the pass.
		*\param[in] view
		*	The image view.
		*/
		void addInputTransferImage( ImageViewId view )
		{
			addInputTransferImage( ImageViewIdArray{ view } );
		}
		/**
		*\brief
		*	Creates a transfer input attachment, from an existing image or buffer attachment.
		*\remarks
		*	The resource is used as a transfer source (VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL for images).
		*\param[in] attach
		*	The parent attachment (usually an output of a previous pass).
		*/
		CRG_API void addInputTransfer( Attachment const & attach );
		/**
		*\brief
		*	Creates a transfer input/output attachment, from an existing image or buffer attachment.
		*\param[in] attach
		*	The parent attachment (usually an output of a previous pass).
		*\param[in] flag
		*	Additional attachment flag, combined with Attachment::Flag::InOut (for example Attachment::Flag::NoTransition).
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addInOutTransfer( Attachment const & attach
			, Attachment::Flag flag = {} );
		/**
		*\brief
		*	Creates a transfer output buffer multi-pass attachment.
		*\remarks
		*	The buffer is used as a transfer destination (VK_ACCESS_TRANSFER_WRITE_BIT).
		*\param[in] buffers
		*	The buffer views, one per pass index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addOutputTransferBuffer( BufferViewIdArray buffers );
		/**
		*\brief
		*	Creates a transfer output buffer single-pass attachment.
		*\remarks
		*	The buffer is used as a transfer destination (VK_ACCESS_TRANSFER_WRITE_BIT).
		*\param[in] buffer
		*	The buffer view.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		Attachment const * addOutputTransferBuffer( BufferViewId buffer )
		{
			return addOutputTransferBuffer( BufferViewIdArray{ buffer } );
		}
		/**
		*\brief
		*	Creates a transfer output image multi-pass attachment.
		*\remarks
		*	The image will be in VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL layout during the pass.
		*\param[in] view
		*	The image views, one per pass index.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addOutputTransferImage( ImageViewIdArray view );
		/**
		*\brief
		*	Creates a transfer output image single-pass attachment.
		*\remarks
		*	The image will be in VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL layout during the pass.
		*\param[in] view
		*	The image view.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		Attachment const * addOutputTransferImage( ImageViewId view )
		{
			return addOutputTransferImage( ImageViewIdArray{ view } );
		}
		/**@}*/
#	pragma endregion
#	pragma region Target
		/**
		*\name
		*	Target
		*/
		/**@{*/
		/**
		*\brief
		*	Creates an input colour target multi-pass attachment.
		*\remarks
		*	The image content is loaded (VK_ATTACHMENT_LOAD_OP_LOAD) and not stored, in VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL layout.
		*\param[in] views
		*	The image views, one per pass index.
		*/
		CRG_API void addInputColourTargetImage( ImageViewIdArray views );
		/**
		*\brief
		*	Creates an input colour target single-pass attachment.
		*\remarks
		*	The image content is loaded (VK_ATTACHMENT_LOAD_OP_LOAD) and not stored, in VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL layout.
		*\param[in] view
		*	The image view.
		*/
		void addInputColourTargetImage( ImageViewId view )
		{
			return addInputColourTargetImage( ImageViewIdArray{ view } );
		}
		/**
		*\brief
		*	Creates an input depth target multi-pass attachment.
		*\remarks
		*	The depth content is loaded and not stored (read-only depth attachment).
		*\param[in] views
		*	The image views, one per pass index.
		*/
		CRG_API void addInputDepthTargetImage( ImageViewIdArray views );
		/**
		*\brief
		*	Creates an input depth target single-pass attachment.
		*\remarks
		*	The depth content is loaded and not stored (read-only depth attachment).
		*\param[in] view
		*	The image view.
		*/
		void addInputDepthTargetImage( ImageViewId view )
		{
			return addInputDepthTargetImage( ImageViewIdArray{ view } );
		}
		/**
		*\brief
		*	Creates an input stencil target multi-pass attachment.
		*\remarks
		*	The stencil content is loaded and not stored (read-only stencil attachment).
		*\param[in] views
		*	The image views, one per pass index.
		*/
		CRG_API void addInputStencilTargetImage( ImageViewIdArray views );
		/**
		*\brief
		*	Creates an input stencil target single-pass attachment.
		*\remarks
		*	The stencil content is loaded and not stored (read-only stencil attachment).
		*\param[in] view
		*	The image view.
		*/
		void addInputStencilTargetImage( ImageViewId view )
		{
			return addInputStencilTargetImage( ImageViewIdArray{ view } );
		}
		/**
		*\brief
		*	Creates an input depth and stencil target multi-pass attachment.
		*\remarks
		*	The depth and stencil contents are loaded and not stored (read-only depth/stencil attachment).
		*\param[in] views
		*	The image views, one per pass index.
		*/
		CRG_API void addInputDepthStencilTargetImage( ImageViewIdArray views );
		/**
		*\brief
		*	Creates an input depth and stencil target single-pass attachment.
		*\remarks
		*	The depth and stencil contents are loaded and not stored (read-only depth/stencil attachment).
		*\param[in] view
		*	The image view.
		*/
		void addInputDepthStencilTargetImage( ImageViewId view )
		{
			return addInputDepthStencilTargetImage( ImageViewIdArray{ view } );
		}
		/**
		*\brief
		*	Creates an input colour target attachment, from an existing image attachment.
		*\remarks
		*	The image content is loaded (VK_ATTACHMENT_LOAD_OP_LOAD) and not stored, in VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL layout.
		*\param[in] attach
		*	The parent image attachment (usually an output of a previous pass).
		*/
		CRG_API void addInputColourTarget( Attachment const & attach );
		/**
		*\brief
		*	Creates an input depth target attachment, from an existing image attachment.
		*\remarks
		*	The depth content is loaded and not stored (read-only depth attachment).
		*\param[in] attach
		*	The parent image attachment (usually an output of a previous pass).
		*/
		CRG_API void addInputDepthTarget( Attachment const & attach );
		/**
		*\brief
		*	Creates an input stencil target attachment, from an existing image attachment.
		*\remarks
		*	The stencil content is loaded and not stored (read-only stencil attachment).
		*\param[in] attach
		*	The parent image attachment (usually an output of a previous pass).
		*/
		CRG_API void addInputStencilTarget( Attachment const & attach );
		/**
		*\brief
		*	Creates an input depth and stencil target attachment, from an existing image attachment.
		*\remarks
		*	The depth and stencil contents are loaded and not stored (read-only depth/stencil attachment).
		*\param[in] attach
		*	The parent image attachment (usually an output of a previous pass).
		*/
		CRG_API void addInputDepthStencilTarget( Attachment const & attach );
		/**
		*\brief
		*	Creates an in/out colour target attachment, from an existing image attachment.
		*\remarks
		*	The image content is loaded (VK_ATTACHMENT_LOAD_OP_LOAD) and stored (VK_ATTACHMENT_STORE_OP_STORE).
		*\param[in] attach
		*	The parent image attachment (usually an output of a previous pass).
		*\param[in] blendState
		*	The colour blend state used for this attachment.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addInOutColourTarget( Attachment const & attach
			, PipelineColorBlendAttachmentState blendState = DefaultBlendState );
		/**
		*\brief
		*	Creates an in/out depth target attachment, from an existing image attachment.
		*\remarks
		*	The depth content is loaded and stored.
		*\param[in] attach
		*	The parent image attachment (usually an output of a previous pass).
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addInOutDepthTarget( Attachment const & attach );
		/**
		*\brief
		*	Creates an in/out stencil target attachment, from an existing image attachment.
		*\remarks
		*	The stencil content is loaded and stored.
		*\param[in] attach
		*	The parent image attachment (usually an output of a previous pass).
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addInOutStencilTarget( Attachment const & attach );
		/**
		*\brief
		*	Creates an in/out depth and stencil target attachment, from an existing image attachment.
		*\remarks
		*	The depth and stencil contents are loaded and stored.
		*\param[in] attach
		*	The parent image attachment (usually an output of a previous pass).
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addInOutDepthStencilTarget( Attachment const & attach );
		/**
		*\brief
		*	Creates an output colour target multi-pass attachment.
		*\remarks
		*	The image is cleared (VK_ATTACHMENT_LOAD_OP_CLEAR) and stored (VK_ATTACHMENT_STORE_OP_STORE).
		*\param[in] views
		*	The image views, one per pass index.
		*\param[in] clearValue
		*	The colour used to clear the image.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addOutputColourTarget( ImageViewIdArray views
			, ClearColorValue clearValue = ClearColorValue{} );
		/**
		*\brief
		*	Creates an output colour target single-pass attachment.
		*\remarks
		*	The image is cleared (VK_ATTACHMENT_LOAD_OP_CLEAR) and stored (VK_ATTACHMENT_STORE_OP_STORE).
		*\param[in] view
		*	The image view.
		*\param[in] clearValue
		*	The colour used to clear the image.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		Attachment const * addOutputColourTarget( ImageViewId view
			, ClearColorValue clearValue = ClearColorValue{} )
		{
			return addOutputColourTarget( ImageViewIdArray{ view }
			, std::move( clearValue ) );
		}
		/**
		*\brief
		*	Creates an output depth target multi-pass attachment.
		*\remarks
		*	The depth is cleared (VK_ATTACHMENT_LOAD_OP_CLEAR) and stored (VK_ATTACHMENT_STORE_OP_STORE).
		*\param[in] views
		*	The image views, one per pass index.
		*\param[in] clearValue
		*	The depth/stencil value used to clear the image.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addOutputDepthTarget( ImageViewIdArray views
			, ClearDepthStencilValue clearValue = ClearDepthStencilValue{} );
		/**
		*\brief
		*	Creates an output depth target single-pass attachment.
		*\remarks
		*	The depth is cleared (VK_ATTACHMENT_LOAD_OP_CLEAR) and stored (VK_ATTACHMENT_STORE_OP_STORE).
		*\param[in] view
		*	The image view.
		*\param[in] clearValue
		*	The depth/stencil value used to clear the image.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		Attachment const * addOutputDepthTarget( ImageViewId view
			, ClearDepthStencilValue clearValue = ClearDepthStencilValue{} )
		{
			return addOutputDepthTarget( ImageViewIdArray{ view }
			, std::move( clearValue ) );
		}
		/**
		*\brief
		*	Creates an output stencil target multi-pass attachment.
		*\remarks
		*	The stencil is cleared (VK_ATTACHMENT_LOAD_OP_CLEAR) and stored (VK_ATTACHMENT_STORE_OP_STORE).
		*\param[in] views
		*	The image views, one per pass index.
		*\param[in] clearValue
		*	The depth/stencil value used to clear the image.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addOutputStencilTarget( ImageViewIdArray views
			, ClearDepthStencilValue clearValue = ClearDepthStencilValue{} );
		/**
		*\brief
		*	Creates an output stencil target single-pass attachment.
		*\remarks
		*	The stencil is cleared (VK_ATTACHMENT_LOAD_OP_CLEAR) and stored (VK_ATTACHMENT_STORE_OP_STORE).
		*\param[in] view
		*	The image view.
		*\param[in] clearValue
		*	The depth/stencil value used to clear the image.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		Attachment const * addOutputStencilTarget( ImageViewId view
			, ClearDepthStencilValue clearValue = ClearDepthStencilValue{} )
		{
			return addOutputStencilTarget( ImageViewIdArray{ view }
			, std::move( clearValue ) );
		}
		/**
		*\brief
		*	Creates an output depth and stencil target multi-pass attachment.
		*\remarks
		*	The depth and stencil are cleared (VK_ATTACHMENT_LOAD_OP_CLEAR) and stored (VK_ATTACHMENT_STORE_OP_STORE).
		*\param[in] views
		*	The image views, one per pass index.
		*\param[in] clearValue
		*	The depth/stencil value used to clear the image.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		CRG_API Attachment const * addOutputDepthStencilTarget( ImageViewIdArray views
			, ClearDepthStencilValue clearValue = ClearDepthStencilValue{} );
		/**
		*\brief
		*	Creates an output depth and stencil target single-pass attachment.
		*\remarks
		*	The depth and stencil are cleared (VK_ATTACHMENT_LOAD_OP_CLEAR) and stored (VK_ATTACHMENT_STORE_OP_STORE).
		*\param[in] view
		*	The image view.
		*\param[in] clearValue
		*	The depth/stencil value used to clear the image.
		*\return
		*	The created attachment, which can be used as input of subsequent passes.
		*/
		Attachment const * addOutputDepthStencilTarget( ImageViewId view
			, ClearDepthStencilValue clearValue = ClearDepthStencilValue{} )
		{
			return addOutputDepthStencilTarget( ImageViewIdArray{ view }
			, std::move( clearValue ) );
		}
		/**@}*/
#	pragma endregion
#	pragma region Implicit
		/**
		*\name
		*	Implicit
		*/
		/**@{*/
		/**
		*\brief
		*	Creates an implicit buffer attachment.
		*\remarks
		*	This attachment will only be used to compute dependencies, and is considered an input, in that goal.
		*	The buffer will be transitioned to the wanted access state before the pass.
		*\param[in] attach
		*	The parent buffer attachment.
		*\param[in] wantedAccess
		*	The access mask and pipeline stage the buffer must be in, for this pass.
		*/
		CRG_API void addImplicit( Attachment const & attach
			, AccessState wantedAccess );
		/**
		*\brief
		*	Creates an implicit image attachment.
		*\remarks
		*	This attachment will only be used to compute dependencies, and is considered an input, in that goal.
		*	The image will be transitioned to the wanted layout before the pass.
		*\param[in] attach
		*	The parent image attachment.
		*\param[in] wantedLayout
		*	The layout the image must be in, for this pass.
		*/
		CRG_API void addImplicit( Attachment const & attach
			, ImageLayout wantedLayout );
		/**@}*/
#	pragma endregion
		/**@}*/
#pragma endregion
		/**
		*\name
		*	Graph compilation.
		*/
		/**@{*/
		/**
		*\brief
		*	Creates the runnable pass for this pass, using the RunnablePassCreator given at construction.
		*\param[in] context
		*	The graph context.
		*\param[in] graph
		*	The runnable graph.
		*\return
		*	The created runnable pass.
		*/
		CRG_API RunnablePassPtr createRunnable( GraphContext & context
			, RunnableGraph & graph )const;
		/**@}*/
		/**
		*\name
		*	Getters.
		*/
		/**@{*/
		/**
		*\return
		*	The full name of the pass, prefixed with the full name of its group hierarchy (separated by '/').
		*/
		CRG_API std::string getFullName()const;
		/**
		*\return
		*	The name of the pass, prefixed with the name of its group (separated by '/').
		*/
		CRG_API std::string getGroupName()const;
		/**
		*\return
		*	The pass name.
		*/
		std::string const & getName()const
		{
			return m_name;
		}
		/**
		*\return
		*	The iterator to the beginning of the attachments owned by this pass.
		*/
		auto begin()const
		{
			return m_ownAttaches.cbegin();
		}
		/**
		*\return
		*	The iterator to the end of the attachments owned by this pass.
		*/
		auto end()const
		{
			return m_ownAttaches.cend();
		}
		/**
		*\return
		*	The group containing this pass.
		*/
		FramePassGroup const & getGroup()const noexcept
		{
			return m_group;
		}
		/**
		*\return
		*	The frame graph containing this pass.
		*/
		FrameGraph const & getGraph()const noexcept
		{
			return m_graph;
		}
		/**
		*\return
		*	The pass ID, unique in the graph.
		*/
		uint32_t getId()const noexcept
		{
			return m_id;
		}
		/**
		*\return
		*	The uniform buffer attachments, sorted by descriptor binding.
		*/
		std::map< uint32_t, Attachment const * > const & getUniforms()const noexcept
		{
			return m_uniforms;
		}
		/**
		*\return
		*	The sampled image attachments, sorted by descriptor binding.
		*/
		std::map< uint32_t, SampledAttachment > const & getSampled()const noexcept
		{
			return m_sampled;
		}
		/**
		*\return
		*	The input (storage, transfer and implicit) attachments, sorted by descriptor binding.
		*\remarks
		*	Transfer and implicit attachments don't have a binding, they use internal keys, above the usual bindings range.
		*/
		std::map< uint32_t, Attachment const * > const & getInputs()const noexcept
		{
			return m_inputs;
		}
		/**
		*\return
		*	The input/output (storage and transfer) attachments, sorted by descriptor binding.
		*\remarks
		*	Transfer attachments don't have a binding, they use internal keys, above the usual bindings range.
		*/
		std::map< uint32_t, Attachment const * > const & getInouts()const noexcept
		{
			return m_inouts;
		}
		/**
		*\return
		*	The output (storage and transfer) attachments, sorted by descriptor binding.
		*\remarks
		*	Transfer attachments don't have a binding, they use internal keys, above the usual bindings range.
		*/
		std::map< uint32_t, Attachment const * > const & getOutputs()const noexcept
		{
			return m_outputs;
		}
		/**
		*\return
		*	The render target (colour, depth, stencil) attachments.
		*\remarks
		*	Output depth/stencil targets are placed at the front of the list.
		*/
		std::vector< Attachment const * > const & getTargets()const noexcept
		{
			return m_targets;
		}
		/**@}*/

	protected:
		friend struct FramePassGroup;
		/**
		*\name
		*	Construction.
		*/
		/**@{*/
		/**
		*\param[in] group
		*	The group containing the pass.
		*\param[in] graph
		*	The frame graph containing the pass.
		*\param[in] id
		*	The pass ID.
		*\param[in] name
		*	The pass name.
		*\param[in] runnableCreator
		*	The callback used to create the runnable pass, when the graph is compiled.
		*/
		CRG_API FramePass( FramePassGroup const & group
			, FrameGraph & graph
			, uint32_t id
			, std::string const & name
			, RunnablePassCreator runnableCreator );
		/**@}*/

	private:
		CRG_API Attachment const * addColourTarget( std::string const & name
			, Attachment::FlagKind flags
			, ImageViewIdArray views
			, AttachmentLoadOp loadOp
			, AttachmentStoreOp storeOp
			, ImageLayout wantedLayout = ImageLayout::eUndefined
			, ClearColorValue clearValue = ClearColorValue{}
			, PipelineColorBlendAttachmentState blendState = DefaultBlendState );
		CRG_API Attachment const * addDepthTarget( std::string const & name
			, Attachment::FlagKind flags
			, ImageViewIdArray views
			, AttachmentLoadOp loadOp
			, AttachmentStoreOp storeOp
			, ImageLayout wantedLayout = ImageLayout::eUndefined
			, ClearDepthStencilValue clearValue = ClearDepthStencilValue{} );
		CRG_API Attachment const * addStencilTarget( std::string const & name
			, Attachment::FlagKind flags
			, ImageAttachment::FlagKind stencilFlags
			, ImageViewIdArray views
			, AttachmentLoadOp stencilLoadOp
			, AttachmentStoreOp stencilStoreOp
			, ImageLayout wantedLayout = ImageLayout::eUndefined
			, ClearDepthStencilValue clearValue = ClearDepthStencilValue{} );
		CRG_API Attachment const * addDepthStencilTarget( std::string const & name
			, Attachment::FlagKind flags
			, ImageAttachment::FlagKind stencilFlags
			, ImageViewIdArray views
			, AttachmentLoadOp loadOp
			, AttachmentStoreOp storeOp
			, AttachmentLoadOp stencilLoadOp
			, AttachmentStoreOp stencilStoreOp
			, ImageLayout wantedLayout = ImageLayout::eUndefined
			, ClearDepthStencilValue clearValue = ClearDepthStencilValue{} );

		Attachment const * addOwnAttach( ImageViewIdArray views
			, std::string attachName
			, Attachment::FlagKind flags
			, ImageAttachment::FlagKind imageFlags
			, AttachmentLoadOp loadOp
			, AttachmentStoreOp storeOp
			, AttachmentLoadOp stencilLoadOp
			, AttachmentStoreOp stencilStoreOp
			, ClearValue clearValue
			, PipelineColorBlendAttachmentState blendState
			, ImageLayout wantedLayout
			, Attachment const * parent );
		Attachment const * addOwnAttach( BufferViewIdArray views
			, std::string attachName
			, Attachment::FlagKind flags
			, BufferAttachment::FlagKind bufferFlags
			, AccessState access
			, Attachment const * parent );
		Attachment * addOwnAttach( Attachment * mine
			, Attachment const * parent );

	private:
		FramePassGroup const & m_group;
		FrameGraph & m_graph;
		uint32_t m_id;
		std::map< uint32_t, Attachment const * > m_uniforms;
		std::map< uint32_t, SampledAttachment > m_sampled;
		std::map< uint32_t, Attachment const * > m_inputs;
		std::map< uint32_t, Attachment const * > m_inouts;
		std::map< uint32_t, Attachment const * > m_outputs;
		std::vector< Attachment const * > m_targets;
		RunnablePassCreator m_runnableCreator;
		std::string m_name;
		struct OwnAttachment
		{
			AttachmentPtr mine{};
			Attachment const * parent{};
		};
		std::unordered_map< Attachment const *, OwnAttachment > m_ownAttaches;
	};
}
