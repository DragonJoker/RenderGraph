/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "FrameGraphEnums.hpp"

#include <array>
#include <variant>

namespace crg
{
	/**
	*\brief
	*	A 2D offset.
	*\remarks
	*	Mirrors VkOffset2D (same layout).
	*/
	struct Offset2D
	{
		/**
		*\brief
		*	The X offset.
		*/
		int32_t x{};
		/**
		*\brief
		*	The Y offset.
		*/
		int32_t y{};

	private:
		friend bool operator==( Offset2D const & lhs, Offset2D const & rhs )noexcept = default;
	};

	/**
	*\brief
	*	A 2D extent.
	*\remarks
	*	Mirrors VkExtent2D (same layout).
	*/
	struct Extent2D
	{
		/**
		*\brief
		*	The width.
		*/
		uint32_t width{};
		/**
		*\brief
		*	The height.
		*/
		uint32_t height{};

	private:
		friend bool operator==( Extent2D const & lhs, Extent2D const & rhs )noexcept = default;
	};

	/**
	*\brief
	*	A 2D rectangle.
	*\remarks
	*	Mirrors VkRect2D (same layout).
	*/
	struct Rect2D
	{
		/**
		*\brief
		*	The rectangle offset.
		*/
		Offset2D offset{};
		/**
		*\brief
		*	The rectangle extent.
		*/
		Extent2D extent{};

	private:
		friend bool operator==( Rect2D const & lhs, Rect2D const & rhs )noexcept = default;
	};

	/**
	*\brief
	*	A 3D offset.
	*\remarks
	*	Mirrors VkOffset3D (same layout).
	*/
	struct Offset3D
	{
		/**
		*\brief
		*	The X offset.
		*/
		int32_t x{};
		/**
		*\brief
		*	The Y offset.
		*/
		int32_t y{};
		/**
		*\brief
		*	The Z offset.
		*/
		int32_t z{};

	private:
		friend bool operator==( Offset3D const & lhs, Offset3D const & rhs )noexcept = default;
	};

	/**
	*\brief
	*	A 3D extent.
	*\remarks
	*	Mirrors VkExtent3D (same layout).
	*/
	struct Extent3D
	{
		/**
		*\brief
		*	The width.
		*/
		uint32_t width{};
		/**
		*\brief
		*	The height.
		*/
		uint32_t height{};
		/**
		*\brief
		*	The depth.
		*/
		uint32_t depth{};

	private:
		friend bool operator==( Extent3D const & lhs, Extent3D const & rhs )noexcept = default;
	};

	/**
	*\brief
	*	A 3D box.
	*/
	struct Rect3D
	{
		/**
		*\brief
		*	The box offset.
		*/
		Offset3D offset{};
		/**
		*\brief
		*	The box extent.
		*/
		Extent3D extent{};

	private:
		friend bool operator==( Rect3D const & lhs, Rect3D const & rhs )noexcept = default;
	};

	/**
	*\brief
	*	A range of bytes in a buffer.
	*\remarks
	*	Ranges are ordered by offset, then by size.
	*/
	struct BufferSubresourceRange
	{
		/**
		*\brief
		*	The range offset, in bytes.
		*/
		DeviceSize offset{};
		/**
		*\brief
		*	The range size, in bytes (VK_WHOLE_SIZE for the remaining of the buffer).
		*/
		DeviceSize size{};

	private:
		friend bool operator==( BufferSubresourceRange const & lhs, BufferSubresourceRange const & rhs )noexcept = default;

		friend std::strong_ordering operator<=>( BufferSubresourceRange const & lhs, BufferSubresourceRange const & rhs )noexcept
		{
			if ( auto c = lhs.offset <=> rhs.offset; c != std::strong_ordering::equal )
				return c;
			return lhs.size <=> rhs.size;
		}
	};

