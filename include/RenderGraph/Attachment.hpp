/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "BufferViewData.hpp"
#include "ImageViewData.hpp"

#include <limits>

#ifdef None
#undef None
#endif

namespace crg
{
	/**
	*\brief
	*	Value used to represent an invalid descriptor binding index.
	*/
	static constexpr uint32_t InvalidBindingId = std::numeric_limits< uint32_t >::max();
	/**
	*\brief
	*	The description of a sampler (maps to VkSamplerCreateInfo members).
	*/
	struct SamplerDesc
	{
		/**
		*\brief
		*	The magnification filter.
		*/
		FilterMode magFilter{ FilterMode::eNearest };
		/**
		*\brief
		*	The minification filter.
		*/
		FilterMode minFilter{ FilterMode::eNearest };
		/**
		*\brief
		*	The mipmap filtering mode.
		*/
		MipmapMode mipmapMode{ MipmapMode::eNearest };
		/**
		*\brief
		*	The addressing mode for U coordinates outside [0, 1].
		*/
		WrapMode addressModeU{ WrapMode::eClampToEdge };
		/**
		*\brief
		*	The addressing mode for V coordinates outside [0, 1].
		*/
		WrapMode addressModeV{ WrapMode::eClampToEdge };
		/**
		*\brief
		*	The addressing mode for W coordinates outside [0, 1].
		*/
		WrapMode addressModeW{ WrapMode::eClampToEdge };
		/**
		*\brief
		*	The bias added to the computed mipmap level of detail.
		*/
		float mipLodBias{ 0.0f };
		/**
		*\brief
		*	The minimum value used to clamp the computed level of detail.
		*/
		float minLod{ -500.0f };
		/**
		*\brief
		*	The maximum value used to clamp the computed level of detail.
		*/
		float maxLod{ 500.0f };
		/**
		*\param[in] magFilter, minFilter
		*	The magnification and minification filters.
		*\param[in] mipmapMode
		*	The mipmap filtering mode.
		*\param[in] addressModeU, addressModeV, addressModeW
		*	The addressing modes for U, V and W coordinates.
		*\param[in] mipLodBias
		*	The level of detail bias.
		*\param[in] minLod, maxLod
		*	The level of detail clamping range.
		*/
		explicit constexpr SamplerDesc( FilterMode magFilter = FilterMode::eNearest
			, FilterMode minFilter = FilterMode::eNearest
			, MipmapMode mipmapMode = MipmapMode::eNearest
			, WrapMode addressModeU = WrapMode::eClampToEdge
			, WrapMode addressModeV = WrapMode::eClampToEdge
			, WrapMode addressModeW = WrapMode::eClampToEdge
			, float mipLodBias = 0.0f
			, float minLod = -500.0f
			, float maxLod = 500.0f )
			: magFilter{ magFilter }
			, minFilter{ minFilter }
			, mipmapMode{ mipmapMode }
			, addressModeU{ addressModeU }
			, addressModeV{ addressModeV }
			, addressModeW{ addressModeW }
			, mipLodBias{ mipLodBias }
			, minLod{ minLod }
			, maxLod{ maxLod }
		{
		}

