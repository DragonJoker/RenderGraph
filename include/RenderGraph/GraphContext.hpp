/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "FrameGraphPrerequisites.hpp"

#include <array>
#include <functional>
#include <string>
#include <unordered_map>
#pragma warning( push )
#pragma warning( disable: 4365 )
#pragma warning( disable: 5262 )
#include <mutex>
#pragma warning( pop )

namespace crg
{
	/**
	*\brief
	*	Debug information about a Vulkan object type.
	*\remarks
	*	The primary template is not defined, each specialisation provides:
	*	<ul>
	*	<li>UtilsValue: the VkObjectType value, if VK_EXT_debug_utils is available.</li>
	*	<li>ReportValue: the VkDebugReportObjectTypeEXT value, if VK_EXT_debug_report or VK_EXT_debug_marker is available.</li>
	*	<li>Name: the type name.</li>
	*	</ul>
	*\tparam ObjectT
	*	The Vulkan handle type.
	*/
	template< typename ObjectT >
	struct DebugTypeTraits;

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkBuffer.
	*/
	template<>
	struct DebugTypeTraits< VkBuffer >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_BUFFER;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_BUFFER_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkBuffer" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkCommandBuffer.
	*/
	template<>
	struct DebugTypeTraits< VkCommandBuffer >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_COMMAND_BUFFER;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_COMMAND_BUFFER_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkCommandBuffer" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkDevice.
	*/
	template<>
	struct DebugTypeTraits< VkDevice >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_PHYSICAL_DEVICE;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_PHYSICAL_DEVICE_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkDevice" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkInstance.
	*/
	template<>
	struct DebugTypeTraits< VkInstance >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_INSTANCE;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_INSTANCE_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkInstance" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkPhysicalDevice.
	*/
	template<>
	struct DebugTypeTraits< VkPhysicalDevice >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_PHYSICAL_DEVICE;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_PHYSICAL_DEVICE_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkPhysicalDevice" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkQueue.
	*/
	template<>
	struct DebugTypeTraits< VkQueue >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_QUEUE;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_QUEUE_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkQueue" };
	};