	/**
	*\brief
	*	A range of image subresources.
	*\remarks
	*	Mirrors VkImageSubresourceRange (same layout).
	*	Ranges are ordered by aspect mask, base array layer, layer count, base mip level, then level count.
	*/
	struct ImageSubresourceRange
	{
		/**
		*\brief
		*	The aspects included in the range.
		*/
		ImageAspectFlags aspectMask{};
		/**
		*\brief
		*	The first mip level of the range.
		*/
		uint32_t baseMipLevel{};
		/**
		*\brief
		*	The number of mip levels in the range.
		*/
		uint32_t levelCount{};
		/**
		*\brief
		*	The first array layer of the range.
		*/
		uint32_t baseArrayLayer{};
		/**
		*\brief
		*	The number of array layers in the range.
		*/
		uint32_t layerCount{};

	private:
		friend bool operator==( ImageSubresourceRange const & lhs, ImageSubresourceRange const & rhs )noexcept = default;

		friend std::strong_ordering operator<=>( ImageSubresourceRange const & lhs, ImageSubresourceRange const & rhs )noexcept
		{
			if ( auto c = lhs.aspectMask <=> rhs.aspectMask; c != std::strong_ordering::equal )
				return c;
			if ( auto c = lhs.baseArrayLayer <=> rhs.baseArrayLayer; c != std::strong_ordering::equal )
				return c;
			if ( auto c = lhs.layerCount <=> rhs.layerCount; c != std::strong_ordering::equal )
				return c;
			if ( auto c = lhs.baseMipLevel <=> rhs.baseMipLevel; c != std::strong_ordering::equal )
				return c;
			return lhs.levelCount <=> rhs.levelCount;
		}
	};

	/**
	*\brief
	*	Buffer creation parameters.
	*/
	struct BufferCreateInfo
	{
		/**
		*\brief
		*	The buffer creation flags.
		*/
		BufferCreateFlags flags{};
		/**
		*\brief
		*	The buffer size, in bytes (the size of one page, for multi-page buffers).
		*/
		DeviceSize size{};
		/**
		*\brief
		*	The buffer usage flags.
		*/
		BufferUsageFlags usage{};
		/**
		*\brief
		*	The required properties of the buffer memory.
		*/
		MemoryPropertyFlags memory{};

	private:
		friend bool operator==( BufferCreateInfo const & lhs, BufferCreateInfo const & rhs )noexcept = default;
	};

	/**
	*\brief
	*	Buffer view creation parameters.
	*/
	struct BufferViewCreateInfo
	{
		/**
		*\brief
		*	The texel format of the view.
		*/
		PixelFormat format{};
		/**
		*\brief
		*	The buffer range viewed.
		*/
		BufferSubresourceRange subresourceRange{};

	private:
		friend bool operator==( BufferViewCreateInfo const & lhs, BufferViewCreateInfo const & rhs )noexcept = default;
	};

	/**
	*\brief
	*	Image creation parameters.
	*/
	struct ImageCreateInfo
	{
		/**
		*\brief
		*	The image creation flags.
		*/
		ImageCreateFlags flags{};
		/**
		*\brief
		*	The image dimensions.
		*/
		ImageType imageType{};
		/**
		*\brief
		*	The image format.
		*/
		PixelFormat format{};
		/**
		*\brief
		*	The image extent.
		*/
		Extent3D extent{};
		/**
		*\brief
		*	The number of mip levels.
		*/
		uint32_t mipLevels{};
		/**
		*\brief
		*	The number of array layers.
		*/
		uint32_t arrayLayers{};
		/**
		*\brief
		*	The number of samples per pixel.
		*/
		SampleCount samples{};
		/**
		*\brief
		*	The image tiling.
		*/
		ImageTiling tiling{};
		/**
		*\brief
		*	The image usage flags.
		*/
		ImageUsageFlags usage{};
		/**
		*\brief
		*	The required properties of the image memory.
		*/
		MemoryPropertyFlags memory{};

	private:
		friend bool operator==( ImageCreateInfo const & lhs, ImageCreateInfo const & rhs )noexcept = default;
	};

	/**
	*\brief
	*	Image view creation parameters.
	*/
	struct ImageViewCreateInfo
	{
		/**
		*\brief
		*	The image view creation flags.
		*/
		ImageViewCreateFlags flags{};
		/**
		*\brief
		*	The view type.
		*/
		ImageViewType viewType{};
		/**
		*\brief
		*	The view format.
		*/
		PixelFormat format{};
		/**
		*\brief
		*	The image subresources viewed.
		*/
		ImageSubresourceRange subresourceRange{};