	private:
		friend bool operator==( SamplerDesc const & lhs, SamplerDesc const & rhs ) = default;
	};
	/**
	*\brief
	*	An image attachment.
	*\remarks
	*	Holds the image specific data of an Attachment: the image views, the load/store operations,
	*	the clear value, the blend state, and the flags describing how the image is used by the pass.
	*/
	struct ImageAttachment
	{
		friend struct Attachment;
		friend struct FramePass;
		/**
		*\brief
		*	The flags qualifying the attachment.
		*/
		using FlagKind = uint16_t;
		/**
		*\brief
		*	The flags qualifying an image attachment.
		*\remarks
		*	An image attachment without any of the Sampled, Storage, Transfer, Transition, Depth and Stencil flags is a colour target.
		*/
		enum class Flag : FlagKind
		{
			/**
			*\brief
			*	No flag.
			*/
			None = 0x00,
			/**
			*\brief
			*	The image is sampled in a shader.
			*/
			Sampled = 0x01 << 0,
			/**
			*\brief
			*	The image is used as a storage image.
			*/
			Storage = 0x01 << 1,
			/**
			*\brief
			*	The image is used in a transfer operation.
			*/
			Transfer = 0x01 << 2,
			/**
			*\brief
			*	The image is a depth target.
			*/
			Depth = 0x01 << 3,
			/**
			*\brief
			*	The image is a stencil target.
			*/
			Stencil = 0x01 << 4,
			/**
			*\brief
			*	The stencil is cleared.
			*/
			StencilClearing = 0x01 << 5,
			/**
			*\brief
			*	The stencil is read.
			*/
			StencilInput = 0x01 << 6,
			/**
			*\brief
			*	The stencil is written.
			*/
			StencilOutput = 0x01 << 7,
			/**
			*\brief
			*	The attachment is only used to transition the image to a wanted layout (implicit attachment).
			*/
			Transition = 0x01 << 8,
			/**
			*\brief
			*	The image is a depth and stencil target.
			*/
			DepthStencil = Depth | Stencil,
			/**
			*\brief
			*	The stencil is read and written.
			*/
			StencilInOut = StencilInput | StencilOutput,
		};
		/**
		*\name
		*	Getters.
		*/
		/**@{*/
		/**
		*\param[in] index
		*	The pass index.
		*\return
		*	The image view for the given pass index (the only view, if there is only one).
		*/
		CRG_API ImageViewId view( uint32_t index = 0u )const;
		/**
		*\brief
		*	Computes the layout the image must be in, during the pass.
		*\param[in] separateDepthStencilLayouts
		*	\p true if VK_KHR_separate_depth_stencil_layouts is supported and enabled.
		*\param[in] isInput
		*	\p true if the attachment is read by the pass.
		*\param[in] isOutput
		*	\p true if the attachment is written by the pass.
		*\return
		*	The image layout.
		*/
		CRG_API ImageLayout getImageLayout( bool separateDepthStencilLayouts
			, bool isInput
			, bool isOutput )const;
		/**
		*\brief
		*	Computes the access mask used for the image, during the pass.
		*\param[in] isInput
		*	\p true if the attachment is read by the pass.
		*\param[in] isOutput
		*	\p true if the attachment is written by the pass.
		*\return
		*	The access flags.
		*/
		CRG_API AccessFlags getAccessMask( bool isInput
			, bool isOutput )const;
		/**
		*\brief
		*	Computes the pipeline stages in which the image is accessed, during the pass.
		*\param[in] isCompute
		*	\p true if the pass is a compute pass.
		*\return
		*	The pipeline stage flags.
		*/
		CRG_API PipelineStageFlags getPipelineStageFlags( bool isCompute )const;
		/**
		*\return
		*	The attachment flags.
		*/
		FlagKind getFlags()const
		{
			return flags;
		}
		/**
		*\return
		*	The format related flags (Depth and Stencil) of the attachment.
		*/
		FlagKind getFormatFlags()const
		{
			return FlagKind( flags & FlagKind( Flag::DepthStencil ) );
		}
		/**
		*\return
		*	The number of image views (one per pass index, or a single one).
		*/
		uint32_t getViewCount()const
		{
			return uint32_t( views.size() );
		}
		/**
		*\param[in] flag
		*	The flag to check.
		*\return
		*	\p true if all bits of \p flag are set.
		*/
		bool hasFlag( Flag flag )const
		{
			return Flag( flags & FlagKind( flag ) ) == flag;
		}
		/**
		*\return
		*	\p true if the image is sampled.
		*/
		bool isSampledView()const
		{
			return hasFlag( Flag::Sampled );
		}
		/**
		*\return
		*	\p true if the image is used as storage image.
		*/
		bool isStorageView()const
		{
			return hasFlag( Flag::Storage );
		}
		/**
		*\return
		*	\p true if the image is used in a transfer operation.
		*/
		bool isTransferView()const
		{
			return hasFlag( Flag::Transfer );
		}
		/**
		*\return
		*	\p true if the attachment is a transition (implicit) attachment.
		*/
		bool isTransitionView()const
		{
			return hasFlag( Flag::Transition );
		}
		/**
		*\return
		*	\p true if the image is a depth target.
		*/
		bool isDepthTarget()const
		{
			return hasFlag( Flag::Depth ) && !isTransitionView();
		}
		/**
		*\return
		*	\p true if the image is a stencil target.
		*/
		bool isStencilTarget()const
		{
			return hasFlag( Flag::Stencil ) && !isTransitionView();
		}
		/**
		*\return
		*	\p true if the image is a depth and stencil target.
		*/
		bool isDepthStencilTarget()const
		{
			return isDepthTarget() && isStencilTarget();
		}
		/**
		*\return
		*	\p true if the image is a colour target.
		*/
		bool isColourTarget()const
		{
			return !isSampledView()
				&& !isTransitionView()
				&& !isStorageView()
				&& !isTransferView()
				&& !isDepthTarget()
				&& !isStencilTarget();
		}
		/**
		*\return
		*	\p true if the image is a stencil clearing target.
		*/
		bool isStencilClearingTarget()const
		{
			return hasFlag( Flag::StencilClearing );
		}
		/**
		*\return
		*	\p true if the stencil is read.
		*/
		bool isStencilInputTarget()const
		{
			return hasFlag( Flag::StencilInput );
		}
		/**
		*\return
		*	\p true if the stencil is written.
		*/
		bool isStencilOutputTarget()const
		{
			return hasFlag( Flag::StencilOutput );
		}
		/**@}*/