#if ( VK_USE_64_BIT_PTR_DEFINES == 1 )
	/**
	*\brief
	*	DebugTypeTraits specialisation for VkBufferView.
	*/
	template<>
	struct DebugTypeTraits< VkBufferView >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_BUFFER_VIEW;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_BUFFER_VIEW_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkBufferView" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkCommandPool.
	*/
	template<>
	struct DebugTypeTraits< VkCommandPool >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_COMMAND_POOL;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_COMMAND_POOL_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkCommandPool" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkDescriptorPool.
	*/
	template<>
	struct DebugTypeTraits< VkDescriptorPool >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_DESCRIPTOR_POOL;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_DESCRIPTOR_POOL_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkDescriptorPool" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkDescriptorSet.
	*/
	template<>
	struct DebugTypeTraits< VkDescriptorSet >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_DESCRIPTOR_SET;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_DESCRIPTOR_SET_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkDescriptorSet" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkDescriptorSetLayout.
	*/
	template<>
	struct DebugTypeTraits< VkDescriptorSetLayout >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkDescriptorSetLayout" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkDeviceMemory.
	*/
	template<>
	struct DebugTypeTraits< VkDeviceMemory >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_DEVICE_MEMORY;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_DEVICE_MEMORY_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkDeviceMemory" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkEvent.
	*/
	template<>
	struct DebugTypeTraits< VkEvent >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_EVENT;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_EVENT_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkEvent" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkFence.
	*/
	template<>
	struct DebugTypeTraits< VkFence >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_FENCE;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_FENCE_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkFence" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkFramebuffer.
	*/
	template<>
	struct DebugTypeTraits< VkFramebuffer >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_FRAMEBUFFER;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_FRAMEBUFFER_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkFramebuffer" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkImage.
	*/
	template<>
	struct DebugTypeTraits< VkImage >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_IMAGE;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_IMAGE_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkImage" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkImageView.
	*/
	template<>
	struct DebugTypeTraits< VkImageView >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_IMAGE_VIEW;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_IMAGE_VIEW_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkImageView" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkPipeline.
	*/
	template<>
	struct DebugTypeTraits< VkPipeline >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_PIPELINE;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_PIPELINE_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkPipeline" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkPipelineLayout.
	*/
	template<>
	struct DebugTypeTraits< VkPipelineLayout >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_PIPELINE_LAYOUT;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_PIPELINE_LAYOUT_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkPipelineLayout" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkQueryPool.
	*/
	template<>
	struct DebugTypeTraits< VkQueryPool >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_QUERY_POOL;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_QUERY_POOL_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkQueryPool" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkRenderPass.
	*/
	template<>
	struct DebugTypeTraits< VkRenderPass >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_RENDER_PASS;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_RENDER_PASS_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkRenderPass" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkSampler.
	*/
	template<>
	struct DebugTypeTraits< VkSampler >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_SAMPLER;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_SAMPLER_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkSampler" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkSemaphore.
	*/
	template<>
	struct DebugTypeTraits< VkSemaphore >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_SEMAPHORE;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_SEMAPHORE_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkSemaphore" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkShaderModule.
	*/
	template<>
	struct DebugTypeTraits< VkShaderModule >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_SHADER_MODULE;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_SHADER_MODULE_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkShaderModule" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkSurfaceKHR.
	*/
	template<>
	struct DebugTypeTraits< VkSurfaceKHR >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_SURFACE_KHR;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_SURFACE_KHR_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkSurfaceKHR" };
	};

	/**
	*\brief
	*	DebugTypeTraits specialisation for VkSwapchainKHR.
	*/
	template<>
	struct DebugTypeTraits< VkSwapchainKHR >
	{
#if VK_EXT_debug_utils
		/**
		*\brief
		*	The matching VkObjectType value.
		*/
		static VkObjectType constexpr UtilsValue = VK_OBJECT_TYPE_SWAPCHAIN_KHR;
#endif
#if VK_EXT_debug_report || VK_EXT_debug_marker
		/**
		*\brief
		*	The matching VkDebugReportObjectTypeEXT value.
		*/
		static VkDebugReportObjectTypeEXT constexpr ReportValue = VK_DEBUG_REPORT_OBJECT_TYPE_SWAPCHAIN_KHR_EXT;
#endif
		/**
		*\brief
		*	The Vulkan type name.
		*/
		static inline std::string Name{ "VkSwapchainKHR" };
	};

