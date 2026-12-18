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
	*	Basic image view data, from which views will be created.
	*/
	struct ImageViewData
	{
		/**
		*\brief
		*	The view name.
		*/
		std::string name;
		/**
		*\brief
		*	The viewed image.
		*/
		ImageId image;
		/**
		*\brief
		*	The view creation informations.
		*/
		ImageViewCreateInfo info;
		/**
		*\brief
		*	The views this view was merged from (see FrameGraph::mergeViews), empty for a regular view.
		*/
		ImageViewIdArray source{};

		/**
		*\param[in] name
		*	The view name.
		*\param[in] image
		*	The viewed image.
		*\param[in] flags
		*	The view creation flags.
		*\param[in] viewType
		*	The view type.
		*\param[in] format
		*	The view pixel format.
		*\param[in] subresourceRange
		*	The viewed subresource range (aspects, mip levels and array layers).
		*/
		explicit ImageViewData( std::string name = {}
			, ImageId image = ImageId{}
			, ImageViewCreateFlags flags = {}
			, ImageViewType viewType = {}
			, PixelFormat format = {}
			, ImageSubresourceRange subresourceRange = {} )
			: name{ std::move( name ) }
			, image{ std::move( image ) }
			, info{ flags, viewType, format, subresourceRange }
		{
		}

	private:
		friend bool operator==( ImageViewData const & lhs, ImageViewData const & rhs )
		{
			return lhs.image == rhs.image
				&& lhs.info == rhs.info;
		}
	};
}