	public:
		/**
		*\brief
		*	The image views, one per pass index (or a single one, used for all pass indices).
		*/
		ImageViewIdArray views{};
		/**
		*\brief
		*	The load operation for the colour or depth aspect.
		*/
		AttachmentLoadOp loadOp{};
		/**
		*\brief
		*	The store operation for the colour or depth aspect.
		*/
		AttachmentStoreOp storeOp{};
		/**
		*\brief
		*	The load operation for the stencil aspect.
		*/
		AttachmentLoadOp stencilLoadOp{};
		/**
		*\brief
		*	The store operation for the stencil aspect.
		*/
		AttachmentStoreOp stencilStoreOp{};
		/**
		*\brief
		*	The value used to clear the image.
		*/
		ClearValue clearValue{};
		/**
		*\brief
		*	The colour blend state, for colour targets.
		*/
		PipelineColorBlendAttachmentState blendState = DefaultBlendState;
		/**
		*\brief
		*	The layout wanted for the image, used by transition (implicit) attachments.
		*/
		ImageLayout wantedLayout{};
		/**
		*\brief
		*	The image attachment flags (combination of ImageAttachment::Flag).
		*/
		FlagKind flags{};

	private:
		ImageAttachment() = default;
		CRG_API explicit ImageAttachment( ImageViewIdArray view );
		CRG_API ImageAttachment( FlagKind flags
			, ImageViewIdArray views
			, AttachmentLoadOp loadOp
			, AttachmentStoreOp storeOp
			, AttachmentLoadOp stencilLoadOp
			, AttachmentStoreOp stencilStoreOp
			, ClearValue clearValue
			, PipelineColorBlendAttachmentState blendState
			, ImageLayout wantedLayout );

		friend bool operator==( ImageAttachment const & lhs
			, ImageAttachment const & rhs )noexcept
		{
			return lhs.flags == rhs.flags
				&& lhs.views == rhs.views
				&& lhs.loadOp == rhs.loadOp
				&& lhs.storeOp == rhs.storeOp
				&& lhs.stencilLoadOp == rhs.stencilLoadOp
				&& lhs.stencilStoreOp == rhs.stencilStoreOp
				&& lhs.clearValue == rhs.clearValue
				&& lhs.blendState == rhs.blendState;
		}

	};
	/**
	*\brief
	*	A buffer (uniform, storage or transfer) attachment.
	*\remarks
	*	Holds the buffer specific data of an Attachment: the buffer views, and the flags describing how the buffer is used by the pass.
	*/
	struct BufferAttachment
	{
		friend struct Attachment;
		friend struct FramePass;
		/**
		*\brief
		*	The flags qualifying a buffer attachment.
		*/
		using FlagKind = uint16_t;
		/**
		*\brief
		*	The flags qualifying a buffer attachment.
		*/
		enum class Flag : FlagKind
		{
			/**
			*\brief
			*	No flag.
			*/
			None = 0x00,
			/**
			*\brief
			*	The buffer is used as a uniform buffer.
			*/
			Uniform = 0x01 << 0,
			/**
			*\brief
			*	The buffer is used as a storage buffer.
			*/
			Storage = 0x01 << 1,
			/**
			*\brief
			*	The buffer is used in a transfer operation.
			*/
			Transfer = 0x01 << 2,
			/**
			*\brief
			*	The buffer is accessed through a texel buffer view (its view has a format).
			*/
			View = 0x01 << 3,
			/**
			*\brief
			*	The attachment is only used to transition the buffer to a wanted access state (implicit attachment).
			*/
			Transition = 0x01 << 4,
			/**
			*\brief
			*	Uniform texel buffer.
			*/
			UniformView = Uniform | View,
			/**
			*\brief
			*	Storage texel buffer.
			*/
			StorageView = Storage | View,
			/**
			*\brief
			*	Transition texel buffer.
			*/
			TransitionView = Transition | View,
		};
		/**
		*\param[in] index
		*	The pass index.
		*\return
		*	The buffer view for the given pass index (the only view, if there is only one).
		*/
		CRG_API BufferViewId buffer( uint32_t index = 0u )const;
		/**
		*\brief
		*	Computes the access mask used for the buffer, during the pass.
		*\param[in] isInput
		*	\p true if the attachment is read by the pass.
		*\param[in] isOutput
		*	\p true if the attachment is written by the pass.
		*\return
		*	The access flags.
		*/
		CRG_API AccessFlags getAccessMask( bool isInput
			, bool isOutput )const;
		/**
		*\brief
		*	Computes the pipeline stages in which the buffer is accessed, during the pass.
		*\param[in] isCompute
		*	\p true if the pass is a compute pass.
		*\return
		*	The pipeline stage flags.
		*/
		CRG_API PipelineStageFlags getPipelineStageFlags( bool isCompute )const;
		/**
		*\return
		*	The number of buffer views (one per pass index, or a single one).
		*/
		CRG_API uint32_t getBufferCount()const;
		/**
		*\return
		*	The attachment flags.
		*/
		FlagKind getFlags()const
		{
			return flags;
		}
		/**
		*\return
		*	The format related flags (View) of the attachment.
		*/
		FlagKind getFormatFlags()const
		{
			return FlagKind( flags & FlagKind( Flag::View ) );
		}
		/**
		*\param[in] flag
		*	The flag to check.
		*\return
		*	\p true if all bits of \p flag are set.
		*/
		bool hasFlag( Flag flag )const
		{
			return Flag( flags & FlagKind( flag ) ) == flag;
		}
		/**
		*\return
		*	\p true if the buffer is used as uniform buffer.
		*/
		bool isUniform()const
		{
			return hasFlag( Flag::Uniform );
		}
		/**
		*\return
		*	\p true if the buffer is used as storage buffer.
		*/
		bool isStorage()const
		{
			return hasFlag( Flag::Storage );
		}
		/**
		*\return
		*	\p true if the buffer is used in a transfer operation.
		*/
		bool isTransfer()const
		{
			return hasFlag( Flag::Transfer );
		}
		/**
		*\return
		*	\p true if the attachment is a transition (implicit) attachment.
		*/
		bool isTransition()const
		{
			return hasFlag( Flag::Transition );
		}
		/**
		*\return
		*	\p true if the buffer is accessed through a texel buffer view.
		*/
		bool isView()const
		{
			return hasFlag( Flag::View );
		}
		/**
		*\return
		*	\p true if the buffer is used as uniform texel buffer.
		*/
		bool isUniformView()const
		{
			return isUniform() && isView();
		}
		/**
		*\return
		*	\p true if the buffer is used as storage texel buffer.
		*/
		bool isStorageView()const
		{
			return isStorage() && isView();
		}
		/**
		*\return
		*	\p true if the attachment is a transition (implicit) attachment, for a texel buffer.
		*/
		bool isTransitionView()const
		{
			return isTransition() && isView();
		}

