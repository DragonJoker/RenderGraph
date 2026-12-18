/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#pragma warning( push )
#pragma warning( disable: 4365 )
#pragma warning( disable: 4865 )
#pragma warning( disable: 5262 )
#include <vulkan/vulkan.h>

#include <algorithm>
#include <bit>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <set>
#include <unordered_map>
#include <vector>
#pragma warning( pop )

/**
*\brief
*	Export/import attribute for the library public symbols.
*\remarks
*	Expands to \p __declspec( dllexport ) when building the RenderGraph shared library on Windows,
*	to \p __declspec( dllimport ) when using it,
*	and to nothing on other platforms or when \p CRG_BUILD_STATIC is defined.
*/
#if !defined( _WIN32 ) || defined( CRG_BUILD_STATIC )
#	define CRG_API
#else
#	if defined( RenderGraph_EXPORTS )
#		define CRG_API __declspec( dllexport )
#	else
#		define CRG_API __declspec( dllimport )
#	endif
#endif

namespace crg
{
	struct Attachment;
	struct AttachmentTransitions;
	struct BufferData;
	struct BufferViewData;
	struct FramePass;
	struct FramePassGroup;
	struct GraphContext;
	struct GraphNode;
	struct ImageData;
	struct ImageViewData;
	struct IndexBuffer;
	struct IndirectBuffer;
	struct LayoutState;
	struct PipelineState;
	struct RootNode;
	struct Sampler;
	struct SamplerDesc;
	struct SemaphoreWait;
	struct Texcoord;
	struct VertexBuffer;
	struct WriteDescriptorSet;

	class Buffer;
	class ContextResourcesCache;
	class Exception;
	class Fence;
	class FrameGraph;
	class FramePassTimer;
	class GraphVisitor;
	class Image;
	class ImageCopy;
	class PipelinePass;
	class RecordContext;
	class RenderPass;
	class RenderQuad;
	class ResourceHandler;
	class ResourcesCache;
	class RunnableGraph;
	class RunnablePass;

	template< typename DataT >
	struct Id;
	template< typename DataT >
	struct DataTransitionT;
	/**
	*\brief
	*	An array of data transitions.
	*\tparam DataT
	*	The transitioned data type.
	*/
	template< typename DataT >
	using DataTransitionArrayT = std::vector< DataTransitionT< DataT > >;
	template< typename VkTypeT >
	struct ContextObjectT;
	/**
	*\brief
	*	Gives the default value for a type.
	*\remarks
	*	The primary template is not defined: each specialisation provides a static \p get() function returning the default value.
	*	Use defaultV to access the value.
	*\tparam TypeT
	*	The value type.
	*/
	template< typename TypeT >
	struct DefaultValueGetterT;
	template< typename TypeT >
	struct RawTyperT;

	/**
	*\brief
	*	Identifier of a buffer.
	*/
	using BufferId = Id< BufferData >;
	/**
	*\brief
	*	Identifier of a buffer view.
	*/
	using BufferViewId = Id< BufferViewData >;
	/**
	*\brief
	*	Identifier of an image.
	*/
	using ImageId = Id< ImageData >;
	/**
	*\brief
	*	Identifier of an image view.
	*/
	using ImageViewId = Id< ImageViewData >;
	/**
	*\brief
	*	The access state of a resource.
	*/
	using AccessState = PipelineState;
	/**
	*\brief
	*	Cache of dependency check results, indexed by hash.
	*/
	using DependencyCache = std::unordered_map< size_t, bool >;
	/**
	*\brief
	*	Dependency check results caches, per pass.
	*/
	using PassDependencyCache = std::unordered_map< FramePass const *, DependencyCache >;
	/**
	*\brief
	*	A size or offset in device memory, in bytes.
	*/
	using DeviceSize = VkDeviceSize;

	/**
	*\brief
	*	A Vulkan buffer and its bound device memory.
	*/
	struct BufferMemory
	{
		/**
		*\brief
		*	Constructor.
		*\param[in] buf
		*	The buffer.
		*\param[in] mem
		*	The buffer memory.
		*/
		explicit BufferMemory( VkBuffer buf = {}
			, VkDeviceMemory mem = {} )noexcept
			: buffer{ buf }
			, memory{ mem }
		{
		}

		/**
		*\brief
		*	The buffer.
		*/
		VkBuffer buffer{};
		/**
		*\brief
		*	The memory bound to the buffer.
		*/
		VkDeviceMemory memory{};

