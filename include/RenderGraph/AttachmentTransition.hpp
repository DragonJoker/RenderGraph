/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "Attachment.hpp"

#include <vector>

namespace crg
{
	/**
	*\brief
	*	A transition of a resource view, from the attachment that outputs it to the attachment that reads it.
	*\tparam DataT
	*	The resource view type (ImageViewId or BufferViewId).
	*/
	template< typename DataT >
	struct DataTransitionT
	{
		/**
		*\param[in] data
		*	The transitioned resource view.
		*\param[in] outputAttach
		*	The attachment writing the resource (source of the transition).
		*\param[in] inputAttach
		*	The attachment reading the resource (destination of the transition).
		*/
		DataTransitionT( DataT data, Attachment outputAttach, Attachment inputAttach )noexcept
			: data{ std::move( data ) }
			, outputAttach{ std::move( outputAttach ) }
			, inputAttach{ std::move( inputAttach ) }
		{
		}

		/**
		*\brief
		*	The transitioned resource view.
		*/
		DataT data;
		/**
		*\brief
		*	The attachment writing the resource (source of the transition).
		*/
		Attachment outputAttach;
		/**
		*\brief
		*	The attachment reading the resource (destination of the transition).
		*/
		Attachment inputAttach;

	private:
		friend bool operator==( DataTransitionT const & lhs, DataTransitionT const & rhs )
		{
			return match( lhs.data, rhs.data )
				&& lhs.outputAttach == rhs.outputAttach
				&& lhs.inputAttach == rhs.inputAttach;
		}
	};
	/**
	*\brief
	*	The image and buffer transitions of a graph node.
	*/
	struct AttachmentTransitions
	{
		/**
		*\brief
		*	The image transitions.
		*/
		ImageTransitionArray imageTransitions;
		/**
		*\brief
		*	The buffer transitions.
		*/
		BufferTransitionArray bufferTransitions;
	};
	/**
	*\brief
	*	Removes the duplicate transitions, keeping the first occurrence of each.
	*\param[in] value
	*	The transitions.
	*\return
	*	The transitions, without duplicates.
	*/
	AttachmentTransitions mergeIdenticalTransitions( AttachmentTransitions value );
}
