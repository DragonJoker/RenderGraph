/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "FrameGraphStructs.hpp"

#include <assert.h>

namespace crg
{
	/**
	*\brief
	*	Retrieves the name of a pixel format.
	*\param[in] v
	*	The format.
	*\return
	*	A short lowercase name of the format, "undefined" for unknown formats.
	*/
	CRG_API std::string_view getName( PixelFormat v );
	/**
	*\brief
	*	Retrieves the name of a filter mode.
	*\param[in] v
	*	The filter mode.
	*\return
	*	"nearest" or "linear".
	*/
	CRG_API std::string_view getName( FilterMode v );
	/**
	*\brief
	*	Retrieves the name of a mipmap mode.
	*\param[in] v
	*	The mipmap mode.
	*\return
	*	"nearest" or "linear".
	*/
	CRG_API std::string_view getName( MipmapMode v );
	/**
	*\brief
	*	Retrieves the name of a wrap mode.
	*\param[in] v
	*	The wrap mode.
	*\return
	*	The lowercase wrap mode name (e.g. "clamp_to_edge").
	*/
	CRG_API std::string_view getName( WrapMode v );

	/**
	*\brief
	*	Retrieves the creation flags of an image.
	*\param[in] image
	*	The image.
	*\return
	*	The image creation flags.
	*/
	CRG_API ImageCreateFlags getImageCreateFlags( ImageId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the creation flags of the image of a view.
	*\param[in] image
	*	The image view.
	*\return
	*	The creation flags of the viewed image.
	*/
	CRG_API ImageCreateFlags getImageCreateFlags( ImageViewId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the extent of an image.
	*\param[in] image
	*	The image.
	*\return
	*	The image extent.
	*/
	CRG_API Extent3D const & getExtent( ImageId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the extent of the image of a view.
	*\remarks
	*	This is the extent of the whole image (mip level 0), see getMipExtent for the extent of the view.
	*\param[in] image
	*	The image view.
	*\return
	*	The extent of the viewed image.
	*/
	CRG_API Extent3D const & getExtent( ImageViewId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the allocated size of a buffer.
	*\param[in] image
	*	The buffer.
	*\return
	*	The buffer page size multiplied by its allocated pages count.
	*/
	CRG_API DeviceSize getSize( BufferId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the size of a buffer view.
	*\param[in] image
	*	The buffer view.
	*\return
	*	The size of the view range (may be VK_WHOLE_SIZE).
	*/
	CRG_API DeviceSize getSize( BufferViewId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the extent of an image view base mip level.
	*\param[in] image
	*	The image view.
	*\return
	*	The extent of the viewed image, divided by 2 for each mip level up to the view base mip level.
	*/
	CRG_API Extent3D getMipExtent( ImageViewId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the format of an image.
	*\param[in] image
	*	The image.
	*\return
	*	The image format.
	*/
	CRG_API PixelFormat getFormat( ImageId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the format of an image view.
	*\param[in] image
	*	The image view.
	*\return
	*	The view format.
	*/
	CRG_API PixelFormat getFormat( ImageViewId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the type of an image.
	*\param[in] image
	*	The image.
	*\return
	*	The image type.
	*/
	CRG_API ImageType getImageType( ImageId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the type of the image of a view.
	*\param[in] image
	*	The image view.
	*\return
	*	The type of the viewed image.
	*/
	CRG_API ImageType getImageType( ImageViewId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the type of an image view.
	*\param[in] image
	*	The image view.
	*\return
	*	The view type.
	*/
	CRG_API ImageViewType getImageViewType( ImageViewId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the mip levels count of an image.
	*\param[in] image
	*	The image.
	*\return
	*	The image mip levels count.
	*/
	CRG_API uint32_t getMipLevels( ImageId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the mip levels count of an image view.
	*\param[in] image
	*	The image view.
	*\return
	*	The level count of the view subresource range.
	*/
	CRG_API uint32_t getMipLevels( ImageViewId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the array layers count of an image.
	*\param[in] image
	*	The image.
	*\return
	*	The image array layers count.
	*/
	CRG_API uint32_t getArrayLayers( ImageId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the array layers count of an image view.
	*\param[in] image
	*	The image view.
	*\return
	*	The layer count of the view subresource range.
	*/
	CRG_API uint32_t getArrayLayers( ImageViewId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the aspects of an image view.
	*\param[in] image
	*	The image view.
	*\return
	*	The aspect mask of the view subresource range.
	*/
	CRG_API ImageAspectFlags getAspectFlags( ImageViewId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the subresource range of an image view.
	*\param[in] image
	*	The image view.
	*\return
	*	The view subresource range.
	*/
	CRG_API ImageSubresourceRange const & getSubresourceRange( ImageViewId const & image )noexcept;
	/**
	*\brief
	*	Retrieves the range of a buffer view.
	*\param[in] buffer
	*	The buffer view.
	*\return
	*	The view range.
	*/
	CRG_API BufferSubresourceRange const & getSubresourceRange( BufferViewId const & buffer )noexcept;
	/**
	*\brief
	*	Computes the pages of a multi-page buffer covered by a range.
	*\param[in] bufferId
	*	The buffer.
	*\param[in] range
	*	The range, in bytes, from the start of the first page.
	*\return
	*	The first page index and the pages count.
	*	If the range size is VK_WHOLE_SIZE, the pages count covers all the remaining allocated pages.
	*/
	CRG_API std::pair< uint32_t, uint32_t > getBufferPageRange( BufferId bufferId, BufferSubresourceRange const & range );
	/**
	*\brief
	*	Deduces the memory access flags from an image layout.
	*\param[in] layout
	*	The image layout.
	*\return
	*	The access flags (eNone for layouts without specific access).
	*/
	CRG_API AccessFlags getAccessMask( ImageLayout layout )noexcept;
	/**
	*\brief
	*	Deduces the pipeline stages from an image layout.
	*\param[in] layout
	*	The image layout.
	*\return
	*	The pipeline stage flags (eNone for layouts without specific stage).
	*/
	CRG_API PipelineStageFlags getStageMask( ImageLayout layout )noexcept;
	/**
	*\brief
	*	Builds a pipeline state from pipeline stages.
	*\remarks
	*	The access flags are deduced from the stages.
	*\param[in] flags
	*	The pipeline stages.
	*\return
	*	The pipeline state.
	*/
	CRG_API PipelineState getPipelineState( PipelineStageFlags flags )noexcept;
	/**
	*\brief
	*	Builds a layout state from an image layout.
	*\remarks
	*	The access flags and pipeline stages are deduced from the layout, using getAccessMask and getStageMask.
	*\param[in] layout
	*	The image layout.
	*\return
	*	The layout state.
	*/
	CRG_API LayoutState makeLayoutState( ImageLayout layout )noexcept;
	/**
	*\brief
	*	Deduces the image aspects from a pixel format.
	*\param[in] format
	*	The pixel format.
	*\return
	*	Depth and/or stencil aspects for depth/stencil formats, colour aspect otherwise.
	*/
	CRG_API ImageAspectFlags getAspectMask( PixelFormat format )noexcept;
	/**
	*\brief
	*	Sets the layout state of all the subresources of a range.
	*\param[in,out] ranges
	*	Receives the layout state for each (array layer, mip level) of the range.
	*\param[in] range
	*	The subresource range.
	*\param[in] newLayout
	*	The layout state.
	*\return
	*	\p newLayout.
	*/
	CRG_API LayoutState const & addSubresourceRangeLayout( LayerLayoutStates & ranges
		, ImageSubresourceRange const & range
		, LayoutState const & newLayout );
	/**
	*\brief
	*	Retrieves the layout state of a subresource range.
	*\remarks
	*	If the subresources of the range have different layouts, the one with the lowest ImageLayout value is returned,
	*	with the access flags of all subresources having that layout merged.
	*\param[in] ranges
	*	The layout states, per array layer and mip level.
	*\param[in] range
	*	The subresource range.
	*\return
	*	The layout state, or an undefined layout state if no subresource of the range has a known layout.
	*/
	CRG_API LayoutState getSubresourceRangeLayout( LayerLayoutStates const & ranges
		, ImageSubresourceRange const & range );
	/**
	*\brief
	*	Computes the virtual subresource range of an image view.
	*\remarks
	*	For 3D views covering one mip level or all the image mip levels, the depth slices are considered as array layers:
	*	the base array layer becomes 0 and the layer count becomes the image depth at the base mip level.
	*	Otherwise the range is returned unchanged.
	*\param[in] image
	*	The image.
	*\param[in] viewType
	*	The view type.
	*\param[in] range
	*	The view subresource range.
	*\return
	*	The virtual subresource range.
	*/
	CRG_API ImageSubresourceRange getVirtualRange( ImageId const & image
		, ImageViewType viewType
		, ImageSubresourceRange const & range )noexcept;
	/**
	*\brief
	*	Tells if two image views target the same subresources.
	*\remarks
	*	The views must have the same image, flags and format, overlapping aspects, and identical (virtual) layers and mip levels ranges.
	*\param[in] lhs
	*	The first view.
	*\param[in] rhs
	*	The second view.
	*\return
	*	\p true if the views match.
	*/
	CRG_API bool match( ImageViewId const & lhs, ImageViewId const & rhs )noexcept;
	/**
	*\brief
	*	Tells if two buffer views match.
	*\param[in] lhs
	*	The first view.
	*\param[in] rhs
	*	The second view.
	*\return
	*	\p true if the views ids are equal.
	*/
	CRG_API bool match( BufferViewId const & lhs, BufferViewId const & rhs )noexcept;
	/**
	*\brief
	*	Retrieves the actual image view to use for a pass index.
	*\remarks
	*	If the view has source views, the source view at \p passIndex is returned, otherwise the view itself is returned.
	*\param[in] view
	*	The image view.
	*\param[in] passIndex
	*	The pass index.
	*\return
	*	The resolved view.
	*/
	CRG_API ImageViewId const & resolveView( ImageViewId const & view
		, uint32_t passIndex );
	/**
	*\brief
	*	Retrieves the actual buffer view to use for a pass index.
	*\remarks
	*	If the view has source views, the source view at \p passIndex is returned, otherwise the view itself is returned.
	*\param[in] view
	*	The buffer view.
	*\param[in] passIndex
	*	The pass index.
	*\return
	*	The resolved view.
	*/
	CRG_API BufferViewId const & resolveView( BufferViewId const & view
		, uint32_t passIndex );

	/**
	*\brief
	*	Appends semaphore waits to semaphores and stage masks arrays, as used in VkSubmitInfo.
	*\remarks
	*	Null semaphores, and semaphores already in \p semaphores, are skipped.
	*\param[in] toWait
	*	The semaphore waits.
	*\param[in,out] semaphores
	*	Receives the semaphores.
	*\param[in,out] dstStageMasks
	*	Receives the pipeline stages, one per added semaphore.
	*/
	CRG_API void convert( SemaphoreWaitArray const & toWait
		, std::vector< VkSemaphore > & semaphores
		, std::vector< VkPipelineStageFlags > & dstStageMasks );
	/**
	*\brief
	*	Converts clear values to Vulkan clear values.
	*\param[in] v
	*	The clear values.
	*\return
	*	The Vulkan clear values.
	*/
	CRG_API std::vector< VkClearValue > convert( std::vector< ClearValue > const & v );
	/**
	*\brief
	*	Creates a timestamp query pool.
	*\remarks
	*	Throws a crg::Exception if the creation fails.
	*\param[in] context
	*	The context.
	*\param[in] name
	*	The pool debug name.
	*\param[in] passesCount
	*	The number of queries in the pool.
	*\return
	*	The query pool, VK_NULL_HANDLE if vkCreateQueryPool is not loaded.
	*/
	CRG_API VkQueryPool createQueryPool( GraphContext & context
		, std::string const & name
		, uint32_t passesCount );

	/**
	*\brief
	*	Retrieves the colour value of a clear value.
	*\param[in] v
	*	The clear value.
	*\return
	*	The colour value, or a zero colour value if \p v is not a colour value.
	*/
	CRG_API ClearColorValue getClearColorValue( ClearValue const & v );
	/**
	*\brief
	*	Retrieves the depth/stencil value of a clear value.
	*\param[in] v
	*	The clear value.
	*\return
	*	The depth/stencil value, or a zero depth/stencil value if \p v is not a depth/stencil value.
	*/
	CRG_API ClearDepthStencilValue getClearDepthStencilValue( ClearValue const & v );

	/**
	*\brief
	*	Converts a crg::PixelFormat to a Vulkan VkFormat.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkFormat convert( PixelFormat v )noexcept
	{
		return VkFormat( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkFormat to a crg::PixelFormat.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr PixelFormat convert( VkFormat v )noexcept
	{
		return PixelFormat( v );
	}

	/**
	*\brief
	*	Tells if a pixel format has a depth component.
	*\param[in] fmt
	*	The pixel format.
	*\return
	*	\p true for depth and depth/stencil formats.
	*/
	constexpr bool isDepthFormat( PixelFormat fmt )noexcept
	{
		return fmt == PixelFormat::eD16_UNORM
			|| fmt == PixelFormat::eX8_D24_UNORM
			|| fmt == PixelFormat::eD32_SFLOAT
			|| fmt == PixelFormat::eD16_UNORM_S8_UINT
			|| fmt == PixelFormat::eD24_UNORM_S8_UINT
			|| fmt == PixelFormat::eD32_SFLOAT_S8_UINT;
	}

	/**
	*\brief
	*	Tells if a pixel format has a stencil component.
	*\param[in] fmt
	*	The pixel format.
	*\return
	*	\p true for stencil and depth/stencil formats.
	*/
	constexpr bool isStencilFormat( PixelFormat fmt )noexcept
	{
		return fmt == PixelFormat::eS8_UINT
			|| fmt == PixelFormat::eD16_UNORM_S8_UINT
			|| fmt == PixelFormat::eD24_UNORM_S8_UINT
			|| fmt == PixelFormat::eD32_SFLOAT_S8_UINT;
	}

	/**
	*\brief
	*	Tells if a pixel format is a colour format.
	*\param[in] fmt
	*	The pixel format.
	*\return
	*	\p true if the format has neither depth nor stencil component (including eUNDEFINED).
	*/
	constexpr bool isColourFormat( PixelFormat fmt )noexcept
	{
		return !isDepthFormat( fmt ) && !isStencilFormat( fmt );
	}

	/**
	*\brief
	*	Tells if a pixel format has both depth and stencil components.
	*\param[in] fmt
	*	The pixel format.
	*\return
	*	\p true for depth/stencil formats.
	*/
	constexpr bool isDepthStencilFormat( PixelFormat fmt )noexcept
	{
		return isDepthFormat( fmt ) && isStencilFormat( fmt );
	}

	/**
	*\brief
	*	Tells if a pixel format has a depth or a stencil component.
	*\param[in] fmt
	*	The pixel format.
	*\return
	*	\p true for depth, stencil and depth/stencil formats.
	*/
	constexpr bool isDepthOrStencilFormat( PixelFormat fmt )noexcept
	{
		return isDepthFormat( fmt ) || isStencilFormat( fmt );
	}

	/**
	*\brief
	*	Converts a crg::ImageType to a Vulkan VkImageType.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkImageType convert( ImageType v )noexcept
	{
		return VkImageType( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkImageType to a crg::ImageType.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr ImageType convert( VkImageType  v )noexcept
	{
		return ImageType( v );
	}

	/**
	*\brief
	*	Converts a crg::SampleCount to a Vulkan VkSampleCountFlagBits.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkSampleCountFlagBits convert( SampleCount v )noexcept
	{
		return VkSampleCountFlagBits( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkSampleCountFlagBits to a crg::SampleCount.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr SampleCount convert( VkSampleCountFlagBits v )noexcept
	{
		return SampleCount( v );
	}

	/**
	*\brief
	*	Converts a crg::ImageTiling to a Vulkan VkImageTiling.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkImageTiling convert( ImageTiling v )noexcept
	{
		return VkImageTiling( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkImageTiling to a crg::ImageTiling.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr ImageTiling convert( VkImageTiling v )noexcept
	{
		return ImageTiling( v );
	}

	/**
	*\brief
	*	Converts a crg::ImageViewType to a Vulkan VkImageViewType.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkImageViewType convert( ImageViewType v )noexcept
	{
		return VkImageViewType( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkImageViewType to a crg::ImageViewType.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr ImageViewType convert( VkImageViewType  v )noexcept
	{
		return ImageViewType( v );
	}

	/**
	*\brief
	*	Converts a crg::ImageLayout to a Vulkan VkImageLayout.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkImageLayout convert( ImageLayout v )noexcept
	{
		return VkImageLayout( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkImageLayout to a crg::ImageLayout.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr ImageLayout convert( VkImageLayout  v )noexcept
	{
		return ImageLayout( v );
	}

	/**
	*\brief
	*	Converts a crg::FilterMode to a Vulkan VkFilter.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkFilter convert( FilterMode v )noexcept
	{
		return VkFilter( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkFilter to a crg::FilterMode.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr FilterMode convert( VkFilter  v )noexcept
	{
		return FilterMode( v );
	}

	/**
	*\brief
	*	Converts a crg::MipmapMode to a Vulkan VkSamplerMipmapMode.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkSamplerMipmapMode convert( MipmapMode v )noexcept
	{
		return VkSamplerMipmapMode( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkSamplerMipmapMode to a crg::MipmapMode.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr MipmapMode convert( VkSamplerMipmapMode v )noexcept
	{
		return MipmapMode( v );
	}

	/**
	*\brief
	*	Converts a crg::WrapMode to a Vulkan VkSamplerAddressMode.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkSamplerAddressMode convert( WrapMode v )noexcept
	{
		return VkSamplerAddressMode( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkSamplerAddressMode to a crg::WrapMode.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr WrapMode convert( VkSamplerAddressMode v )noexcept
	{
		return WrapMode( v );
	}

	/**
	*\brief
	*	Converts a crg::AttachmentLoadOp to a Vulkan VkAttachmentLoadOp.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkAttachmentLoadOp convert( AttachmentLoadOp v )noexcept
	{
		return VkAttachmentLoadOp( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkAttachmentLoadOp to a crg::AttachmentLoadOp.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr AttachmentLoadOp convert( VkAttachmentLoadOp v )noexcept
	{
		return AttachmentLoadOp( v );
	}

	/**
	*\brief
	*	Converts a crg::BlendFactor to a Vulkan VkBlendFactor.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkBlendFactor convert( BlendFactor v )noexcept
	{
		return VkBlendFactor( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkBlendFactor to a crg::BlendFactor.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr BlendFactor convert( VkBlendFactor v )noexcept
	{
		return BlendFactor( v );
	}

	/**
	*\brief
	*	Converts a crg::BlendOp to a Vulkan VkBlendOp.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkBlendOp convert( BlendOp v )noexcept
	{
		return VkBlendOp( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkBlendOp to a crg::BlendOp.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr BlendOp convert( VkBlendOp v )noexcept
	{
		return BlendOp( v );
	}

	/**
	*\brief
	*	Converts a crg::AttachmentStoreOp to a Vulkan VkAttachmentStoreOp.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkAttachmentStoreOp convert( AttachmentStoreOp v )noexcept
	{
		return VkAttachmentStoreOp( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkAttachmentStoreOp to a crg::AttachmentStoreOp.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr AttachmentStoreOp convert( VkAttachmentStoreOp v )noexcept
	{
		return AttachmentStoreOp( v );
	}

	/**
	*\brief
	*	Converts a crg::BufferCreateFlags to a Vulkan VkBufferCreateFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkBufferCreateFlags getBufferCreateFlags( BufferCreateFlags v )noexcept
	{
		return VkBufferCreateFlags( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkBufferCreateFlags to a crg::BufferCreateFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr BufferCreateFlags getBufferCreateFlags( VkBufferCreateFlags v )noexcept
	{
		return BufferCreateFlags( v );
	}

	/**
	*\brief
	*	Converts a crg::BufferUsageFlags to a Vulkan VkBufferUsageFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkBufferUsageFlags getBufferUsageFlags( BufferUsageFlags v )noexcept
	{
		return VkBufferUsageFlags( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkBufferUsageFlags to a crg::BufferUsageFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr BufferUsageFlags getBufferUsageFlags( VkBufferUsageFlags v )noexcept
	{
		return BufferUsageFlags( v );
	}

	/**
	*\brief
	*	Converts a crg::MemoryPropertyFlags to a Vulkan VkMemoryPropertyFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkMemoryPropertyFlags getMemoryPropertyFlags( MemoryPropertyFlags v )noexcept
	{
		return VkMemoryPropertyFlags( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkMemoryPropertyFlags to a crg::MemoryPropertyFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr MemoryPropertyFlags getMemoryPropertyFlags( VkMemoryPropertyFlags v )noexcept
	{
		return MemoryPropertyFlags( v );
	}

	/**
	*\brief
	*	Converts a crg::ImageCreateFlags to a Vulkan VkImageCreateFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkImageCreateFlags getImageCreateFlags( ImageCreateFlags v )noexcept
	{
		return VkImageCreateFlags( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkImageCreateFlags to a crg::ImageCreateFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr ImageCreateFlags getImageCreateFlags( VkImageCreateFlags v )noexcept
	{
		return ImageCreateFlags( v );
	}

	/**
	*\brief
	*	Converts a crg::ImageUsageFlags to a Vulkan VkImageUsageFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkImageUsageFlags getImageUsageFlags( ImageUsageFlags v )noexcept
	{
		return VkImageUsageFlags( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkImageUsageFlags to a crg::ImageUsageFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr ImageUsageFlags getImageUsageFlags( VkImageUsageFlags v )noexcept
	{
		return ImageUsageFlags( v );
	}

	/**
	*\brief
	*	Converts a crg::ImageViewCreateFlags to a Vulkan VkImageViewCreateFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkImageViewCreateFlags getImageViewCreateFlags( ImageViewCreateFlags v )noexcept
	{
		return VkImageViewCreateFlags( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkImageViewCreateFlags to a crg::ImageViewCreateFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr ImageViewCreateFlags getImageViewCreateFlags( VkImageViewCreateFlags v )noexcept
	{
		return ImageViewCreateFlags( v );
	}

	/**
	*\brief
	*	Converts a crg::ImageAspectFlags to a Vulkan VkImageAspectFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkImageAspectFlags getImageAspectFlags( ImageAspectFlags v )noexcept
	{
		return VkImageAspectFlags( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkImageAspectFlags to a crg::ImageAspectFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr ImageAspectFlags getImageAspectFlags( VkImageAspectFlags v )noexcept
	{
		return ImageAspectFlags( v );
	}

	/**
	*\brief
	*	Converts a crg::PipelineStageFlags to a Vulkan VkPipelineStageFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkPipelineStageFlags getPipelineStageFlags( PipelineStageFlags v )noexcept
	{
		return VkPipelineStageFlags( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkPipelineStageFlags to a crg::PipelineStageFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr PipelineStageFlags getPipelineStageFlags( VkPipelineStageFlags v )noexcept
	{
		return PipelineStageFlags( v );
	}

	/**
	*\brief
	*	Converts a crg::AccessFlags to a Vulkan VkAccessFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkAccessFlags getAccessFlags( AccessFlags v )noexcept
	{
		return VkAccessFlags( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkAccessFlags to a crg::AccessFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr AccessFlags getAccessFlags( VkAccessFlags v )noexcept
	{
		return AccessFlags( v );
	}

	/**
	*\brief
	*	Converts a crg::ColorComponentFlags to a Vulkan VkColorComponentFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkColorComponentFlags getColorComponentFlags( ColorComponentFlags v )noexcept
	{
		return VkColorComponentFlags( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkColorComponentFlags to a crg::ColorComponentFlags.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr ColorComponentFlags getColorComponentFlags( VkColorComponentFlags v )noexcept
	{
		return ColorComponentFlags( v );
	}

	/**
	*\brief
	*	Converts a crg::Extent2D to a Vulkan VkExtent2D.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkExtent2D convert( Extent2D const & v )noexcept
	{
		return std::bit_cast< VkExtent2D >( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkExtent2D to a crg::Extent2D.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr Extent2D convert( VkExtent2D const & v )noexcept
	{
		return std::bit_cast< Extent2D >( v );
	}

	/**
	*\brief
	*	Converts a crg::Offset2D to a Vulkan VkOffset2D.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkOffset2D convert( Offset2D const & v )noexcept
	{
		return std::bit_cast< VkOffset2D >( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkOffset2D to a crg::Offset2D.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr Offset2D convert( VkOffset2D const & v )noexcept
	{
		return std::bit_cast< Offset2D >( v );
	}

	/**
	*\brief
	*	Converts a crg::Rect2D to a Vulkan VkRect2D.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkRect2D convert( Rect2D const & v )noexcept
	{
		return std::bit_cast< VkRect2D >( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkRect2D to a crg::Rect2D.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr Rect2D convert( VkRect2D const & v )noexcept
	{
		return std::bit_cast< Rect2D >( v );
	}

	/**
	*\brief
	*	Converts a crg::Extent3D to a Vulkan VkExtent3D.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkExtent3D convert( Extent3D const & v )noexcept
	{
		return std::bit_cast< VkExtent3D >( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkExtent3D to a crg::Extent3D.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr Extent3D convert( VkExtent3D const & v )noexcept
	{
		return std::bit_cast< Extent3D >( v );
	}

	/**
	*\brief
	*	Converts a crg::Offset3D to a Vulkan VkOffset3D.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkOffset3D convert( Offset3D const & v )noexcept
	{
		return std::bit_cast< VkOffset3D >( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkOffset3D to a crg::Offset3D.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr Offset3D convert( VkOffset3D const & v )noexcept
	{
		return std::bit_cast< Offset3D >( v );
	}

	/**
	*\brief
	*	Converts a crg::ImageSubresourceRange to a Vulkan VkImageSubresourceRange.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkImageSubresourceRange convert( ImageSubresourceRange const & v )noexcept
	{
		return std::bit_cast< VkImageSubresourceRange >( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkImageSubresourceRange to a crg::ImageSubresourceRange.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr ImageSubresourceRange convert( VkImageSubresourceRange const & v )noexcept
	{
		return std::bit_cast< ImageSubresourceRange >( v );
	}

	/**
	*\brief
	*	Converts a crg::PipelineColorBlendAttachmentState to a Vulkan VkPipelineColorBlendAttachmentState.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkPipelineColorBlendAttachmentState convert( PipelineColorBlendAttachmentState const & v )noexcept
	{
		return std::bit_cast< VkPipelineColorBlendAttachmentState >( v );
	}

	/**
	*\brief
	*	Converts a Vulkan VkPipelineColorBlendAttachmentState to a crg::PipelineColorBlendAttachmentState.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr PipelineColorBlendAttachmentState convert( VkPipelineColorBlendAttachmentState const & v )noexcept
	{
		return std::bit_cast< PipelineColorBlendAttachmentState >( v );
	}

	/**
	*\brief
	*	Converts a crg::ClearDepthStencilValue to a Vulkan VkClearDepthStencilValue.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkClearDepthStencilValue convert( ClearDepthStencilValue const & v )noexcept
	{
		return std::bit_cast< VkClearDepthStencilValue >( v );
	}

	/**
	*\brief
	*	Converts a crg::ClearColorValue to a Vulkan VkClearColorValue.
	*\remarks
	*	The active members are chosen from the held components type.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkClearColorValue convert( ClearColorValue const & v )noexcept
	{
		if ( v.isFloat32() )
		{
			VkClearColorValue result;
			result.float32[0] = v.float32()[0];
			result.float32[1] = v.float32()[1];
			result.float32[2] = v.float32()[2];
			result.float32[3] = v.float32()[3];
			return result;
		}

		if ( v.isInt32() )
		{
			VkClearColorValue result;
			result.int32[0] = v.int32()[0];
			result.int32[1] = v.int32()[1];
			result.int32[2] = v.int32()[2];
			result.int32[3] = v.int32()[3];
			return result;
		}


		VkClearColorValue result;
		result.uint32[0] = v.uint32()[0];
		result.uint32[1] = v.uint32()[1];
		result.uint32[2] = v.uint32()[2];
		result.uint32[3] = v.uint32()[3];
		return result;
	}

	/**
	*\brief
	*	Converts a crg::ClearValue to a Vulkan VkClearValue.
	*\remarks
	*	The colour or depthStencil member is filled, depending on the held value.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkClearValue convert( ClearValue const & v )noexcept
	{
		if ( v.isColor() )
		{
			VkClearValue result;
			result.color = convert( v.color() );
			return result;
		}

		VkClearValue result;
		result.depthStencil = convert( v.depthStencil() );
		return result;
	}

	/**
	*\brief
	*	Converts a crg::BufferViewCreateInfo to a Vulkan VkBufferViewCreateInfo.
	*\remarks
	*	The buffer handle is left null and the flags are 0.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkBufferViewCreateInfo convert( BufferViewCreateInfo const & v )noexcept
	{
		return VkBufferViewCreateInfo{ VK_STRUCTURE_TYPE_BUFFER_VIEW_CREATE_INFO, nullptr
			, 0, VkBuffer{}, convert( v.format )
			, v.subresourceRange.offset, v.subresourceRange.size };
	}

	/**
	*\brief
	*	Converts a Vulkan VkBufferViewCreateInfo to a crg::BufferViewCreateInfo.
	*\remarks
	*	The buffer handle and the flags are ignored.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr BufferViewCreateInfo convert( VkBufferViewCreateInfo const & v )noexcept
	{
		return BufferViewCreateInfo{ convert( v.format )
			, { v.offset, v.range } };
	}

	/**
	*\brief
	*	Converts a crg::BufferCreateInfo to a Vulkan VkBufferCreateInfo.
	*\remarks
	*	The sharing mode is exclusive. The memory properties are not part of the result.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkBufferCreateInfo convert( BufferCreateInfo const & v )noexcept
	{
		return VkBufferCreateInfo{ VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, nullptr
			, getBufferCreateFlags( v.flags ), v.size
			, getBufferUsageFlags( v.usage )
			, VK_SHARING_MODE_EXCLUSIVE, 0u, nullptr };
	}

	/**
	*\brief
	*	Converts a Vulkan VkBufferCreateInfo to a crg::BufferCreateInfo.
	*\remarks
	*	The sharing mode and queue families are ignored, the memory properties are left empty.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr BufferCreateInfo convert( VkBufferCreateInfo const & v )noexcept
	{
		return BufferCreateInfo{ getBufferCreateFlags( v.flags )
			, v.size
			, getBufferUsageFlags( v.usage ) };
	}

	/**
	*\brief
	*	Converts a crg::ImageViewCreateInfo to a Vulkan VkImageViewCreateInfo.
	*\remarks
	*	The image handle is left null and the components swizzle is identity.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkImageViewCreateInfo convert( ImageViewCreateInfo const & v )noexcept
	{
		return VkImageViewCreateInfo{ VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO, nullptr
			, getImageViewCreateFlags( v.flags ), VkImage{}, convert( v.viewType ), convert( v.format )
			, { VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY }
		, convert( v.subresourceRange ) };
	}

	/**
	*\brief
	*	Converts a Vulkan VkImageViewCreateInfo to a crg::ImageViewCreateInfo.
	*\remarks
	*	The image handle and the components swizzle are ignored.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr ImageViewCreateInfo convert( VkImageViewCreateInfo const & v )noexcept
	{
		return ImageViewCreateInfo{ getImageViewCreateFlags( v.flags ), convert( v.viewType ), convert( v.format )
			, convert( v.subresourceRange ) };
	}

	/**
	*\brief
	*	Converts a crg::ImageCreateInfo to a Vulkan VkImageCreateInfo.
	*\remarks
	*	The sharing mode is exclusive and the initial layout is undefined. The memory properties are not part of the result.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr VkImageCreateInfo convert( ImageCreateInfo const & v )noexcept
	{
		return VkImageCreateInfo{ VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, nullptr
			, getImageCreateFlags( v.flags ), convert( v.imageType ), convert( v.format )
			, convert( v.extent ), v.mipLevels, v.arrayLayers, convert( v.samples )
			, convert( v.tiling ), getImageUsageFlags( v.usage )
			, VK_SHARING_MODE_EXCLUSIVE, 0u, nullptr
			, VK_IMAGE_LAYOUT_UNDEFINED };
	}

	/**
	*\brief
	*	Converts a Vulkan VkImageCreateInfo to a crg::ImageCreateInfo.
	*\remarks
	*	The sharing mode, queue families and initial layout are ignored, the memory properties are left empty.
	*\param[in] v
	*	The value to convert.
	*\return
	*	The converted value.
	*/
	constexpr ImageCreateInfo convert( VkImageCreateInfo const & v )noexcept
	{
		return ImageCreateInfo{ getImageCreateFlags( v.flags ), convert( v.imageType ), convert( v.format )
			, convert( v.extent ), v.mipLevels, v.arrayLayers, convert( v.samples )
			, convert( v.tiling ), getImageUsageFlags( v.usage ) };
	}

	/**
	*\brief
	*	Builds subresource layers from a subresource range.
	*\remarks
	*	Uses the aspect mask, base mip level and base array layer of the range.
	*\param[in] range
	*	The subresource range.
	*\param[in] layerCount
	*	The layer count.
	*\return
	*	The subresource layers.
	*/
	inline VkImageSubresourceLayers getSubresourceLayers( ImageSubresourceRange const & range
		, uint32_t layerCount )
	{
		return VkImageSubresourceLayers{ getImageAspectFlags( range.aspectMask )
			, range.baseMipLevel
			, range.baseArrayLayer
			, layerCount };
	}

	/**
	*\brief
	*	Builds subresource layers from a subresource range.
	*\remarks
	*	Uses the aspect mask, base mip level, base array layer and layer count of the range.
	*\param[in] range
	*	The subresource range.
	*\return
	*	The subresource layers.
	*/
	inline VkImageSubresourceLayers getSubresourceLayers( ImageSubresourceRange const & range )
	{
		return getSubresourceLayers( range, range.layerCount );
	}

	/**
	*\brief
	*	Builds single layer subresource layers from a subresource range.
	*\remarks
	*	Uses the aspect mask, base mip level and base array layer of the range, with a layer count of 1.
	*\param[in] range
	*	The subresource range.
	*\return
	*	The subresource layers.
	*/
	inline VkImageSubresourceLayers getSubresourceLayer( ImageSubresourceRange const & range )
	{
		return getSubresourceLayers( range, 1u );
	}
}