#endif // ( VK_USE_64_BIT_PTR_DEFINES == 1 )

	/**
	*\brief
	*	Describes a debug block (label or marker region) in a command buffer.
	*/
	struct DebugBlockInfo
	{
		/**
		*\brief
		*	The block name.
		*/
		std::string markerName;
		/**
		*\brief
		*	The block RGBA colour.
		*/
		std::array< float, 4 > colour;
	};

	/**
	*\brief
	*	Queue of deferred destruction functions.
	*\remarks
	*	Used to delay the destruction of Vulkan objects until they are no longer in use.
	*	The GraphContext queue is cleared by RunnableGraph::run, before submitting the graph command buffer.
	*/
	struct DeletionQueue
	{
		/**
		*\brief
		*	The destruction function signature.
		*/
		using CDtorFunc = void( GraphContext & );
		/**
		*\brief
		*	A destruction function.
		*/
		using DtorFunc = std::function< CDtorFunc >;
		/**
		*\brief
		*	An array of destruction functions.
		*/
		using DtorFuncArray = std::vector< DtorFunc >;

	public:
		/**
		*\brief
		*	Adds a destruction function to the queue.
		*\param[in] func
		*	The function, called with the context when the queue is cleared.
		*/
		void push( DtorFunc func )
		{
			m_toDelete.push_back( std::move( func ) );
		}

		/**
		*\brief
		*	Calls all the queued functions, and empties the queue.
		*\remarks
		*	The queue is emptied before the calls, so functions pushed during the calls are kept for the next clear.
		*\param[in] context
		*	The context given to the functions.
		*/
		void clear( GraphContext & context )
		{
			DtorFuncArray tmp{ std::move( m_toDelete ) };

			for ( DtorFunc const & func : tmp )
			{
				func( context );
			}
		}
		/**
		*\brief
		*	Moves all pending deletions to the end of \p dst, leaving this queue empty.
		*/
		void moveTo( DeletionQueue & dst )
		{
			if ( dst.m_toDelete.empty() )
			{
				dst.m_toDelete = std::move( m_toDelete );
			}
			else
			{
				dst.m_toDelete.insert( dst.m_toDelete.end()
					, std::make_move_iterator( m_toDelete.begin() )
					, std::make_move_iterator( m_toDelete.end() ) );
			}

			m_toDelete.clear();
		}

		bool empty()const noexcept
		{
			return m_toDelete.empty();
		}

	private:
		DtorFuncArray m_toDelete;
	};

	/**
	*\brief
	*	Holds the Vulkan device, its properties, and the device functions used by the library.
	*\remarks
	*	The device functions are loaded at construction, using the given vkGetDeviceProcAddr.
	*	When VK_EXT_debug_utils or VK_EXT_debug_marker is available, it also handles objects debug names,
	*	command buffers debug blocks, and tracking of registered objects, to report leaks at destruction.
	*/
	struct GraphContext
	{
		/**
		*\name
		*	Construction / Destruction.
		*\remarks
		*	The context is neither copyable nor movable.
		*/
		/**@{*/
		GraphContext( GraphContext  const & ) = delete;
		GraphContext( GraphContext  && ) = delete;
		GraphContext & operator=( GraphContext  const & ) = delete;
		GraphContext & operator=( GraphContext  && ) = delete;

		/**
		*\brief
		*	Constructor, loads the device functions.
		*\param[in] device
		*	The logical device.
		*\param[in] cache
		*	The pipeline cache used when creating pipelines.
		*\param[in] allocator
		*	The Vulkan allocation callbacks, may be null.
		*\param[in] memoryProperties
		*	The physical device memory properties, used to deduce memory types.
		*\param[in] properties
		*	The physical device properties.
		*\param[in] separateDepthStencilLayouts
		*	Tells if separate depth and stencil layouts can be used (VK_KHR_separate_depth_stencil_layouts).
		*\param[in] vkGetDeviceProcAddr
		*	The function used to load the device functions.
		*	If it or \p device is null, no function is loaded.
		*/
		CRG_API GraphContext( VkDevice device
			, VkPipelineCache cache
			, VkAllocationCallbacks const * allocator
			, VkPhysicalDeviceMemoryProperties memoryProperties
			, VkPhysicalDeviceProperties properties
			, bool separateDepthStencilLayouts
			, PFN_vkGetDeviceProcAddr vkGetDeviceProcAddr );
		/**
		*\brief
		*	Destructor.
		*\remarks
		*	When debug extensions are available, logs an error for each registered object that has not been unregistered.
		*/
		CRG_API ~GraphContext()noexcept;

		/**@}*/
		/**
		*\brief
		*	The logical device.
		*/
		VkDevice device{};
		/**
		*\brief
		*	The pipeline cache used when creating pipelines.
		*/
		VkPipelineCache cache{};
		/**
		*\brief
		*	The Vulkan allocation callbacks, may be null.
		*/
		VkAllocationCallbacks const * allocator{};
		/**
		*\brief
		*	The physical device memory properties.
		*/
		VkPhysicalDeviceMemoryProperties memoryProperties{};
		/**
		*\brief
		*	The physical device properties.
		*/
		VkPhysicalDeviceProperties properties{};
		/**
		*\brief
		*	The physical device features.
		*\remarks
		*	Not filled by the constructor.
		*/
		VkPhysicalDeviceFeatures features{};
		/**
		*\brief
		*	Tells if separate depth and stencil layouts can be used.
		*/
		bool separateDepthStencilLayouts;
		/**
		*\brief
		*	The deferred destruction queue.
		*\remarks
		*	Emptied by RunnableGraph::run, at each submission.
		*	With one frame in flight, the queued objects are destroyed immediately, since the previous submission is complete.
		*	With more frames in flight, they are handed to the submitted frame, and destroyed once its fence is signaled
		*	(at the latest when its slot is reused, or in RunnableGraph::waitIdle).
		*/
		DeletionQueue delQueue;
		/**
		*\brief
		*	The default maximum number of frames a RunnableGraph compiled with this context can have in flight.
		*\remarks
		*	1 (the default) means that each RunnableGraph::run waits for the previous submission to complete before recording.
		*	Can be overridden per graph, using FrameGraph::compile( GraphContext &, uint32_t ).
		*/
		uint32_t maxFramesInFlight{ 1u };

#define DECL_vkFunction( name )\
		PFN_vk##name vk##name{ nullptr }

		/**
		*\name
		*	Vulkan device functions.
		*\remarks
		*	Loaded at construction, null if they could not be loaded.
		*/
		/**@{*/
		DECL_vkFunction( CreateGraphicsPipelines );
		DECL_vkFunction( CreateComputePipelines );
		DECL_vkFunction( DestroyPipeline );
		DECL_vkFunction( CreatePipelineLayout );
		DECL_vkFunction( DestroyPipelineLayout );
		DECL_vkFunction( CreateDescriptorSetLayout );
		DECL_vkFunction( DestroyDescriptorSetLayout );
		DECL_vkFunction( CreateDescriptorPool );
		DECL_vkFunction( DestroyDescriptorPool );
		DECL_vkFunction( AllocateDescriptorSets );
		DECL_vkFunction( FreeDescriptorSets );
		DECL_vkFunction( CreateBuffer );
		DECL_vkFunction( DestroyBuffer );
		DECL_vkFunction( CreateBufferView );
		DECL_vkFunction( DestroyBufferView );
		DECL_vkFunction( GetBufferMemoryRequirements );
		DECL_vkFunction( GetImageMemoryRequirements );
		DECL_vkFunction( AllocateMemory );
		DECL_vkFunction( FreeMemory );
		DECL_vkFunction( BindBufferMemory );
		DECL_vkFunction( BindImageMemory );
		DECL_vkFunction( MapMemory );
		DECL_vkFunction( UnmapMemory );
		DECL_vkFunction( FlushMappedMemoryRanges );
		DECL_vkFunction( InvalidateMappedMemoryRanges );
		DECL_vkFunction( CreateRenderPass );
		DECL_vkFunction( DestroyRenderPass );
		DECL_vkFunction( CreateFramebuffer );
		DECL_vkFunction( DestroyFramebuffer );
		DECL_vkFunction( CreateImage );
		DECL_vkFunction( DestroyImage );
		DECL_vkFunction( CreateImageView );
		DECL_vkFunction( DestroyImageView );
		DECL_vkFunction( CreateSampler );
		DECL_vkFunction( DestroySampler );
		DECL_vkFunction( CreateCommandPool );
		DECL_vkFunction( DestroyCommandPool );
		DECL_vkFunction( AllocateCommandBuffers );
		DECL_vkFunction( FreeCommandBuffers );
		DECL_vkFunction( CreateSemaphore );
		DECL_vkFunction( DestroySemaphore );
		DECL_vkFunction( UpdateDescriptorSets );
		DECL_vkFunction( BeginCommandBuffer );
		DECL_vkFunction( EndCommandBuffer );
		DECL_vkFunction( QueueSubmit );
		DECL_vkFunction( CreateQueryPool );
		DECL_vkFunction( DestroyQueryPool );
		DECL_vkFunction( GetQueryPoolResults );
		DECL_vkFunction( ResetCommandBuffer );
		DECL_vkFunction( CreateEvent );
		DECL_vkFunction( DestroyEvent );
		DECL_vkFunction( ResetEvent );
		DECL_vkFunction( SetEvent );
		DECL_vkFunction( GetEventStatus );
		DECL_vkFunction( CreateFence );
		DECL_vkFunction( DestroyFence );
		DECL_vkFunction( GetFenceStatus );
		DECL_vkFunction( WaitForFences );
		DECL_vkFunction( ResetFences );

		DECL_vkFunction( CmdBindPipeline );
		DECL_vkFunction( CmdBindDescriptorSets );
		DECL_vkFunction( CmdBindVertexBuffers );
		DECL_vkFunction( CmdBindIndexBuffer );
		DECL_vkFunction( CmdClearColorImage );
		DECL_vkFunction( CmdClearDepthStencilImage );
		DECL_vkFunction( CmdDispatch );
		DECL_vkFunction( CmdDispatchIndirect );
		DECL_vkFunction( CmdDraw );
		DECL_vkFunction( CmdDrawIndexed );
		DECL_vkFunction( CmdDrawIndexedIndirect );
		DECL_vkFunction( CmdDrawIndirect );
		DECL_vkFunction( CmdBeginRenderPass );
		DECL_vkFunction( CmdEndRenderPass );
		DECL_vkFunction( CmdPushConstants );
		DECL_vkFunction( CmdResetQueryPool );
		DECL_vkFunction( CmdWriteTimestamp );
		DECL_vkFunction( CmdPipelineBarrier );
		DECL_vkFunction( CmdBlitImage );
		DECL_vkFunction( CmdCopyBuffer );
		DECL_vkFunction( CmdCopyBufferToImage );
		DECL_vkFunction( CmdCopyImage );
		DECL_vkFunction( CmdCopyImageToBuffer );
		DECL_vkFunction( CmdExecuteCommands );
		DECL_vkFunction( CmdResetEvent );
		DECL_vkFunction( CmdSetEvent );
		DECL_vkFunction( CmdWaitEvents );
		DECL_vkFunction( CmdFillBuffer );
		/**@}*/

#if VK_EXT_debug_utils || VK_EXT_debug_marker
		/**
		*\name
		*	Debug extensions functions.
		*\remarks
		*	VK_EXT_debug_utils and VK_EXT_debug_marker functions, depending on the available extensions.
		*	Loaded at construction, null if they could not be loaded (e.g. extension not enabled).
		*/
		/**@{*/
#	if VK_EXT_debug_utils
		DECL_vkFunction( SetDebugUtilsObjectNameEXT );
		DECL_vkFunction( CmdBeginDebugUtilsLabelEXT );
		DECL_vkFunction( CmdEndDebugUtilsLabelEXT );
#	endif
#	if VK_EXT_debug_marker
		DECL_vkFunction( DebugMarkerSetObjectNameEXT );
		DECL_vkFunction( CmdDebugMarkerBeginEXT );
		DECL_vkFunction( CmdDebugMarkerEndEXT );
#	endif
		/**@}*/
#undef DECL_vkFunction

#if VK_EXT_debug_utils || VK_EXT_debug_marker
		/**
		*\brief
		*	Begins a command buffer label.
		*\param[in] commandBuffer
		*	The command buffer.
		*\param[in] labelInfo
		*	The parameters of the label to begin.
		*/
		CRG_API void vkCmdBeginDebugBlock( VkCommandBuffer commandBuffer
			, DebugBlockInfo const & labelInfo )const;
		/**
		*\brief
		*	Ends the command label.
		*\param[in] commandBuffer
		*	The command buffer.
		*/
		CRG_API void vkCmdEndDebugBlock( VkCommandBuffer commandBuffer )const;
#endif
		/**
		*\brief
		*	Generates the next colour of a rainbow cycle, typically used for debug blocks.
		*\remarks
		*	The hue is increased at each call (the cycle is shared by all contexts), saturation and brightness are maximal.
		*\return
		*	The RGBA colour, with an alpha of 1.
		*/
		CRG_API std::array< float, 4u > getNextRainbowColour()const;
		/**
		*\brief
		*	Finds a memory type matching the given requirements.
		*\remarks
		*	Throws a crg::Exception if no memory type matches.
		*\param[in] typeBits
		*	The allowed memory types bits, as given in VkMemoryRequirements::memoryTypeBits.
		*\param[in] requirements
		*	The required memory properties.
		*\return
		*	The index of the first matching memory type.
		*/
		CRG_API uint32_t deduceMemoryType( uint32_t typeBits
			, VkMemoryPropertyFlags requirements )const;

	private:
		friend class ResourceHandler;
		struct ObjectAllocation
		{
			std::string type;
			std::string name;
			std::string callstack;
		};

		using CallstackCallback = std::function< std::string() >;
		CallstackCallback m_callstackCallback;
		std::mutex m_mutex;
		std::unordered_map< size_t, ObjectAllocation > m_allocated;

	public:
		/**
		*\brief
		*	Sets the callback used to retrieve the current call stack.
		*\remarks
		*	The call stack is stored for each registered object, and reported if the object has leaked.
		*\param[in] callback
		*	The callback.
		*/
		void setCallstackCallback( CallstackCallback callback )
		{
			m_callstackCallback = std::move( callback );
		}

		/**
		*\brief
		*	Registers an object: sets its debug name, and tracks it for leaks detection.
		*\remarks
		*	Prefer the crgRegisterObject macro, which expands to nothing when no debug extension is available.
		*\tparam ObjectT
		*	The Vulkan handle type, must have a DebugTypeTraits specialisation.
		*\param[in] context
		*	The context.
		*\param[in] name
		*	The object debug name.
		*\param[in] object
		*	The object.
		*/
		template< typename ObjectT >
		static void stRegisterObject( GraphContext & context
			, std::string const & name
			, ObjectT object )
		{
			using MyTraits = DebugTypeTraits< ObjectT >;
			context.doRegisterObject( uint64_t( object )
#if VK_EXT_debug_utils
				, uint32_t( MyTraits::UtilsValue )
#elif VK_EXT_debug_marker
				, uint32_t( MyTraits::ReportValue )
#endif
				, name
				, MyTraits::Name );
		}

		/**
		*\brief
		*	Sets the debug name of an object, without tracking it.
		*\remarks
		*	Prefer the crgRegisterObjectName macro, which expands to nothing when no debug extension is available.
		*\tparam ObjectT
		*	The Vulkan handle type, must have a DebugTypeTraits specialisation.
		*\param[in] context
		*	The context.
		*\param[in] name
		*	The object debug name.
		*\param[in] object
		*	The object.
		*/
		template< typename ObjectT >
		static void stRegisterObjectName( GraphContext & context
			, std::string const & name
			, ObjectT object )
		{
			using MyTraits = DebugTypeTraits< ObjectT >;
			context.doRegisterObjectName( uint64_t( object )
#if VK_EXT_debug_utils
				, uint32_t( MyTraits::UtilsValue )
#elif VK_EXT_debug_marker
				, uint32_t( MyTraits::ReportValue )
#endif
				, name );
		}

		/**
		*\brief
		*	Unregisters an object registered through stRegisterObject.
		*\remarks
		*	Prefer the crgUnregisterObject macro, which expands to nothing when no debug extension is available.
		*\tparam ObjectT
		*	The Vulkan handle type.
		*\param[in] context
		*	The context.
		*\param[in] object
		*	The object.
		*/
		template< typename ObjectT >
		static void stUnregisterObject( GraphContext & context, ObjectT object )
		{
			context.doUnregisterObject( uint64_t( object ) );
		}

	private:
#if VK_EXT_debug_utils
		/**
		*\brief
		*	Begins a command buffer label.
		*\param[in] labelInfo
		*	The parameters of the label to begin.
		*/
		void doBeginDebugUtilsLabel( VkCommandBuffer commandBuffer
			, VkDebugUtilsLabelEXT const & labelInfo )const;
		/**
		*\brief
		*	Ends the command label.
		*/
		void doEndDebugUtilsLabel( VkCommandBuffer commandBuffer )const;
#endif
#if VK_EXT_debug_marker
		/**
		*\brief
		*	Begins a command buffer label.
		*\param[in] labelInfo
		*	The parameters of the label to begin.
		*/
		void doDebugMarkerBegin( VkCommandBuffer commandBuffer
			, VkDebugMarkerMarkerInfoEXT const & labelInfo )const;
		/**
		*\brief
		*	Ends the command label.
		*/
		void doDebugMarkerEnd( VkCommandBuffer commandBuffer )const;
#endif

		CRG_API void doRegisterObject( uint64_t object
			, uint32_t objectType
			, std::string const & name
			, std::string const & typeName );
		CRG_API void doRegisterObjectName( uint64_t object
			, uint32_t objectType
			, std::string const & name );
		CRG_API void doUnregisterObject( uint64_t object );

		/**
		*\brief
		*	Registers an object in a context, see GraphContext::stRegisterObject.
		*\remarks
		*	Expands to nothing when no debug extension is available.
		*\param[in] Cont
		*	The context.
		*\param[in] TypeName
		*	The object debug name.
		*\param[in] Object
		*	The object.
		*/
#	define crgRegisterObject( Cont, TypeName, Object )\
		crg::GraphContext::stRegisterObject( Cont, TypeName, Object )
		/**
		*\brief
		*	Unregisters an object from a context, see GraphContext::stUnregisterObject.
		*\remarks
		*	Expands to nothing when no debug extension is available.
		*\param[in] Cont
		*	The context.
		*\param[in] Object
		*	The object.
		*/
#	define crgUnregisterObject( Cont, Object )\
		crg::GraphContext::stUnregisterObject( Cont, Object )

		/**
		*\brief
		*	Sets the debug name of an object, see GraphContext::stRegisterObjectName.
		*\remarks
		*	Expands to nothing when no debug extension is available.
		*\param[in] Cont
		*	The context.
		*\param[in] TypeName
		*	The object debug name.
		*\param[in] Object
		*	The object.
		*/
#	define crgRegisterObjectName( Cont, TypeName, Object )\
		crg::GraphContext::stRegisterObjectName( Cont, TypeName, Object )
#else
#	define crgRegisterObject( Cont, TypeName, Object )
#	define crgUnregisterObject( Cont, Object )
#	define crgRegisterObjectName( Cont, TypeName, Object )
#endif
	};

	/**
	*\brief
	*	Checks a Vulkan result.
	*\remarks
	*	If the result is not VK_SUCCESS, logs an error and throws a crg::Exception, both using \p stepName as message.
	*\param[in] result
	*	The result to check.
	*\param[in] stepName
	*	The name of the checked step.
	*/
	CRG_API void checkVkResult( VkResult result, char const * const stepName );
	/**
	*\brief
	*	Checks a Vulkan result.
	*\remarks
	*	If the result is not VK_SUCCESS, logs an error and throws a crg::Exception, both using \p stepName as message.
	*\param[in] result
	*	The result to check.
	*\param[in] stepName
	*	The name of the checked step.
	*/
	CRG_API void checkVkResult( VkResult result, std::string const & stepName );
}
