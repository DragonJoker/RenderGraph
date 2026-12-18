/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "Id.hpp"

namespace crg
{
	/**
	*\brief
	*	Basic image data, from which images will be created.
	*/
	struct ImageData
	{
		/**
		*\brief
		*	The image name.
		*/
		std::string name;
		/**
		*\brief
		*	The image creation informations.
		*/
		ImageCreateInfo info;

		/**
		*\param[in] name
		*	The image name.
		*\param[in] flags
		*	The image creation flags.
		*\param[in] imageType
		*	The image type (1D, 2D or 3D).
		*\param[in] format
		*	The pixel format.
		*\param[in] extent
		*	The image dimensions.
		*\param[in] usage
		*	The image usage flags.
		*\param[in] mipLevels
		*	The number of mip levels.
		*\param[in] arrayLayers
		*	The number of array layers.
		*\param[in] samples
		*	The number of samples per texel.
		*\param[in] tiling
		*	The image tiling.
		*\param[in] memory
		*	The memory properties of the image memory.
		*/
		explicit ImageData( std::string name = {}
			, ImageCreateFlags flags = {}
			, ImageType imageType = {}
			, PixelFormat format = {}
			, Extent3D extent = {}
			, ImageUsageFlags usage = {}
			, uint32_t mipLevels = 1u
			, uint32_t arrayLayers = 1u
			, SampleCount samples = SampleCount::e1
			, ImageTiling tiling = ImageTiling::eOptimal
			, MemoryPropertyFlags memory = MemoryPropertyFlags::eDeviceLocal )
			: name{ std::move( name ) }
			, info{ flags, imageType, format
				, extent, mipLevels, arrayLayers, samples
				, tiling, usage, memory }
		{
		}

	private:
		friend bool operator==( ImageData const & lhs, ImageData const & rhs ) = default;
	};
}
