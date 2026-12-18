/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "FrameGraphPrerequisites.hpp"

namespace crg
{
	/**
	*\brief
	*	Tracks the layout states of images, per array layer and mip level.
	*\remarks
	*	Merged image views (having source views) are not supported, their sources must be used instead.
	*/
	struct LayerLayoutStatesHandler
	{
		/**
		*\brief
		*	Default constructor.
		*/
		LayerLayoutStatesHandler() = default;
		/**
		*\brief
		*	Constructor from existing layout states.
		*\param[in] rhs
		*	The layout states.
		*/
		CRG_API explicit LayerLayoutStatesHandler( LayerLayoutStatesMap const & rhs );
		/**
		*\brief
		*	Adds the states of another handler.
		*\remarks
		*	The states of images already tracked by this handler are not overwritten.
		*\param[in] data
		*	The other handler.
		*/
		CRG_API void addStates( LayerLayoutStatesHandler const & data );
		/**
		*\brief
		*	Removes all states.
		*/
		CRG_API void clear();
		/**
		*\brief
		*	Sets the layout state of an image subresource range.
		*\param[in] image
		*	The image.
		*\param[in] viewType
		*	The view type used to interpret the range.
		*\param[in] subresourceRange
		*	The subresource range.
		*\param[in] layoutState
		*	The layout state.
		*/
		CRG_API void setLayoutState( ImageId image
			, ImageViewType viewType
			, ImageSubresourceRange const & subresourceRange
			, LayoutState const & layoutState );
		/**
		*\brief
		*	Sets the layout state of an image view.
		*\param[in] view
		*	The image view (must not be a merged view).
		*\param[in] layoutState
		*	The layout state.
		*/
		CRG_API void setLayoutState( crg::ImageViewId view
			, LayoutState const & layoutState );
		/**
		*\brief
		*	Retrieves the layout state of an image subresource range.
		*\param[in] image
		*	The image.
		*\param[in] viewType
		*	The view type used to interpret the range.
		*\param[in] subresourceRange
		*	The subresource range.
		*\return
		*	The layout state (undefined layout, no access, bottom of pipe stage, if unknown).
		*/
		CRG_API LayoutState getLayoutState( ImageId image
			, ImageViewType viewType
			, ImageSubresourceRange const & subresourceRange )const;
		/**
		*\brief
		*	Retrieves the layout state of an image view.
		*\param[in] view
		*	The image view (must not be a merged view).
		*\return
		*	The layout state (undefined layout, no access, bottom of pipe stage, if unknown).
		*/
		CRG_API LayoutState getLayoutState( ImageViewId view )const;
		/**
		*\brief
		*	The layout states, per image ID.
		*/
		LayerLayoutStatesMap images;
	};
}