	private:
		friend bool operator==( BufferMemory const & lhs, BufferMemory const & rhs ) = default;
	};

	/**
	*\brief
	*	A Vulkan image and its bound device memory.
	*/
	struct ImageMemory
	{
		/**
		*\brief
		*	Constructor.
		*\param[in] img
		*	The image.
		*\param[in] mem
		*	The image memory.
		*/
		explicit ImageMemory( VkImage img = {}
			, VkDeviceMemory mem = {} )noexcept
			: image{ img }
			, memory{ mem }
		{
		}

		/**
		*\brief
		*	The image.
		*/
		VkImage image{};
		/**
		*\brief
		*	The memory bound to the image.
		*/
		VkDeviceMemory memory{};

	private:
		friend bool operator==( ImageMemory const & lhs, ImageMemory const & rhs ) = default;
	};

	/**
	*\brief
	*	Owning pointer to an Attachment.
	*/
	using AttachmentPtr = std::unique_ptr< Attachment >;
	/**
	*\brief
	*	Owning pointer to a FramePass.
	*/
	using FramePassPtr = std::unique_ptr< FramePass >;
	/**
	*\brief
	*	Owning pointer to a FramePassGroup.
	*/
	using FramePassGroupPtr = std::unique_ptr< FramePassGroup >;
	/**
	*\brief
	*	Owning pointer to a GraphNode.
	*/
	using GraphNodePtr = std::unique_ptr< GraphNode >;
	/**
	*\brief
	*	Owning pointer to a RunnableGraph.
	*/
	using RunnableGraphPtr = std::unique_ptr< RunnableGraph >;
	/**
	*\brief
	*	Owning pointer to a RunnablePass.
	*/
	using RunnablePassPtr = std::unique_ptr< RunnablePass >;
	/**
	*\brief
	*	Owning pointer to a VertexBuffer.
	*/
	using VertexBufferPtr = std::unique_ptr< VertexBuffer >;

	/**
	*\brief
	*	A (non owning) pointer to an adjacent node in the graph.
	*/
	using GraphAdjacentNode = GraphNode *;
	/**
	*\brief
	*	A (non owning) pointer to a constant adjacent node in the graph.
	*/
	using ConstGraphAdjacentNode = GraphNode const *;

	/**
	*\brief
	*	The transition between two states of an image view.
	*/
	using ImageTransition = DataTransitionT< ImageViewId >;
	/**
	*\brief
	*	An array of image view transitions.
	*/
	using ImageTransitionArray = DataTransitionArrayT< ImageViewId >;
	/**
	*\brief
	*	The transition between two states of a buffer.
	*/
	using BufferTransition = DataTransitionT< BufferViewId >;
	/**
	*\brief
	*	An array of buffer view transitions.
	*/
	using BufferTransitionArray = DataTransitionArrayT< BufferViewId >;

	/**
	*\brief
	*	An array of (non owning) attachment pointers.
	*/
	using AttachmentArray = std::vector< Attachment const * >;
	/**
	*\brief
	*	An array of buffer view identifiers.
	*/
	using BufferViewIdArray = std::vector< BufferViewId >;
	/**
	*\brief
	*	An array of owning pass pointers.
	*/
	using FramePassPtrArray = std::vector< FramePassPtr >;
	/**
	*\brief
	*	An array of owning pass group pointers.
	*/
	using FramePassGroupPtrArray = std::vector< FramePassGroupPtr >;
	/**
	*\brief
	*	An array of (non owning) graph pointers.
	*/
	using FrameGraphArray = std::vector< FrameGraph const * >;
	/**
	*\brief
	*	An array of (non owning) pass pointers.
	*/
	using FramePassArray = std::vector< FramePass const * >;
	/**
	*\brief
	*	An array of adjacent nodes.
	*/
	using GraphAdjacentNodeArray = std::vector< GraphAdjacentNode >;
	/**
	*\brief
	*	An array of constant adjacent nodes.
	*/
	using ConstGraphAdjacentNodeArray = std::vector< ConstGraphAdjacentNode >;
	/**
	*\brief
	*	An array of owning node pointers.
	*/
	using GraphNodePtrArray = std::vector< GraphNodePtr >;
	/**
	*\brief
	*	An array of descriptor writes.
	*/
	using WriteDescriptorSetArray = std::vector< WriteDescriptorSet >;
	/**
	*\brief
	*	The attachment transitions, per adjacent node.
	*/
	using AttachmentsNodeMap = std::map< ConstGraphAdjacentNode, AttachmentTransitions >;
	/**
	*\brief
	*	An array of image view identifiers.
	*/
	using ImageViewIdArray = std::vector< ImageViewId >;
	/**
	*\brief
	*	An array of semaphore waits.
	*/
	using SemaphoreWaitArray = std::vector< SemaphoreWait >;

