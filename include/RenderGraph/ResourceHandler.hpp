/*
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/BufferData.hpp"
#include "RenderGraph/ImageData.hpp"

#pragma warning( push )
#pragma warning( disable: 4365 )
#pragma warning( disable: 5262 )
#include <mutex>
#pragma warning( pop )
#include <unordered_map>
#include <unordered_set>

namespace crg
{
	/**
	*\brief
	*	A sampler created by the ResourceHandler.
	*/
	struct Sampler
	{
		/**
		*\brief
		*	The Vulkan sampler.
		*/
		VkSampler sampler;
		/**
		*\brief
		*	The sampler debug name.
		*/
		std::string name;
	};
	/**
	*\brief
	*	A Vulkan buffer, possibly paged.
	*\remarks
	*	A paged buffer is made of several Vulkan buffers (pages), each one of BufferData::info.size bytes,
	*	up to BufferData::maxPages pages.
	*	Pages are allocated on demand: resize() registers the needed size, update() allocates the missing pages.
	*/
	class Buffer
	{
		friend class ResourceHandler;

	public:
		Buffer( Buffer const & ) = delete;
		Buffer( Buffer && )noexcept = delete;
		Buffer & operator=( Buffer const & ) = delete;
		Buffer & operator=( Buffer && )noexcept = delete;
		~Buffer()noexcept = default;
		/**
		*\brief
		*	Constructor.
		*\param[in] handler
		*	The resource handler, used to allocate the next pages.
		*\param[in] context
		*	The context used to allocate the next pages.
		*\param[in] bufferId
		*	The buffer ID.
		*\param[in] firstPage
		*	The first page of the buffer.
		*/
		CRG_API Buffer( ResourceHandler & handler
			, GraphContext & context
			, BufferId bufferId
			, BufferMemory firstPage )noexcept;
		/**
		*\return
		*	The size of one page.
		*/
		CRG_API DeviceSize getPageSize()const noexcept;
		/**
		*\return
		*	The maximum size of the buffer (maximum pages count times the page size).
		*/
		CRG_API DeviceSize getMaxSize()const noexcept;
		/**
		*\return
		*	The currently allocated size of the buffer.
		*/
		CRG_API DeviceSize getAllocatedSize()const noexcept;
		/**
		*\return
		*	The currently allocated pages count.
		*/
		CRG_API uint32_t getAllocatedPageCount()const noexcept;
		/**
		*\return
		*	The maximum pages count.
		*/
		CRG_API uint32_t getMaxPageCount()const noexcept;
		/**
		*\brief
		*	Registers the needed size for the buffer.
		*\remarks
		*	The needed size never shrinks, and is clamped to the maximum size (an error is logged if it exceeds it).
		*	The pages are actually allocated by update().
		*\param[in] newSize
		*	The needed size.
		*/
		CRG_API void resize( DeviceSize newSize );
		/**
		*\brief
		*	Allocates pages until the allocated size covers the needed size.
		*/
		CRG_API void update();
		/**
		*\param[in] pageIndex
		*	The page index.
		*\return
		*	The Vulkan buffer for the given page.
		*/
		VkBuffer getBuffer( uint32_t pageIndex = 0u )const noexcept
		{
			return m_pages[pageIndex].buffer;
		}
		/**
		*\param[in] pageIndex
		*	The page index.
		*\return
		*	The buffer and memory for the given page.
		*/
		BufferMemory getPage( uint32_t pageIndex = 0u )const noexcept
		{
			return m_pages[pageIndex];
		}
		/**
		*\return
		*	The buffer ID.
		*/
		BufferId getBufferId()const noexcept
		{
			return m_bufferId;
		}

	private:
		friend bool operator==( Buffer const & lhs, Buffer const & rhs ) = default;

	private:
		ResourceHandler * m_handler{};
		GraphContext * m_context{};
		BufferId m_bufferId{};
		std::vector< BufferMemory > m_pages;
		DeviceSize m_neededSize{};
	};
	/**
	*\brief
	*	A Vulkan image, with its memory.
	*/
	class Image
	{
	public:
		Image( Image const & ) = delete;
		Image( Image && )noexcept = delete;
		Image & operator=( Image const & ) = delete;
		Image & operator=( Image && )noexcept = delete;
		~Image()noexcept = default;
		/**
		*\brief
		*	Constructor.
		*\param[in] handler
		*	The resource handler.
		*\param[in] context
		*	The context the image has been created with.
		*\param[in] imageId
		*	The image ID.
		*\param[in] imageMemory
		*	The Vulkan image and its memory.
		*/
		CRG_API Image( ResourceHandler & handler
			, GraphContext & context
			, ImageId imageId
			, ImageMemory imageMemory );
		/**
		*\return
		*	The Vulkan image.
		*/
		VkImage getImage()const noexcept
		{
			return m_imageMemory.image;
		}
		/**
		*\return
		*	The image memory.
		*/
		VkDeviceMemory getMemory()const noexcept
		{
			return m_imageMemory.memory;
		}
		/**
		*\return
		*	The image ID.
		*/
		ImageId getImageId()const noexcept
		{
			return m_imageId;
		}

	private:
		friend bool operator==( Image const & lhs, Image const & rhs ) = default;

	private:
		ResourceHandler * m_handler{};
		GraphContext * m_context{};
		ImageId m_imageId{};
		ImageMemory m_imageMemory{};
	};
	/**
	*\brief
	*	Owns the resources data (IDs) and the Vulkan resources (buffers, images, views, samplers, vertex buffers).
	*\remarks
	*	IDs and resources creation and destruction are protected by mutexes.
	*	Vulkan resources are created once per ID, and must be destroyed explicitly
	*	(usually through a ContextResourcesCache); remaining resources are reported as leaked at destruction.
	*/
	class ResourceHandler
	{
	private:
		friend class Buffer;

		template< typename DataT >
		using IdDataOwnerCont = std::map< Id< DataT >, std::unique_ptr< DataT > >;
		/**
		*\brief
		*	Orders the view IDs by the content of their data, to quickly find the ID of a view from its data.
		*\remarks
		*	Uses the same members as the equality operators of the view data.
		*/
		struct ViewDataLess
		{
			using is_transparent = void;

			CRG_API bool operator()( BufferViewData const & lhs, BufferViewData const & rhs )const noexcept;
			CRG_API bool operator()( ImageViewData const & lhs, ImageViewData const & rhs )const noexcept;

			template< typename DataT >
			bool operator()( Id< DataT > const & lhs, Id< DataT > const & rhs )const noexcept
			{
				return ( *this )( *lhs.data, *rhs.data );
			}

			template< typename DataT >
			bool operator()( Id< DataT > const & lhs, DataT const & rhs )const noexcept
			{
				return ( *this )( *lhs.data, rhs );
			}

			template< typename DataT >
			bool operator()( DataT const & lhs, Id< DataT > const & rhs )const noexcept
			{
				return ( *this )( lhs, *rhs.data );
			}
		};

		template< typename DataT >
		using ViewIdDataOwnerCont = std::map< Id< DataT >, std::unique_ptr< DataT >, ViewDataLess >;

		using BufferIdDataOwnerCont = IdDataOwnerCont< BufferData >;
		using BufferViewIdDataOwnerCont = ViewIdDataOwnerCont< BufferViewData >;
		using BufferPtr = std::unique_ptr< Buffer >;
		using BufferMap = std::map< BufferId, BufferPtr >;
		using BufferViewMap = std::map< BufferViewId, VkBufferView >;

		using ImageIdDataOwnerCont = IdDataOwnerCont< ImageData >;
		using ImageViewIdDataOwnerCont = ViewIdDataOwnerCont< ImageViewData >;
		using ImagePtr = std::unique_ptr< Image >;
		using ImageMap = std::map< ImageId, ImagePtr >;
		using ImageViewMap = std::map< ImageViewId, VkImageView >;
		/**
		*\brief
		*	The result of a resource creation.
		*/
		template< typename ValueT >
		struct CreatedT
		{
			/**
			*\brief
			*	\p true if the resource has been created by this call, \p false if it already existed.
			*/
			bool created{};
			/**
			*\brief
			*	The resource.
			*/
			ValueT * resource{};
		};
		/**
		*\brief
		*	The result of a view creation.
		*/
		template< typename ValueT >
		struct CreatedViewT
		{
			/**
			*\brief
			*	\p true if the view has been created by this call, \p false if it already existed.
			*/
			bool created{};
			/**
			*\brief
			*	The view.
			*/
			ValueT view{};
		};

	public:
		ResourceHandler( ResourceHandler const & ) = delete;
		ResourceHandler( ResourceHandler && )noexcept = delete;
		ResourceHandler & operator=( ResourceHandler const & ) = delete;
		ResourceHandler & operator=( ResourceHandler && )noexcept = delete;
		ResourceHandler() = default;
		/**
		*\brief
		*	Destructor, logs an error for each Vulkan resource that hasn't been destroyed.
		*/
		CRG_API ~ResourceHandler()noexcept;
		/**
		*\brief
		*	Creates a buffer ID.
		*\remarks
		*	Throws an Exception if the buffer data has no page (maxPages is 0).
		*\param[in] img
		*	The buffer data.
		*\return
		*	The created buffer ID.
		*/
		CRG_API BufferId createBufferId( BufferData const & img );
		/**
		*\brief
		*	Creates a buffer view ID.
		*\param[in] view
		*	The buffer view data.
		*\return
		*	The buffer view ID (the existing one, if an identical view has already been created).
		*/
		CRG_API BufferViewId createViewId( BufferViewData const & view );
		/**
		*\brief
		*	Creates an image ID.
		*\param[in] img
		*	The image data.
		*\return
		*	The created image ID.
		*/
		CRG_API ImageId createImageId( ImageData const & img );
		/**
		*\brief
		*	Creates an image view ID.
		*\param[in] view
		*	The image view data.
		*\return
		*	The image view ID (the existing one, if an identical view has already been created).
		*/
		CRG_API ImageViewId createViewId( ImageViewData const & view );
		/**
		*\brief
		*	Creates the Vulkan buffer (its first page) for the given ID, if it doesn't exist yet.
		*\param[in] context
		*	The context used to create the buffer.
		*\param[in] bufferId
		*	The buffer ID.
		*\return
		*	The buffer, and whether it has been created by this call.
		*/
		CRG_API CreatedT< Buffer > createBuffer( GraphContext & context
			, BufferId bufferId );
		/**
		*\brief
		*	Creates the Vulkan buffer view for the given ID, if it doesn't exist yet.
		*\remarks
		*	Views on paged buffers are not supported (an error is logged and a null view is returned).
		*\param[in] context
		*	The context used to create the view.
		*\param[in] viewId
		*	The buffer view ID.
		*\return
		*	The view, and whether it has been created by this call.
		*/
		CRG_API CreatedViewT< VkBufferView > createBufferView( GraphContext & context
			, BufferViewId viewId );
		/**
		*\brief
		*	Creates the Vulkan image for the given ID, if it doesn't exist yet.
		*\param[in] context
		*	The context used to create the image.
		*\param[in] imageId
		*	The image ID.
		*\return
		*	The image, and whether it has been created by this call.
		*/
		CRG_API CreatedT< Image > createImage( GraphContext & context
			, ImageId imageId );
		/**
		*\brief
		*	Creates the Vulkan image view for the given ID, if it doesn't exist yet.
		*\param[in] context
		*	The context used to create the view.
		*\param[in] viewId
		*	The image view ID.
		*\return
		*	The view, and whether it has been created by this call.
		*/
		CRG_API CreatedViewT< VkImageView > createImageView( GraphContext & context
			, ImageViewId viewId );
		/**
		*\brief
		*	Creates a Vulkan sampler.
		*\param[in] context
		*	The context used to create the sampler.
		*\param[in] suffix
		*	The suffix of the sampler debug name.
		*\param[in] samplerDesc
		*	The sampler description.
		*\return
		*	The created sampler.
		*/
		CRG_API VkSampler createSampler( GraphContext & context
			, std::string const & suffix
			, SamplerDesc const & samplerDesc );
		/**
		*\brief
		*	Creates a vertex buffer holding a single triangle covering the whole screen.
		*\param[in] context
		*	The context used to create the buffer.
		*\param[in] suffix
		*	The suffix of the buffer debug name.
		*\param[in] texCoords
		*	\p true to include texture coordinates in the vertices.
		*\param[in] config
		*	The texture coordinates configuration.
		*\return
		*	The created vertex buffer.
		*/
		CRG_API VertexBuffer const * createQuadTriVertexBuffer( GraphContext & context
			, std::string const & suffix
			, bool texCoords
			, Texcoord const & config );
		/**
		*\brief
		*	Destroys the Vulkan buffer (all its pages) for the given ID.
		*\param[in] context
		*	The context used to destroy the buffer.
		*\param[in] bufferId
		*	The buffer ID.
		*/
		CRG_API void destroyBuffer( GraphContext & context
			, BufferId bufferId );
		/**
		*\brief
		*	Destroys the Vulkan buffer view for the given ID.
		*\param[in] context
		*	The context used to destroy the view.
		*\param[in] viewId
		*	The buffer view ID.
		*/
		CRG_API void destroyBufferView( GraphContext & context
			, BufferViewId viewId );
		/**
		*\brief
		*	Destroys the Vulkan image for the given ID.
		*\param[in] context
		*	The context used to destroy the image.
		*\param[in] imageId
		*	The image ID.
		*/
		CRG_API void destroyImage( GraphContext & context
			, ImageId imageId );
		/**
		*\brief
		*	Destroys the Vulkan image view for the given ID.
		*\param[in] context
		*	The context used to destroy the view.
		*\param[in] viewId
		*	The image view ID.
		*/
		CRG_API void destroyImageView( GraphContext & context
			, ImageViewId viewId );
		/**
		*\brief
		*	Destroys the given sampler.
		*\param[in] context
		*	The context used to destroy the sampler.
		*\param[in] sampler
		*	The sampler.
		*/
		CRG_API void destroySampler( GraphContext & context
			, VkSampler sampler );
		/**
		*\brief
		*	Destroys the given vertex buffer.
		*\param[in] context
		*	The context used to destroy the buffer.
		*\param[in] buffer
		*	The vertex buffer.
		*/
		CRG_API void destroyVertexBuffer( GraphContext & context
			, VertexBuffer const * buffer );
		/**
		*\return
		*	The buffers having more than one possible page.
		*/
		std::vector< Buffer * > const & getPagedBuffers()const noexcept
		{
			return m_pagedBuffers;
		}

	private:
		BufferMemory createBufferMemory( GraphContext & context, BufferId bufferId );
		ImageMemory createImageMemory( GraphContext & context, ImageId imageId );

		mutable std::mutex m_buffersMutex;
		BufferIdDataOwnerCont m_bufferIds;
		mutable std::mutex m_bufferViewsMutex;
		BufferViewIdDataOwnerCont m_bufferViewIds;
		BufferMap m_buffers;
		BufferViewMap m_bufferViews;
		mutable std::mutex m_imagesMutex;
		ImageIdDataOwnerCont m_imageIds;
		mutable std::mutex m_imageViewsMutex;
		ImageViewIdDataOwnerCont m_imageViewIds;
		ImageMap m_images;
		ImageViewMap m_imageViews;
		std::mutex m_samplersMutex;
		std::unordered_map< VkSampler, Sampler > m_samplers;
		std::mutex m_vertexBuffersMutex;
		std::unordered_set< VertexBufferPtr > m_vertexBuffers;
		std::vector< Buffer * > m_pagedBuffers;
	};
	/**
	*\brief
	*	Caches the resources created, through a ResourceHandler, for a single GraphContext.
	*\remarks
	*	Samplers and vertex buffers are shared when their description matches.
	*	All the resources created through this cache are destroyed with it.
	*/
	class ContextResourcesCache
	{
		friend class Buffer;

	public:
		ContextResourcesCache( ContextResourcesCache const & ) = delete;
		ContextResourcesCache & operator=( ContextResourcesCache const & ) = delete;
		ContextResourcesCache( ContextResourcesCache && )noexcept = delete;
		ContextResourcesCache & operator=( ContextResourcesCache && )noexcept = delete;
		/**
		*\brief
		*	Constructor.
		*\param[in] handler
		*	The resource handler.
		*\param[in] context
		*	The context used to create the resources.
		*/
		CRG_API ContextResourcesCache( ResourceHandler & handler
			, GraphContext & context );
		/**
		*\brief
		*	Destructor, destroys the resources created through this cache.
		*/
		CRG_API ~ContextResourcesCache()noexcept;
		/**
		*\brief
		*	Creates (or retrieves) the Vulkan buffer for given ID.
		*\param[in] bufferId
		*	The buffer ID.
		*\return
		*	The buffer.
		*/
		CRG_API Buffer & createBuffer( BufferId const & bufferId );
		/**
		*\brief
		*	Creates (or retrieves) the Vulkan buffer view for given ID.
		*\param[in] viewId
		*	The buffer view ID.
		*\return
		*	The buffer view.
		*/
		CRG_API VkBufferView createBufferView( BufferViewId const & viewId );
		/**
		*\brief
		*	Destroys the given buffer, if it has been created through this cache.
		*\param[in] buffer
		*	The buffer.
		*\return
		*	\p true if the buffer has been destroyed.
		*/
		CRG_API bool destroyBuffer( Buffer const & buffer );
		/**
		*\brief
		*	Destroys the buffer for given ID, if it has been created through this cache.
		*\param[in] bufferId
		*	The buffer ID.
		*\return
		*	\p true if the buffer has been destroyed.
		*/
		CRG_API bool destroyBuffer( BufferId const & bufferId );
		/**
		*\brief
		*	Destroys the buffer view for given ID, if it has been created through this cache.
		*\param[in] viewId
		*	The buffer view ID.
		*\return
		*	\p true if the buffer view has been destroyed.
		*/
		CRG_API bool destroyBufferView( BufferViewId const & viewId );
		/**
		*\brief
		*	Creates (or retrieves) the Vulkan image for given ID.
		*\param[in] imageId
		*	The image ID.
		*\return
		*	The image.
		*/
		CRG_API Image & createImage( ImageId const & imageId );
		/**
		*\brief
		*	Creates (or retrieves) the Vulkan image view for given ID.
		*\param[in] viewId
		*	The image view ID.
		*\return
		*	The image view.
		*/
		CRG_API VkImageView createImageView( ImageViewId const & viewId );
		/**
		*\brief
		*	Destroys the given image, if it has been created through this cache.
		*\param[in] image
		*	The image.
		*\return
		*	\p true if the image has been destroyed.
		*/
		CRG_API bool destroyImage( Image const & image );
		/**
		*\brief
		*	Destroys the image for given ID, if it has been created through this cache.
		*\param[in] imageId
		*	The image ID.
		*\return
		*	\p true if the image has been destroyed.
		*/
		CRG_API bool destroyImage( ImageId const & imageId );
		/**
		*\brief
		*	Destroys the image view for given ID, if it has been created through this cache.
		*\param[in] viewId
		*	The image view ID.
		*\return
		*	\p true if the image view has been destroyed.
		*/
		CRG_API bool destroyImageView( ImageViewId const & viewId );
		/**
		*\brief
		*	Creates (or retrieves) a sampler matching the given description.
		*\param[in] samplerDesc
		*	The sampler description.
		*\return
		*	The sampler.
		*/
		CRG_API VkSampler createSampler( SamplerDesc const & samplerDesc );
		/**
		*\brief
		*	Creates (or retrieves) a vertex buffer holding a single triangle covering the whole screen.
		*\param[in] texCoords
		*	\p true to include texture coordinates in the vertices.
		*\param[in] config
		*	The texture coordinates configuration.
		*\return
		*	The vertex buffer.
		*/
		CRG_API VertexBuffer const & createQuadTriVertexBuffer( bool texCoords
			, Texcoord const & config );
		/**
		*\return
		*	The graph context, to access its Vulkan functions.
		*/
		GraphContext * operator->()const noexcept
		{
			return &m_context;
		}
		/**
		*\return
		*	The graph context.
		*/
		GraphContext & getContext()const noexcept
		{
			return m_context;
		}
		/**
		*\return
		*	The resource handler.
		*/
		ResourceHandler & getHandler()const
		{
			return m_handler;
		}

	private:
		using BufferIdMap = std::map< BufferId, Buffer * >;
		using VkBufferViewIdMap = std::map< BufferViewId, VkBufferView >;
		using ImageIdMap = std::map< ImageId, Image * >;
		using VkImageViewIdMap = std::map< ImageViewId, VkImageView >;

		ResourceHandler & m_handler;
		GraphContext & m_context;
		BufferIdMap m_buffers;
		VkBufferViewIdMap m_bufferViews;
		ImageIdMap m_images;
		VkImageViewIdMap m_imageViews;
		std::unordered_map< size_t, VkSampler > m_samplers;
		std::unordered_map< size_t, VertexBuffer const * > m_vertexBuffers;
	};
	/**
	*\brief
	*	Holds one ContextResourcesCache per GraphContext.
	*/
	class ResourcesCache
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] handler
		*	The resource handler.
		*/
		CRG_API explicit ResourcesCache( ResourceHandler & handler );
		/**
		*\brief
		*	Destroys the cache for the given context, and thus the resources created through it.
		*\param[in] context
		*	The context.
		*/
		CRG_API void destroyContext( GraphContext & context );
		/**
		*\brief
		*	Creates (or retrieves) the Vulkan buffer for given ID, in the given context's cache.
		*\param[in] context
		*	The context.
		*\param[in] bufferId
		*	The buffer ID.
		*\return
		*	The buffer.
		*/
		CRG_API Buffer & createBuffer( GraphContext & context
			, BufferId const & bufferId );
		/**
		*\brief
		*	Creates (or retrieves) the Vulkan buffer view for given ID, in the given context's cache.
		*\param[in] context
		*	The context.
		*\param[in] viewId
		*	The buffer view ID.
		*\return
		*	The buffer view.
		*/
		CRG_API VkBufferView createBufferView( GraphContext & context
			, BufferViewId const & viewId );
		/**
		*\brief
		*	Destroys the buffer for given ID, from the first context cache that created it.
		*\param[in] bufferId
		*	The buffer ID.
		*\return
		*	\p true if the buffer has been destroyed.
		*/
		CRG_API bool destroyBuffer( BufferId const & bufferId );
		/**
		*\brief
		*	Destroys the buffer view for given ID, from the first context cache that created it.
		*\param[in] viewId
		*	The buffer view ID.
		*\return
		*	\p true if the buffer view has been destroyed.
		*/
		CRG_API bool destroyBufferView( BufferViewId const & viewId );
		/**
		*\brief
		*	Destroys the buffer for given ID, from the given context's cache.
		*\param[in] context
		*	The context.
		*\param[in] bufferId
		*	The buffer ID.
		*\return
		*	\p true if the buffer has been destroyed.
		*/
		CRG_API bool destroyBuffer( GraphContext & context
			, BufferId const & bufferId );
		/**
		*\brief
		*	Destroys the buffer view for given ID, from the given context's cache.
		*\param[in] context
		*	The context.
		*\param[in] viewId
		*	The buffer view ID.
		*\return
		*	\p true if the buffer view has been destroyed.
		*/
		CRG_API bool destroyBufferView( GraphContext & context
			, BufferViewId const & viewId );
		/**
		*\brief
		*	Creates (or retrieves) the Vulkan image for given ID, in the given context's cache.
		*\param[in] context
		*	The context.
		*\param[in] imageId
		*	The image ID.
		*\return
		*	The image.
		*/
		CRG_API Image & createImage( GraphContext & context
			, ImageId const & imageId );
		/**
		*\brief
		*	Creates (or retrieves) the Vulkan image view for given ID, in the given context's cache.
		*\param[in] context
		*	The context.
		*\param[in] viewId
		*	The image view ID.
		*\return
		*	The image view.
		*/
		CRG_API VkImageView createImageView( GraphContext & context
			, ImageViewId const & viewId );
		/**
		*\brief
		*	Destroys the image for given ID, from the first context cache that created it.
		*\param[in] imageId
		*	The image ID.
		*\return
		*	\p true if the image has been destroyed.
		*/
		CRG_API bool destroyImage( ImageId const & imageId );
		/**
		*\brief
		*	Destroys the image view for given ID, from the first context cache that created it.
		*\param[in] viewId
		*	The image view ID.
		*\return
		*	\p true if the image view has been destroyed.
		*/
		CRG_API bool destroyImageView( ImageViewId const & viewId );
		/**
		*\brief
		*	Destroys the image for given ID, from the given context's cache.
		*\param[in] context
		*	The context.
		*\param[in] imageId
		*	The image ID.
		*\return
		*	\p true if the image has been destroyed.
		*/
		CRG_API bool destroyImage( GraphContext & context
			, ImageId const & imageId );
		/**
		*\brief
		*	Destroys the image view for given ID, from the given context's cache.
		*\param[in] context
		*	The context.
		*\param[in] viewId
		*	The image view ID.
		*\return
		*	\p true if the image view has been destroyed.
		*/
		CRG_API bool destroyImageView( GraphContext & context
			, ImageViewId const & viewId );
		/**
		*\brief
		*	Creates (or retrieves) a sampler matching the given description, in the given context's cache.
		*\param[in] context
		*	The context.
		*\param[in] samplerDesc
		*	The sampler description.
		*\return
		*	The sampler.
		*/
		CRG_API VkSampler createSampler( GraphContext & context
			, SamplerDesc const & samplerDesc );
		/**
		*\brief
		*	Creates (or retrieves) a vertex buffer holding a single triangle covering the whole screen,
		*	in the given context's cache.
		*\param[in] context
		*	The context.
		*\param[in] texCoords
		*	\p true to include texture coordinates in the vertices.
		*\param[in] config
		*	The texture coordinates configuration.
		*\return
		*	The vertex buffer.
		*/
		CRG_API VertexBuffer const & createQuadTriVertexBuffer( GraphContext & context
			, bool texCoords
			, Texcoord const & config );
		/**
		*\brief
		*	Retrieves the cache for the given context, creating it if needed.
		*\param[in] context
		*	The context.
		*\return
		*	The context's cache.
		*/
		CRG_API ContextResourcesCache & getContextCache( GraphContext & context );
		/**
		*\return
		*	The resource handler.
		*/
		ResourceHandler & getHandler()const
		{
			return m_handler;
		}

	private:
		using ContextCacheMap = std::unordered_map< GraphContext *, ContextResourcesCache >;

		ResourceHandler & m_handler;
		ContextCacheMap m_caches;
	};
}
