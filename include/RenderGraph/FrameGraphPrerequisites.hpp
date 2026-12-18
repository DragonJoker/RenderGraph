/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "FrameGraphFunctions.hpp"

namespace crg
{
	/**
	*\brief
	*	The default colour blend attachment state.
	*\remarks
	*	Blending is disabled, and all colour components are written.
	*/
	static constexpr PipelineColorBlendAttachmentState DefaultBlendState;

	/**
	*\brief
	*	The default value for a type.
	*\remarks
	*	Retrieved through DefaultValueGetterT< TypeT >::get(), which must be specialised for \p TypeT.
	*\tparam TypeT
	*	The value type.
	*/
	template< typename TypeT >
	static inline const TypeT defaultV = DefaultValueGetterT< TypeT >::get();

	/**
	*\brief
	*	DefaultValueGetterT specialisation for VkPipelineVertexInputStateCreateInfo.
	*/
	template<>
	struct DefaultValueGetterT< VkPipelineVertexInputStateCreateInfo >
	{
		/**
		*\brief
		*	Retrieves the default vertex input state.
		*\return
		*	A vertex input state without any vertex binding nor attribute.
		*/
		static VkPipelineVertexInputStateCreateInfo get()
		{
			VkPipelineVertexInputStateCreateInfo const result{ []()
				{
					return VkPipelineVertexInputStateCreateInfo{ VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO
						, nullptr
						, {}
						, {}
						, {}
						, {}
						, {} };
				}() };
			return result;
		}
	};

	/**
	*\brief
	*	Shortcut to RawTyperT< TypeT >::Type.
	*\tparam TypeT
	*	The source type.
	*/
	template< typename TypeT >
	using RawTypeT = typename RawTyperT< TypeT >::Type;
}