	/**
	*\name
	*	Vulkan structures arrays.
	*\remarks
	*	Each alias is a \p std::vector of the Vulkan type it is named after
	*	(VkScissorArray holds VkRect2D values).
	*/
	/**@{*/
	using VkAttachmentDescriptionArray = std::vector< VkAttachmentDescription >;
	using VkAttachmentReferenceArray = std::vector< VkAttachmentReference >;
	using VkBufferArray = std::vector< VkBuffer >;
	using VkBufferViewArray = std::vector< VkBufferView >;
	using VkDescriptorBufferInfoArray = std::vector< VkDescriptorBufferInfo >;
	using VkDescriptorImageInfoArray = std::vector< VkDescriptorImageInfo >;
	using VkDescriptorSetLayoutBindingArray = std::vector< VkDescriptorSetLayoutBinding >;
	using VkDescriptorPoolSizeArray = std::vector< VkDescriptorPoolSize >;
	using VkImageViewArray = std::vector< VkImageView >;
	using VkPipelineColorBlendAttachmentStateArray = std::vector< VkPipelineColorBlendAttachmentState >;
	using VkPipelineShaderStageCreateInfoArray = std::vector< VkPipelineShaderStageCreateInfo >;
	using VkPushConstantRangeArray = std::vector< VkPushConstantRange >;
	using VkScissorArray = std::vector< VkRect2D >;
	using VkSubpassDependencyArray = std::vector< VkSubpassDependency >;
	using VkVertexInputAttributeDescriptionArray = std::vector< VkVertexInputAttributeDescription >;
	using VkVertexInputBindingDescriptionArray = std::vector< VkVertexInputBindingDescription >;
	using VkViewportArray = std::vector< VkViewport >;
	using VkWriteDescriptorSetArray = std::vector< VkWriteDescriptorSet >;
	/**@}*/

	/**
	*\brief
	*	Layout states, per mip level.
	*/
	using MipLayoutStates = std::map< uint32_t, LayoutState >;
	/**
	*\brief
	*	Mip levels layout states, per array layer.
	*/
	using LayerLayoutStates = std::map< uint32_t, MipLayoutStates >;
	/**
	*\brief
	*	Layers layout states, per resource id.
	*/
	using LayoutStateMap = std::unordered_map< uint32_t, LayerLayoutStates >;
	/**
	*\brief
	*	Layers layout states, per image id.
	*/
	using LayerLayoutStatesMap = std::map< uint32_t, LayerLayoutStates >;
	/**
	*\brief
	*	Access states, per buffer id.
	*/
	using AccessStateMap = std::unordered_map< uint32_t, AccessState >;
	/**
	*\brief
	*	Layout states of image views.
	*/
	using ViewsLayout = LayoutStateMap;
	/**
	*\brief
	*	Access states of buffers.
	*/
	using BuffersLayout = AccessStateMap;
	/**
	*\brief
	*	Owning pointer to a ViewsLayout.
	*/
	using ViewsLayoutPtr = std::unique_ptr< ViewsLayout >;
	/**
	*\brief
	*	Owning pointer to a BuffersLayout.
	*/
	using BuffersLayoutPtr = std::unique_ptr< BuffersLayout >;
	/**
	*\brief
	*	An array of owning ViewsLayout pointers.
	*/
	using ViewsLayouts = std::vector< ViewsLayoutPtr >;
	/**
	*\brief
	*	An array of owning BuffersLayout pointers.
	*/
	using BuffersLayouts = std::vector< BuffersLayoutPtr >;

	/**
	*\brief
	*	Iterators into a ViewsLayouts array, indexed by integer key.
	*/
	using ViewLayoutIterators = std::map< uint32_t, ViewsLayouts::iterator >;
	/**
	*\brief
	*	Iterators into a BuffersLayouts array, indexed by integer key.
	*/
	using BufferLayoutIterators = std::map< uint32_t, BuffersLayouts::iterator >;
}