	private:
		friend bool operator==( ImageViewCreateInfo const & lhs, ImageViewCreateInfo const & rhs )noexcept = default;
	};

	/**
	*\brief
	*	A colour clear value.
	*\remarks
	*	Holds either float, signed integer or unsigned integer components.
	*/
	struct ClearColorValue
	{
		/**
		*\brief
		*	The index of each components type in the held value.
		*/
		enum class ValueIndex
		{
			/**
			*\brief
			*	Float components.
			*/
			eFloat32,
			/**
			*\brief
			*	Signed integer components.
			*/
			eInt32,
			/**
			*\brief
			*	Unsigned integer components.
			*/
			eUInt32,
		};

		/**
		*\brief
		*	Constructor from individual components.
		*\tparam ValueT
		*	The components type: float, int32_t or uint32_t.
		*\param[in] r
		*	The red component.
		*\param[in] g
		*	The green component.
		*\param[in] b
		*	The blue component.
		*\param[in] a
		*	The alpha component.
		*/
		template< typename ValueT >
		constexpr ClearColorValue( ValueT r, ValueT g, ValueT b, ValueT a )noexcept
			: m_value{ std::array< ValueT, 4u >{ r, g, b, a } }
		{
		}

		/**
		*\brief
		*	Constructor from float components.
		*\param[in] v
		*	The RGBA components.
		*/
		constexpr explicit ClearColorValue( std::array< float, 4u > v = { 0.0f, 0.0f, 0.0f, 0.0f } )noexcept
			: m_value{ std::move( v ) }
		{
		}

		/**
		*\brief
		*	Constructor from signed integer components.
		*\param[in] v
		*	The RGBA components.
		*/
		constexpr explicit ClearColorValue( std::array< int32_t, 4u > v )noexcept
			: m_value{ std::move( v ) }
		{
		}

		/**
		*\brief
		*	Constructor from unsigned integer components.
		*\param[in] v
		*	The RGBA components.
		*/
		constexpr explicit ClearColorValue( std::array< uint32_t, 4u > v )noexcept
			: m_value{ std::move( v ) }
		{
		}

		/**
		*\brief
		*	Tells if the value holds float components.
		*\return
		*	\p true if the components are floats.
		*/
		constexpr bool isFloat32()const noexcept
		{
			return m_value.index() == uint32_t( ValueIndex::eFloat32 );
		}

		/**
		*\brief
		*	Tells if the value holds signed integer components.
		*\return
		*	\p true if the components are signed integers.
		*/
		constexpr bool isInt32()const noexcept
		{
			return m_value.index() == uint32_t( ValueIndex::eInt32 );
		}

		/**
		*\brief
		*	Tells if the value holds unsigned integer components.
		*\return
		*	\p true if the components are unsigned integers.
		*/
		constexpr bool isUInt32()const noexcept
		{
			return m_value.index() == uint32_t( ValueIndex::eUInt32 );
		}

		/**
		*\brief
		*	Retrieves the float components.
		*\remarks
		*	Must only be called if isFloat32() is \p true.
		*\return
		*	The RGBA components.
		*/
		constexpr std::array< float, 4u > const & float32()const noexcept
		{
			return std::get< uint32_t( ValueIndex::eFloat32 ) >( m_value );
		}

		/**
		*\brief
		*	Retrieves the signed integer components.
		*\remarks
		*	Must only be called if isInt32() is \p true.
		*\return
		*	The RGBA components.
		*/
		constexpr std::array< int32_t, 4u > const & int32()const noexcept
		{
			return std::get< uint32_t( ValueIndex::eInt32 ) >( m_value );
		}

		/**
		*\brief
		*	Retrieves the unsigned integer components.
		*\remarks
		*	Must only be called if isUInt32() is \p true.
		*\return
		*	The RGBA components.
		*/
		constexpr std::array< uint32_t, 4u > const & uint32()const noexcept
		{
			return std::get< uint32_t( ValueIndex::eUInt32 ) >( m_value );
		}