	public:
		/**
		*\brief
		*	The buffer views, one per pass index (or a single one, used for all pass indices).
		*/
		BufferViewIdArray buffers;
		/**
		*\brief
		*	The buffer attachment flags (combination of BufferAttachment::Flag).
		*/
		FlagKind flags{};
		/**
		*\brief
		*	The access state wanted for the buffer, used by transition (implicit) attachments.
		*/
		AccessState wantedAccess{};

	private:
		BufferAttachment() = default;
		CRG_API explicit BufferAttachment( BufferViewIdArray view );
		CRG_API BufferAttachment( FlagKind flags
			, BufferViewIdArray views
			, AccessState access = {} );

		friend bool operator==( BufferAttachment const & lhs
			, BufferAttachment const & rhs )noexcept
		{
			return lhs.flags == rhs.flags
				&& lhs.buffers == rhs.buffers;
		}
	};
	/**
	*\brief
	*	An attachment to a pass.
	*\remarks
	*	Describes how a pass uses an image or a buffer.
	*	The graph uses these attachments to compute the dependencies between passes, and the transitions between them.
	*/
	struct Attachment
	{
		friend struct FramePass;
		friend class FrameGraph;
		/**
		*\brief
		*	Passkey restricting the use of some constructors to FramePass and Attachment.
		*/
		class Token
		{
			friend struct Attachment;
			friend struct FramePass;

		private:
			Token() noexcept = default;
		};
		/**
		*\brief
		*	A source of a merged attachment.
		*\remarks
		*	When an attachment is built from merged views (see FrameGraph::mergeViews and FrameGraph::mergeAttachments),
		*	each of the merged attachments is a source of the resulting one.
		*/
		struct Source
		{
			/**
			*\brief
			*	Creates an image source.
			*\param[in] parent
			*	The source attachment.
			*\param[in] pass
			*	The pass owning the source attachment.
			*\param[in] imgAttach
			*	The source image attachment data.
			*/
			Source( Attachment const * parent
				, FramePass const * pass
				, ImageAttachment const & imgAttach )
				: parent{ parent }
				, pass{ pass }
				, imageAttach{ &imgAttach }
			{
			}
			/**
			*\brief
			*	Creates a buffer source.
			*\param[in] parent
			*	The source attachment.
			*\param[in] pass
			*	The pass owning the source attachment.
			*\param[in] bufAttach
			*	The source buffer attachment data.
			*/
			Source( Attachment const * parent
				, FramePass const * pass
				, BufferAttachment const & bufAttach )
				: parent{ parent }
				, pass{ pass }
				, bufferAttach{ &bufAttach }
			{
			}
			/**
			*\brief
			*	Creates a source owning its attachment.
			*\param[in] sourceAttach
			*	The source attachment, ownership is taken.
			*/
			explicit Source( AttachmentPtr sourceAttach )
				: pass{ sourceAttach->pass }
				, imageAttach{ sourceAttach->isImage() ? &sourceAttach->imageAttach : nullptr }
				, bufferAttach{ sourceAttach->isBuffer() ? &sourceAttach->bufferAttach : nullptr }
				, attach{ std::move( sourceAttach ) }
			{
			}

