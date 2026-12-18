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
	*	Basic buffer data, from which buffers will be created.
	*/
	struct BufferData
	{
		/**
		*\brief
		*	The buffer name.
		*/
		std::string name;
		/**
		*\brief
		*	The buffer creation informations.
		*	For a paged buffer, the size is the size of one page.
		*/
		BufferCreateInfo info;
		/**
		*\brief
		*	The maximum number of pages of the buffer (must be at least 1).
		*\remarks
		*	When greater than 1, the buffer is a paged buffer: one Vulkan buffer of info.size bytes is created per allocated page.
		*/
		uint32_t maxPages{ 1u };
		/**
		*\brief
		*	The number of pages currently allocated (updated by the resource handler).
		*/
		uint32_t allocatedPages{};

		/**
		*\param[in] pname
		*	The buffer name.
		*\param[in] pflags
		*	The buffer creation flags.
		*\param[in] psize
		*	The buffer size (the page size for a paged buffer).
		*\param[in] pmaxPages
		*	The maximum number of pages.
		*\param[in] pusage
		*	The buffer usage flags.
		*\param[in] pmemory
		*	The memory properties of the buffer memory.
		*/
		explicit BufferData( std::string pname = {}
			, BufferCreateFlags pflags = {}
			, DeviceSize psize = {}
			, uint32_t pmaxPages = 1u
			, BufferUsageFlags pusage = {}
			, MemoryPropertyFlags pmemory = MemoryPropertyFlags::eDeviceLocal )
			: name{ std::move( pname ) }
			, info{ pflags, psize, pusage, pmemory }
			, maxPages{ pmaxPages }
		{
		}

		/**
		*\brief
		*	Creates a single page buffer data.
		*\param[in] pname
		*	The buffer name.
		*\param[in] pflags
		*	The buffer creation flags.
		*\param[in] psize
		*	The buffer size.
		*\param[in] pusage
		*	The buffer usage flags.
		*\param[in] pmemory
		*	The memory properties of the buffer memory.
		*/
		explicit BufferData( std::string pname = {}
			, BufferCreateFlags pflags = {}
			, DeviceSize psize = {}
			, BufferUsageFlags pusage = {}
			, MemoryPropertyFlags pmemory = MemoryPropertyFlags::eDeviceLocal )
			: BufferData{ std::move( pname ), pflags, psize, 1u, pusage, pmemory }
		{
		}

	private:
		friend bool operator==( BufferData const & lhs, BufferData const & rhs ) = default;
	};
}
