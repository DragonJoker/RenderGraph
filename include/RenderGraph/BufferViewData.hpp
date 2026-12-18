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
	*	Basic buffer view data, from which views will be created.
	*/
	struct BufferViewData
	{
		/**
		*\brief
		*	The view name.
		*/
		std::string name;
		/**
		*\brief
		*	The viewed buffer.
		*/
		BufferId buffer;
		/**
		*\brief
		*	The view creation informations (format and range).
		*/
		BufferViewCreateInfo info;
		/**
		*\brief
		*	The views this view was merged from (see FrameGraph::mergeViews), empty for a regular view.
		*/
		BufferViewIdArray source{};

		/**
		*\param[in] name
		*	The view name.
		*\param[in] buffer
		*	The viewed buffer.
		*\param[in] subresourceRange
		*	The viewed range (offset and size).
		*\param[in] format
		*	The texel format, PixelFormat::eUNDEFINED for a non texel buffer view.
		*/
		explicit BufferViewData( std::string name = {}
			, BufferId buffer = BufferId{}
			, BufferSubresourceRange subresourceRange = {}
			, PixelFormat format = PixelFormat::eUNDEFINED )
			: name{ std::move( name ) }
			, buffer{ std::move( buffer ) }
			, info{ format, subresourceRange }
		{
		}

	private:
		friend bool operator==( BufferViewData const & lhs, BufferViewData const & rhs )
		{
			return lhs.buffer == rhs.buffer
				&& lhs.info == rhs.info;
		}
	};

	/**
	*\brief
	*	A vertex buffer, with its vertex input layout.
	*/
	struct VertexBuffer
	{
		/**
		*\param[in] pbuffer
		*	The buffer view.
		*\param[in] pvertexAttribs
		*	The vertex input attributes descriptions.
		*\param[in] pvertexBindings
		*	The vertex input bindings descriptions.
		*/
		explicit VertexBuffer( BufferViewId pbuffer = BufferViewId{}
			, VkVertexInputAttributeDescriptionArray pvertexAttribs = {}
			, VkVertexInputBindingDescriptionArray pvertexBindings = {} )
			: buffer{ std::move( pbuffer ) }
			, vertexAttribs{ std::move( pvertexAttribs ) }
			, vertexBindings{ std::move( pvertexBindings ) }
		{
			doUpdateState();
		}

		/**
		*\brief
		*	Copy constructor, inputState is updated to point to the copied descriptions.
		*/
		VertexBuffer( VertexBuffer const & rhs )
			: buffer{ rhs.buffer }
			, vertexAttribs{ rhs.vertexAttribs }
			, vertexBindings{ rhs.vertexBindings }
		{
			doUpdateState();
		}

		/**
		*\brief
		*	Move constructor, inputState is updated to point to the moved descriptions.
		*/
		VertexBuffer( VertexBuffer && rhs )noexcept
			: buffer{ std::move( rhs.buffer ) }
			, vertexAttribs{ std::move( rhs.vertexAttribs ) }
			, vertexBindings{ std::move( rhs.vertexBindings ) }
		{
			doUpdateState();
		}

		/**
		*\brief
		*	Copy assignment operator, inputState is updated to point to the copied descriptions.
		*/
		VertexBuffer & operator=( VertexBuffer const & rhs )
		{
			buffer = rhs.buffer;
			vertexAttribs = rhs.vertexAttribs;
			vertexBindings = rhs.vertexBindings;
			doUpdateState();

			return *this;
		}

		/**
		*\brief
		*	Move assignment operator, inputState is updated to point to the moved descriptions.
		*/
		VertexBuffer & operator=( VertexBuffer && rhs )noexcept
		{
			buffer = std::move( rhs.buffer );
			vertexAttribs = std::move( rhs.vertexAttribs );
			vertexBindings = std::move( rhs.vertexBindings );
			doUpdateState();

			return *this;
		}

		/**
		*\brief
		*	The buffer view.
		*/
		BufferViewId buffer;
		/**
		*\brief
		*	The vertex input attributes descriptions.
		*/
		VkVertexInputAttributeDescriptionArray vertexAttribs;
		/**
		*\brief
		*	The vertex input bindings descriptions.
		*/
		VkVertexInputBindingDescriptionArray vertexBindings;
		/**
		*\brief
		*	The vertex input state, pointing to vertexAttribs and vertexBindings.
		*/
		VkPipelineVertexInputStateCreateInfo inputState{ VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO, nullptr, {}, {}, {}, {}, {} };

	private:
		void doUpdateState()
		{
			inputState.vertexAttributeDescriptionCount = uint32_t( vertexAttribs.size() );
			inputState.pVertexAttributeDescriptions = vertexAttribs.data();
			inputState.vertexBindingDescriptionCount = uint32_t( vertexBindings.size() );
			inputState.pVertexBindingDescriptions = vertexBindings.data();
		}
	};

	/**
	*\brief
	*	An index buffer.
	*/
	struct IndexBuffer
	{
		/**
		*\param[in] pbuffer
		*	The buffer view.
		*/
		explicit IndexBuffer( BufferViewId pbuffer = BufferViewId{} )
			: buffer{ std::move( pbuffer ) }
		{
		}

		/**
		*\brief
		*	The buffer view.
		*/
		BufferViewId buffer;

	private:
		friend bool operator==( IndexBuffer const & lhs, IndexBuffer const & rhs ) = default;
	};

	/**
	*\brief
	*	An indirect commands buffer.
	*/
	struct IndirectBuffer
	{
		/**
		*\param[in] pbuffer
		*	The buffer view.
		*\param[in] pstride
		*	The stride between two indirect commands, in bytes.
		*/
		explicit IndirectBuffer( BufferViewId pbuffer
			, uint32_t pstride )
			: buffer{ std::move( pbuffer ) }
			, stride{ pstride }
		{
		}

		/**
		*\brief
		*	The buffer view.
		*/
		BufferViewId buffer;
		/**
		*\brief
		*	The stride between two indirect commands, in bytes.
		*/
		uint32_t stride;

	private:
		friend bool operator==( IndirectBuffer const & lhs, IndirectBuffer const & rhs ) = default;
	};

	/**
	*\brief
	*	Specialisation of DefaultValueGetterT for VertexBuffer.
	*/
	template<>
	struct DefaultValueGetterT< VertexBuffer >
	{
		/**
		*\return
		*	The default value: an empty VertexBuffer.
		*/
		static VertexBuffer get()
		{
			VertexBuffer const result{};
			return result;
		}
	};

	/**
	*\brief
	*	Specialisation of DefaultValueGetterT for IndexBuffer.
	*/
	template<>
	struct DefaultValueGetterT< IndexBuffer >
	{
		/**
		*\return
		*	The default value: an IndexBuffer with an invalid buffer view.
		*/
		static IndexBuffer get()
		{
			IndexBuffer const result{ BufferViewId{} };
			return result;
		}
	};

	/**
	*\brief
	*	Specialisation of DefaultValueGetterT for IndirectBuffer.
	*/
	template<>
	struct DefaultValueGetterT< IndirectBuffer >
	{
		/**
		*\return
		*	The default value: an IndirectBuffer with an invalid buffer view and a 0 stride.
		*/
		static IndirectBuffer get()
		{
			IndirectBuffer const result{ BufferViewId{}, 0u };
			return result;
		}
	};
}