			/**
			*\brief
			*	The original source attachment, if any.
			*/
			Attachment const * parent{};
			/**
			*\brief
			*	The pass owning the source attachment.
			*/
			FramePass const * pass{};
			/**
			*\brief
			*	The source image attachment data (for image attachments).
			*/
			ImageAttachment const * imageAttach{};
			/**
			*\brief
			*	The source buffer attachment data (for buffer attachments).
			*/
			BufferAttachment const * bufferAttach{};
			/**
			*\brief
			*	The attachment owned by this source.
			*/
			AttachmentPtr attach;
		};
		/**
		*\brief
		*	The flags qualifying an Attachment.
		*/
		using FlagKind = uint16_t;
		/**
		*\brief
		*	The flags qualifying an Attachment.
		*/
		enum class Flag : FlagKind
		{
			/**
			*\brief
			*	No flag.
			*/
			None = 0x00,
			/**
			*\brief
			*	The attachment is read by the pass.
			*/
			Input = 0x01 << 0,
			/**
			*\brief
			*	The attachment is written by the pass.
			*/
			Output = 0x01 << 1,
			/**
			*\brief
			*	The attachment is an image attachment.
			*/
			Image = 0x01 << 2,
			/**
			*\brief
			*	The attachment is a buffer attachment.
			*/
			Buffer = 0x01 << 3,
			/**
			*\brief
			*	The runnable pass won't perform the automatic layout/access transition for this attachment.
			*/
			NoTransition = 0x01 << 4,
			/**
			*\brief
			*	The attachment is cleared at the beginning of the pass.
			*/
			Clearable = 0x01 << 5,
			/**
			*\brief
			*	The attachment is read and written by the pass.
			*/
			InOut = Input | Output,
		};
		/**
		*\brief
		*	Copy constructor.
		*\remarks
		*	The sources are not copied.
		*/
		CRG_API Attachment( Attachment const & rhs );
		/**
		*\brief
		*	Copy assignment operator.
		*\remarks
		*	The sources are not copied.
		*/
		CRG_API Attachment & operator=( Attachment const & rhs );
		/**
		*\brief
		*	Move constructor.
		*/
		Attachment( Attachment && rhs )noexcept = default;
		/**
		*\brief
		*	Move assignment operator.
		*/
		Attachment & operator=( Attachment && rhs )noexcept = default;
		/**
		*\name
		*	Getters.
		*/
		/**@{*/
		/**
		*\return
		*	The number of image views, 0 if this is not an image attachment.
		*/
		CRG_API uint32_t getViewCount()const;
		/**
		*\return
		*	The number of buffer views, 0 if this is not a buffer attachment.
		*/
		CRG_API uint32_t getBufferCount()const;
		/**
		*\param[in] index
		*	The pass index.
		*\return
		*	The image view for the given pass index, an invalid ID if this is not an image attachment.
		*/
		CRG_API ImageViewId view( uint32_t index = 0u )const;
		/**
		*\param[in] index
		*	The pass index.
		*\return
		*	The buffer view for the given pass index, an invalid ID if this is not a buffer attachment.
		*/
		CRG_API BufferViewId buffer( uint32_t index = 0u )const;
		/**
		*\brief
		*	Computes the layout the image must be in, during the pass.
		*\remarks
		*	Must only be called on image attachments.
		*\param[in] separateDepthStencilLayouts
		*	\p true if VK_KHR_separate_depth_stencil_layouts is supported and enabled.
		*\return
		*	The image layout.
		*/
		CRG_API ImageLayout getImageLayout( bool separateDepthStencilLayouts )const;
		/**
		*\return
		*	The access mask used for the image or buffer, during the pass.
		*/
		CRG_API AccessFlags getAccessMask()const;
		/**
		*\brief
		*	Computes the pipeline stages in which the image or buffer is accessed, during the pass.
		*\param[in] isCompute
		*	\p true if the pass is a compute pass.
		*\return
		*	The pipeline stage flags.
		*/
		CRG_API PipelineStageFlags getPipelineStageFlags( bool isCompute )const;
		/**
		*\param[in] index
		*	The source index.
		*\return
		*	The source attachment at given index, or this attachment if it has no source.
		*/
		CRG_API Attachment const * getSource( uint32_t index )const;
		/**
		*\return
		*	The attachment flags.
		*/
		FlagKind getFlags()const
		{
			return flags;
		}
		/**
		*\param[in] flag
		*	The flag to check.
		*\return
		*	\p true if all bits of \p flag are set.
		*/
		bool hasFlag( Flag flag )const
		{
			return Flag( flags & FlagKind( flag ) ) == flag;
		}
		/**
		*\return
		*	\p true if the runnable pass must not perform the automatic transition for this attachment.
		*/
		bool isNoTransition()const
		{
			return hasFlag( Flag::NoTransition );
		}
		/**
		*\return
		*	\p true if the attachment is read by the pass.
		*/
		bool isInput()const
		{
			return hasFlag( Flag::Input );
		}
		/**
		*\return
		*	\p true if the attachment is written by the pass.
		*/
		bool isOutput()const
		{
			return hasFlag( Flag::Output );
		}
		/**
		*\return
		*	\p true if the attachment is read and written by the pass.
		*/
		bool isInOut()const
		{
			return isInput() && isOutput();
		}
		/**
		*\return
		*	\p true if this is an image attachment.
		*/
		bool isImage()const
		{
			return hasFlag( Flag::Image );
		}
		/**
		*\return
		*	\p true if this is a buffer attachment.
		*/
		bool isBuffer()const
		{
			return hasFlag( Flag::Buffer );
		}
		/**
		*\return
		*	\p true if the attachment is cleared at the beginning of the pass.
		*/
		bool isClearable()const
		{
			return hasFlag( Flag::Clearable );
		}
		/**
		*\return
		*	\p true if this is a uniform buffer attachment.
		*/
		bool isUniformBuffer()const
		{
			return isBuffer() && bufferAttach.isUniform();
		}
		/**
		*\return
		*	\p true if this is a uniform texel buffer attachment.
		*/
		bool isUniformBufferView()const
		{
			return isBuffer() && bufferAttach.isUniformView();
		}
		/**
		*\return
		*	\p true if this is a storage buffer attachment.
		*/
		bool isStorageBuffer()const
		{
			return isBuffer() && bufferAttach.isStorage();
		}
		/**
		*\return
		*	\p true if this is a transfer buffer attachment.
		*/
		bool isTransferBuffer()const
		{
			return isBuffer() && bufferAttach.isTransfer();
		}
		/**
		*\return
		*	\p true if this is a transfer source buffer attachment.
		*/
		bool isTransferInputBuffer()const
		{
			return isInput() && isTransferBuffer();
		}
		/**
		*\return
		*	\p true if this is a transfer destination buffer attachment.
		*/
		bool isTransferOutputBuffer()const
		{
			return isOutput() && isTransferBuffer();
		}
		/**
		*\return
		*	\p true if this is an output buffer attachment, cleared at the beginning of the pass.
		*/
		bool isClearableBuffer()const
		{
			return isBuffer()
				&& isOutput()
				&& isClearable();
		}
		/**
		*\return
		*	\p true if this is an output image attachment, cleared at the beginning of the pass.
		*/
		bool isClearableImage()const
		{
			return isImage()
				&& isOutput()
				&& isClearable();
		}
		/**
		*\return
		*	\p true if this is a storage texel buffer attachment.
		*/
		bool isStorageBufferView()const
		{
			return isBuffer() && bufferAttach.isStorageView();
		}
		/**
		*\return
		*	\p true if this is a transition (implicit) buffer attachment.
		*/
		bool isTransitionBuffer()const
		{
			return isBuffer() && bufferAttach.isTransition();
		}
		/**
		*\return
		*	\p true if this is a transition (implicit) texel buffer attachment.
		*/
		bool isTransitionBufferView()const
		{
			return isBuffer() && bufferAttach.isTransitionView();
		}
		/**
		*\return
		*	\p true if this is a texel buffer attachment.
		*/
		bool isBufferView()const
		{
			return isBuffer() && bufferAttach.isView();
		}
		/**
		*\return
		*	\p true if this is a sampled image attachment.
		*/
		bool isSampledImageView()const
		{
			return isImage() && imageAttach.isSampledView();
		}
		/**
		*\return
		*	\p true if this is a storage image attachment.
		*/
		bool isStorageImageView()const
		{
			return isImage() && imageAttach.isStorageView();
		}
		/**
		*\return
		*	\p true if this is a transfer image attachment.
		*/
		bool isTransferImageView()const
		{
			return isImage() && imageAttach.isTransferView();
		}
		/**
		*\return
		*	\p true if this is a transition (implicit) image attachment.
		*/
		bool isTransitionImageView()const
		{
			return isImage() && imageAttach.isTransitionView();
		}
		/**
		*\return
		*	\p true if this is a depth target attachment.
		*/
		bool isDepthImageTarget()const
		{
			return isImage() && imageAttach.isDepthTarget();
		}
		/**
		*\return
		*	\p true if this is a stencil target attachment.
		*/
		bool isStencilImageTarget()const
		{
			return isImage() && imageAttach.isStencilTarget();
		}
		/**
		*\return
		*	\p true if this is a colour target attachment.
		*/
		bool isColourImageTarget()const
		{
			return !isSampledImageView()
				&& !isTransitionImageView()
				&& !isStorageImageView()
				&& !isTransferImageView()
				&& !isDepthImageTarget()
				&& !isStencilImageTarget();
		}
		/**
		*\return
		*	\p true if this is a colour target attachment, read by the pass.
		*/
		bool isColourInputImageTarget()const
		{
			return isInput() && isColourImageTarget();
		}
		/**
		*\return
		*	\p true if this is a colour target attachment, written by the pass.
		*/
		bool isColourOutputImageTarget()const
		{
			return isOutput() && isColourImageTarget();
		}
		/**
		*\return
		*	\p true if this is a colour target attachment, read and written by the pass.
		*/
		bool isColourInOutImageTarget()const
		{
			return isInput() && isOutput() && isColourImageTarget();
		}
		/**
		*\return
		*	\p true if this is a depth target attachment, read by the pass.
		*/
		bool isDepthInputImageTarget()const
		{
			return isInput() && isDepthImageTarget();
		}
		/**
		*\return
		*	\p true if this is a depth target attachment, written by the pass.
		*/
		bool isDepthOutputImageTarget()const
		{
			return isOutput() && isDepthImageTarget();
		}
		/**
		*\return
		*	\p true if this is a depth target attachment, read and written by the pass.
		*/
		bool isDepthInOutImageTarget()const
		{
			return isInput() && isOutput() && isDepthImageTarget();
		}
		/**
		*\return
		*	\p true if this is a stencil clearing target attachment.
		*/
		bool isStencilClearingImageTarget()const
		{
			return isImage() && imageAttach.isStencilClearingTarget();
		}
		/**
		*\return
		*	\p true if this is a stencil target attachment, which stencil is read by the pass.
		*/
		bool isStencilInputImageTarget()const
		{
			return isImage() && imageAttach.isStencilInputTarget();
		}
		/**
		*\return
		*	\p true if this is a stencil target attachment, which stencil is written by the pass.
		*/
		bool isStencilOutputImageTarget()const
		{
			return isImage() && imageAttach.isStencilOutputTarget();
		}
		/**
		*\return
		*	\p true if this is a stencil target attachment, which stencil is read and written by the pass.
		*/
		bool isStencilInOutImageTarget()const
		{
			return isStencilInputImageTarget() && isStencilOutputImageTarget();
		}
		/**
		*\return
		*	\p true if this is a depth and stencil target attachment, read by the pass.
		*/
		bool isDepthStencilInputImageTarget()const
		{
			return isDepthInputImageTarget() && isStencilInputImageTarget();
		}
		/**
		*\return
		*	\p true if this is a depth and stencil target attachment, written by the pass.
		*/
		bool isDepthStencilOutputImageTarget()const
		{
			return isDepthOutputImageTarget() && isStencilOutputImageTarget();
		}
		/**
		*\return
		*	\p true if this is a depth and stencil target attachment, read and written by the pass.
		*/
		bool isDepthStencilInOutImageTarget()const
		{
			return isDepthInOutImageTarget() && isStencilInOutImageTarget();
		}
		/**
		*\return
		*	\p true if this is a transfer source image attachment.
		*/
		bool isTransferInputImageView()const
		{
			return isInput() && isTransferImageView();
		}
		/**
		*\return
		*	\p true if this is a transfer destination image attachment.
		*/
		bool isTransferOutputImageView()const
		{
			return isOutput() && isTransferImageView();
		}
		/**
		*\return
		*	\p true if this is a storage image attachment, read by the pass.
		*/
		bool isStorageInputImageView()const
		{
			return isInput() && isStorageImageView();
		}
		/**
		*\return
		*	\p true if this is a storage image attachment, written by the pass.
		*/
		bool isStorageOutputImageView()const
		{
			return isOutput() && isStorageImageView();
		}
		/**
		*\return
		*	The subresource range of the first buffer view.
		*/
		BufferSubresourceRange const & getBufferRange()const
		{
			return getSubresourceRange( bufferAttach.buffer() );
		}
		/**
		*\return
		*	The image clear value.
		*/
		ClearValue const & getClearValue()const
		{
			return imageAttach.clearValue;
		}
		/**
		*\return
		*	The image load operation (colour or depth aspect).
		*/
		AttachmentLoadOp getLoadOp()const
		{
			return imageAttach.loadOp;
		}
		/**
		*\return
		*	The image stencil load operation.
		*/
		AttachmentLoadOp getStencilLoadOp()const
		{
			return imageAttach.stencilLoadOp;
		}
		/**
		*\return
		*	The image store operation (colour or depth aspect).
		*/
		AttachmentStoreOp getStoreOp()const
		{
			return imageAttach.storeOp;
		}
		/**
		*\return
		*	The image stencil store operation.
		*/
		AttachmentStoreOp getStencilStoreOp()const
		{
			return imageAttach.stencilStoreOp;
		}
		/**
		*\return
		*	The colour blend state.
		*/
		PipelineColorBlendAttachmentState getBlendState()const
		{
			return imageAttach.blendState;
		}
		/**@}*/
		/**
		*\brief
		*	Creates a default empty image attachment, not bound to any pass.
		*\param[in] views
		*	The image views.
		*\return
		*	The created attachment.
		*/
		static Attachment createDefault( ImageViewIdArray views )
		{
			return Attachment{ std::move( views ) };
		}
		/**
		*\brief
		*	Creates a default empty buffer attachment, not bound to any pass.
		*\param[in] views
		*	The buffer views.
		*\return
		*	The created attachment.
		*/
		static Attachment createDefault( BufferViewIdArray views )
		{
			return Attachment{ std::move( views ) };
		}
		/**
		*\brief
		*	Creates a default empty image attachment, not bound to any pass.
		*\param[in] view
		*	The image view.
		*\return
		*	The created attachment.
		*/
		static Attachment createDefault( ImageViewId view )
		{
			return createDefault( ImageViewIdArray{ view } );
		}
		/**
		*\brief
		*	Creates a default empty buffer attachment, not bound to any pass.
		*\param[in] view
		*	The buffer view.
		*\return
		*	The created attachment.
		*/
		static Attachment createDefault( BufferViewId view )
		{
			return createDefault( BufferViewIdArray{ view } );
		}
		/**
		*\name
		*	Members.
		*/
		/**@{*/
		/**
		*\brief
		*	The pass owning this attachment, \p nullptr for default or merged attachments.
		*/
		FramePass const * pass{};
		/**
		*\brief
		*	The attachment name.
		*/
		std::string name{};
		/**
		*\brief
		*	The image specific data, for image attachments.
		*/
		ImageAttachment imageAttach{};
		/**
		*\brief
		*	The buffer specific data, for buffer attachments.
		*/
		BufferAttachment bufferAttach{};
		/**
		*\brief
		*	The sources, for attachments built from merged views.
		*/
		std::vector< Source > source{};
		/**
		*\brief
		*	The attachment flags (combination of Attachment::Flag).
		*/
		FlagKind flags{};
		/**@}*/
		/**
		*\brief
		*	Creates a copy of an image attachment, using the given view.
		*\param[in] view
		*	The image view, replacing the origin's views.
		*\param[in] origin
		*	The attachment to copy.
		*/
		CRG_API Attachment( ImageViewId view
			, Attachment const & origin );
		/**
		*\brief
		*	Creates a copy of a buffer attachment, using the given view.
		*\param[in] view
		*	The buffer view, replacing the origin's views.
		*\param[in] origin
		*	The attachment to copy.
		*/
		CRG_API Attachment( BufferViewId view
			, Attachment const & origin );
		/**
		*\brief
		*	Creates an image attachment, not bound to any pass.
		*\param[in] view
		*	The image views.
		*/
		CRG_API explicit Attachment( ImageViewIdArray view );
		/**
		*\brief
		*	Creates a buffer attachment, not bound to any pass.
		*\param[in] view
		*	The buffer views.
		*/
		CRG_API explicit Attachment( BufferViewIdArray view );
		/**
		*\brief
		*	Creates an image attachment from existing image attachment data.
		*\remarks
		*	Restricted to FramePass and Attachment, through the Token.
		*\param[in] flags
		*	The attachment flags.
		*\param[in] name
		*	The attachment name.
		*\param[in] pass
		*	The pass owning the attachment.
		*\param[in] attach
		*	The image attachment data.
		*\param[in] token
		*	The passkey.
		*/
		Attachment( FlagKind flags
			, std::string name
			, FramePass const * pass
			, ImageAttachment attach
			, Token token );
		/**
		*\brief
		*	Creates a buffer attachment from existing buffer attachment data.
		*\remarks
		*	Restricted to FramePass and Attachment, through the Token.
		*\param[in] flags
		*	The attachment flags.
		*\param[in] name
		*	The attachment name.
		*\param[in] pass
		*	The pass owning the attachment.
		*\param[in] attach
		*	The buffer attachment data.
		*\param[in] token
		*	The passkey.
		*/
		Attachment( FlagKind flags
			, std::string name
			, FramePass const * pass
			, BufferAttachment attach
			, Token token );
		/**
		*\brief
		*	Creates an image attachment for a pass.
		*\remarks
		*	Restricted to FramePass and Attachment, through the Token.
		*	The Input (resp. Output) flag is added if a load operation is eLoad (resp. a store operation is eStore).
		*\param[in] flags
		*	The attachment flags.
		*\param[in] pass
		*	The pass owning the attachment.
		*\param[in] name
		*	The attachment name.
		*\param[in] imageFlags
		*	The image attachment flags.
		*\param[in] views
		*	The image views, one per pass index.
		*\param[in] loadOp, storeOp
		*	The load and store operations for colour or depth aspect.
		*\param[in] stencilLoadOp, stencilStoreOp
		*	The load and store operations for stencil aspect.
		*\param[in] clearValue
		*	The clear value.
		*\param[in] blendState
		*	The colour blend state.
		*\param[in] wantedLayout
		*	The wanted image layout.
		*\param[in] token
		*	The passkey.
		*/
		Attachment( FlagKind flags
			, FramePass const & pass
			, std::string name
			, ImageAttachment::FlagKind imageFlags
			, ImageViewIdArray views
			, AttachmentLoadOp loadOp
			, AttachmentStoreOp storeOp
			, AttachmentLoadOp stencilLoadOp
			, AttachmentStoreOp stencilStoreOp
			, ClearValue clearValue
			, PipelineColorBlendAttachmentState blendState
			, ImageLayout wantedLayout
			, Token token );
		/**
		*\brief
		*	Creates a buffer attachment for a pass.
		*\remarks
		*	Restricted to FramePass and Attachment, through the Token.
		*\param[in] flags
		*	The attachment flags.
		*\param[in] pass
		*	The pass owning the attachment.
		*\param[in] name
		*	The attachment name.
		*\param[in] bufferFlags
		*	The buffer attachment flags.
		*\param[in] views
		*	The buffer views, one per pass index.
		*\param[in] wantedAccess
		*	The wanted access state.
		*\param[in] token
		*	The passkey.
		*/
		Attachment( FlagKind flags
			, FramePass const & pass
			, std::string name
			, BufferAttachment::FlagKind bufferFlags
			, BufferViewIdArray views
			, AccessState wantedAccess
			, Token token );

	private:
		void initSources();

		friend bool operator==( Attachment const & lhs
			, Attachment const & rhs )
		{
			return lhs.pass == rhs.pass
				&& lhs.flags == rhs.flags
				&& lhs.imageAttach == rhs.imageAttach
				&& lhs.bufferAttach == rhs.bufferAttach;
		}
	};
}