	private:
		std::variant< std::array< float, 4u >
			, std::array< int32_t, 4u >
			, std::array< uint32_t, 4u > > m_value;

		friend bool operator==( ClearColorValue const & lhs, ClearColorValue const & rhs )noexcept = default;
	};

	/**
	*\brief
	*	A depth/stencil clear value.
	*\remarks
	*	Mirrors VkClearDepthStencilValue (same layout).
	*/
	struct ClearDepthStencilValue
	{
		/**
		*\brief
		*	The depth clear value.
		*/
		float depth{};
		/**
		*\brief
		*	The stencil clear value.
		*/
		uint32_t stencil{};

	private:
		friend bool operator==( ClearDepthStencilValue const & lhs, ClearDepthStencilValue const & rhs )noexcept = default;
	};

	/**
	*\brief
	*	A clear value, holding either a colour or a depth/stencil value.
	*/
	struct ClearValue
	{
		/**
		*\brief
		*	The index of each value type in the held value.
		*/
		enum class ValueIndex
		{
			/**
			*\brief
			*	Colour value.
			*/
			eColor,
			/**
			*\brief
			*	Depth/stencil value.
			*/
			eDepthStencil,
		};

		/**
		*\brief
		*	Constructor from a colour value.
		*\param[in] v
		*	The colour value.
		*/
		constexpr explicit ClearValue( ClearColorValue v = ClearColorValue{} )noexcept
			: m_value{ std::move( v ) }
		{
		}

		/**
		*\brief
		*	Constructor from a depth/stencil value.
		*\param[in] v
		*	The depth/stencil value.
		*/
		constexpr explicit ClearValue( ClearDepthStencilValue v )noexcept
			: m_value{ std::move( v ) }
		{
		}

		/**
		*\brief
		*	Tells if the value holds a colour value.
		*\return
		*	\p true if it is a colour value.
		*/
		constexpr bool isColor()const noexcept
		{
			return m_value.index() == uint32_t( ValueIndex::eColor );
		}

		/**
		*\brief
		*	Tells if the value holds a depth/stencil value.
		*\return
		*	\p true if it is a depth/stencil value.
		*/
		constexpr bool isDepthStencil()const noexcept
		{
			return m_value.index() == uint32_t( ValueIndex::eDepthStencil );
		}

		/**
		*\brief
		*	Retrieves the colour value.
		*\remarks
		*	Must only be called if isColor() is \p true.
		*\return
		*	The colour value.
		*/
		constexpr ClearColorValue const & color()const noexcept
		{
			return std::get< uint32_t( ValueIndex::eColor ) >( m_value );
		}

		/**
		*\brief
		*	Retrieves the depth/stencil value.
		*\remarks
		*	Must only be called if isDepthStencil() is \p true.
		*\return
		*	The depth/stencil value.
		*/
		constexpr ClearDepthStencilValue const & depthStencil()const noexcept
		{
			return std::get< uint32_t( ValueIndex::eDepthStencil ) >( m_value );
		}

	private:
		std::variant< ClearColorValue, ClearDepthStencilValue > m_value;

		friend bool operator==( ClearValue const & lhs, ClearValue const & rhs )noexcept = default;
	};

	/**
	*\brief
	*	Colour blend state of an attachment.
	*\remarks
	*	Mirrors VkPipelineColorBlendAttachmentState (same layout).
	*	By default, blending is disabled and all components are written.
	*/
	struct PipelineColorBlendAttachmentState
	{
		/**
		*\brief
		*	Tells if blending is enabled (VK_TRUE or VK_FALSE).
		*/
		uint32_t blendEnable{ VK_FALSE };
		/**
		*\brief
		*	The source colour blend factor.
		*/
		BlendFactor srcColorBlendFactor{ BlendFactor::eOne };
		/**
		*\brief
		*	The destination colour blend factor.
		*/
		BlendFactor dstColorBlendFactor{ BlendFactor::eZero };
		/**
		*\brief
		*	The colour blend operation.
		*/
		BlendOp colorBlendOp{ BlendOp::eAdd };
		/**
		*\brief
		*	The source alpha blend factor.
		*/
		BlendFactor srcAlphaBlendFactor{ BlendFactor::eOne };
		/**
		*\brief
		*	The destination alpha blend factor.
		*/
		BlendFactor dstAlphaBlendFactor{ BlendFactor::eZero };
		/**
		*\brief
		*	The alpha blend operation.
		*/
		BlendOp alphaBlendOp{ BlendOp::eAdd };
		/**
		*\brief
		*	The colour components written.
		*/
		ColorComponentFlags colorWriteMask{ ColorComponentFlags::eR | ColorComponentFlags::eG | ColorComponentFlags::eB | ColorComponentFlags::eA };

