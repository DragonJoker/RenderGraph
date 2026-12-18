/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/FrameGraphPrerequisites.hpp"

namespace crg
{
	/**
	*\brief
	*	Typed identifier of a resource registered in a graph (buffer, image, view...).
	*\remarks
	*	Identifiers are created by the resource handler, starting at 1, so an id of 0 denotes an invalid (null) identifier.
	*	Comparisons only use the id value.
	*\tparam TypeT
	*	The type of the identified data (e.g. ImageData, BufferViewData).
	*/
	template< typename TypeT >
	struct Id
	{
		/**
		*\brief
		*	The numeric identifier value.
		*/
		uint32_t id;
		/**
		*\brief
		*	The identified data.
		*/
		TypeT const * data;

		/**
		*\brief
		*	Constructor.
		*\param[in] id
		*	The numeric identifier value.
		*\param[in] data
		*	The identified data.
		*/
		explicit Id( uint32_t id = 0u
			, TypeT const * data = nullptr )
			: id{ id }
			, data{ data }
		{
		}

	private:
		/**
		*\brief
		*	Equality operator, compares the id values only.
		*\param[in] lhs
		*	The left-hand operand.
		*\param[in] rhs
		*	The right-hand operand.
		*\return
		*	\p true if both ids have the same value.
		*/
		friend bool operator==( Id const & lhs, Id const & rhs )
		{
			return lhs.id == rhs.id;
		}
	};

	/**
	*\brief
	*	Less-than operator, compares the id values.
	*\tparam TypeT
	*	The type of the identified data.
	*\param[in] lhs
	*	The left-hand operand.
	*\param[in] rhs
	*	The right-hand operand.
	*\return
	*	\p true if \p lhs id value is less than \p rhs one.
	*/
	template< typename TypeT >
	inline bool operator<( Id< TypeT > const & lhs, Id< TypeT > const & rhs )
	{
		return lhs.id < rhs.id;
	}

	/**
	*\brief
	*	Greater-than operator, compares the id values.
	*\tparam TypeT
	*	The type of the identified data.
	*\param[in] lhs
	*	The left-hand operand.
	*\param[in] rhs
	*	The right-hand operand.
	*\return
	*	\p true if \p lhs id value is greater than \p rhs one.
	*/
	template< typename TypeT >
	inline bool operator>( Id< TypeT > const & lhs, Id< TypeT > const & rhs )
	{
		return lhs.id > rhs.id;
	}
}