	private:
		friend bool operator==( PipelineColorBlendAttachmentState const & lhs, PipelineColorBlendAttachmentState const & rhs )noexcept = default;
	};

	/**
	*\brief
	*	The memory access and pipeline stages of a resource use.
	*/
	struct PipelineState
	{
		/**
		*\brief
		*	The memory access flags.
		*/
		AccessFlags access{};
		/**
		*\brief
		*	The pipeline stages.
		*/
		PipelineStageFlags pipelineStage{};

	private:
		friend bool operator==( PipelineState const & lhs, PipelineState const & rhs )noexcept = default;
	};

	/**
	*\brief
	*	The layout of an image subresource, with its access state.
	*/
	struct LayoutState
	{
		/**
		*\brief
		*	The image layout.
		*/
		ImageLayout layout{};
		/**
		*\brief
		*	The access state.
		*/
		PipelineState state{};
	};

	/**
	*\brief
	*	RAII wrapper of a Vulkan object created from a GraphContext.
	*\remarks
	*	The object is destroyed with the given destruction function when the wrapper is destroyed.
	*	The wrapper is neither copyable nor movable.
	*\tparam VkTypeT
	*	The Vulkan handle type.
	*/
	template< typename VkTypeT >
	struct ContextObjectT
	{
		ContextObjectT( ContextObjectT const & rhs ) = delete;
		ContextObjectT( ContextObjectT && rhs )noexcept = delete;
		ContextObjectT & operator=( ContextObjectT const & rhs ) = delete;
		ContextObjectT & operator=( ContextObjectT && rhs )noexcept = delete;

		/**
		*\brief
		*	Constructor.
		*\param[in] ctx
		*	The context.
		*\param[in] obj
		*	The wrapped object.
		*\param[in] dtor
		*	The function used to destroy the object, may be null.
		*/
		explicit ContextObjectT( GraphContext & ctx
			, VkTypeT obj = {}
			, void( *dtor )( GraphContext &, VkTypeT & )noexcept = nullptr )
			: context{ ctx }
			, object{ obj }
			, destroy{ dtor }
		{
		}

		/**
		*\brief
		*	Destructor.
		*\remarks
		*	Destroys the object, if both the object and the destruction function are not null.
		*/
		~ContextObjectT()noexcept
		{
			if ( destroy && object )
			{
				destroy( context, object );
			}
		}

		/**
		*\brief
		*	The context.
		*/
		GraphContext & context;
		/**
		*\brief
		*	The wrapped object.
		*/
		VkTypeT object;
		/**
		*\brief
		*	The function used to destroy the object, may be null.
		*/
		void ( *destroy )( GraphContext &, VkTypeT & )noexcept;
	};

	/**
	*\brief
	*	A semaphore to wait for, with the pipeline stages at which the wait occurs.
	*/
	struct SemaphoreWait
	{
		/**
		*\brief
		*	The semaphore.
		*/
		VkSemaphore semaphore{};
		/**
		*\brief
		*	The pipeline stages at which the wait occurs.
		*/
		PipelineStageFlags dstStageMask{};
	};

	/**
	*\brief
	*	Gives the raw type of a configuration member type.
	*\remarks
	*	The primary template gives \p TypeT itself.
	*\tparam TypeT
	*	The source type.
	*/
	template< typename TypeT >
	struct RawTyperT
	{
		/**
		*\brief
		*	The raw type.
		*/
		using Type = TypeT;
	};
}
