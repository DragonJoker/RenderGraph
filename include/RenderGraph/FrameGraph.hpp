/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "Attachment.hpp"
#include "BufferData.hpp"
#include "BufferViewData.hpp"
#include "FramePassGroup.hpp"
#include "GraphNode.hpp"
#include "ImageData.hpp"
#include "ImageViewData.hpp"
#include "RecordContext.hpp"

#include <map>
#include <vector>

namespace crg
{
	/**
	*\brief
	*	The frame graph: the main entry point of the library.
	*\remarks
	*	It holds the resources declarations (buffers, images and their views) and the passes using them.
	*	Typical workflow:
	*	<ol>
	*	<li>Create a ResourceHandler, then a FrameGraph using it.</li>
	*	<li>Declare the resources through createBufferId(), createImageId() and createViewId()
	*	(views can be combined through mergeViews()).</li>
	*	<li>Create the passes through createPass() (or createPassGroup() to organise them in groups),
	*	giving them a RunnablePassCreator, then declare their attachments (sampled images, uniform/storage buffers,
	*	colour/depth targets, ...) on the returned FramePass.
	*	The dependencies between passes are deduced from these attachments.</li>
	*	<li>Optionally, declare the external input/output layouts (addInput(), addOutput())
	*	and the dependencies to other graphs (addDependency()).</li>
	*	<li>Call compile() with a GraphContext to build the nodes graph and get a RunnableGraph,
	*	which creates the Vulkan resources and the runnable passes.</li>
	*	<li>Each frame, call RunnableGraph::run() (which records the commands through RunnableGraph::record()
	*	and submits them to the given queue).</li>
	*	</ol>
	*/
	class FrameGraph
	{
		friend class RunnableGraph;

	public:
		/**
		*\name
		*	Construction/Destruction.
		*/
		/**@{*/
		FrameGraph( FrameGraph const & ) = delete;
		FrameGraph & operator=( FrameGraph const & ) = delete;
		FrameGraph & operator=( FrameGraph && )noexcept = delete;
		/**
		*\brief
		*	Move constructor.
		*/
		FrameGraph( FrameGraph && )noexcept = default;
		~FrameGraph()noexcept = default;
		/**
		*\brief
		*	Constructor.
		*\param[in] handler
		*	The resource handler, which owns the resources data and the Vulkan resources.
		*\param[in] name
		*	The graph name, also used as the name of the default passes group.
		*/
		CRG_API explicit FrameGraph( ResourceHandler & handler
			, std::string name = "FrameGraph" );
		/**@}*/
		/**
		*\name
		*	Resource creation.
		*/
		/**@{*/
		/**
		*\brief
		*	Creates a buffer ID, through the resource handler, and registers it in this graph.
		*\param[in] img
		*	The buffer data.
		*\return
		*	The created buffer ID.
		*/
		CRG_API BufferId createBufferId( BufferData const & img );
		/**
		*\brief
		*	Creates a buffer view ID, through the resource handler, and registers it in this graph.
		*\remarks
		*	If an identical view already exists in the handler, its ID is returned.
		*\param[in] view
		*	The buffer view data.
		*\return
		*	The buffer view ID.
		*/
		CRG_API BufferViewId createViewId( BufferViewData const & view );
		/**
		*\brief
		*	Creates an image ID, through the resource handler, and registers it in this graph.
		*\remarks
		*	The images registered in the graph are created when the graph is compiled.
		*\param[in] img
		*	The image data.
		*\return
		*	The created image ID.
		*/
		CRG_API ImageId createImageId( ImageData const & img );
		/**
		*\brief
		*	Creates an image view ID, through the resource handler, and registers it in this graph.
		*\remarks
		*	If an identical view already exists in the handler, its ID is returned.
		*	The image views registered in the graph are created when the graph is compiled.
		*\param[in] view
		*	The image view data.
		*\return
		*	The image view ID.
		*/
		CRG_API ImageViewId createViewId( ImageViewData const & view );
		/**@}*/
		/**
		*\name
		*	Views merging.
		*/
		/**@{*/
		/**
		*\brief
		*	Creates a view which represents the given views merging.
		*\remarks
		*	All the views must target the same image.
		*	The resulting view covers the union of the views subresource ranges,
		*	and its type is adapted (array, cube, cube array) to the resulting layers count.
		*	The source views are kept in the resulting view data.
		*\param[in] views
		*	The views to merge.
		*\param[in] mergeMipLevels
		*	\p true to merge the mip levels ranges, \p false to keep only one mip level (the lowest base one).
		*\param[in] mergeArrayLayers
		*	\p true to merge the array layers ranges, \p false to keep only one array layer (the lowest base one).
		*\return
		*	The merged view ID.
		*/
		CRG_API ImageViewId mergeViews( ImageViewIdArray const & views
			, bool mergeMipLevels = true
			, bool mergeArrayLayers = true );
		/**
		*\brief
		*	Creates a view which represents the given views merging.
		*\remarks
		*	All the views must target the same buffer.
		*	The resulting view covers the union of the views ranges.
		*	The source views are kept in the resulting view data.
		*\param[in] views
		*	The views to merge.
		*\return
		*	The merged view ID.
		*/
		CRG_API BufferViewId mergeViews( BufferViewIdArray const & views );
		/**@}*/
		/**
		*\name
		*	Attachments merging.
		*/
		/**@{*/
		/**
		*\brief
		*	Creates an attachment which represents the given attachments merging.
		*\remarks
		*	All attachments must be of the same kind (all images or all buffers),
		*	and have the same views count (one per pass index); an exception is thrown otherwise.
		*	For each pass index, the attachments views are merged using mergeViews().
		*	The result is cached: merging the same attachments again returns the same attachment.
		*\param[in] attachments
		*	The attachments to merge.
		*\param[in] mergeMipLevels
		*	For image attachments, \p true to merge the mip levels ranges.
		*\param[in] mergeArrayLayers
		*	For image attachments, \p true to merge the array layers ranges.
		*\return
		*	The merged attachment, the single attachment if only one was given, \p nullptr if none was given.
		*/
		CRG_API Attachment const * mergeAttachments( AttachmentArray const & attachments
			, bool mergeMipLevels = true
			, bool mergeArrayLayers = true );
		/**@}*/
		/**
		*\name
		*	Passes and groups.
		*/
		/**@{*/
		/**
		*\brief
		*	Creates a pass in the default group of the graph.
		*\param[in] name
		*	The pass name, must be unique in the group.
		*\param[in] runnableCreator
		*	The function used to create the RunnablePass, when the graph is compiled.
		*\return
		*	The created pass, on which attachments can be declared.
		*/
		CRG_API FramePass & createPass( std::string const & name
			, RunnablePassCreator runnableCreator );
		/**
		*\brief
		*	Creates (or retrieves, if it already exists) a passes group in the default group of the graph.
		*\param[in] name
		*	The group name.
		*\return
		*	The passes group.
		*/
		CRG_API FramePassGroup & createPassGroup( std::string const & name );
		/**@}*/
		/**
		*\name
		*	Compilation.
		*/
		/**@{*/
		/**
		*\brief
		*	Compiles the graph.
		*\remarks
		*	Builds the nodes graph from the passes attachments, then creates the RunnableGraph,
		*	which creates the graph's images and views, and the runnable passes.
		*	Throws an Exception if no pass has been registered.
		*	Uses GraphContext::maxFramesInFlight as the maximum number of frames in flight.
		*\param[in] context
		*	The context used to create the Vulkan objects.
		*\return
		*	The runnable graph.
		*/
		CRG_API RunnableGraphPtr compile( GraphContext & context );
		/**
		*\brief
		*	Compiles the graph.
		*\details
		*	Same as compile( GraphContext & ), but overrides GraphContext::maxFramesInFlight for this graph.
		*\param[in] context
		*	The context used to create the Vulkan objects.
		*\param[in] maxFramesInFlight
		*	The maximum number of frames the runnable graph can have in flight (clamped to at least 1).
		*\return
		*	The runnable graph.
		*/
		CRG_API RunnableGraphPtr compile( GraphContext & context
			, uint32_t maxFramesInFlight );
		/**@}*/
		/**
		*\name
		*	Dependencies.
		*/
		/**@{*/
		/**
		*\brief
		*	Adds a dependency to another graph.
		*\remarks
		*	When this graph is recorded, the final states of the given graph are used as its initial states.
		*\param[in] pgraph
		*	The graph this graph depends on.
		*/
		void addDependency( FrameGraph const & pgraph )
		{
			m_depends.push_back( &pgraph );
		}
		/**@}*/
		/**
		*\name
		*	Getters.
		*/
		/**@{*/
		/**
		*\brief
		*	Retrieves the layout state of an image subresource range, at the end of the last recording of this graph.
		*\param[in] image
		*	The image.
		*\param[in] viewType
		*	The view type used to interpret the range.
		*\param[in] range
		*	The subresource range.
		*\return
		*	The layout state (with an undefined layout if not found).
		*/
		CRG_API LayoutState getFinalLayoutState( ImageId image
			, ImageViewType viewType
			, ImageSubresourceRange const & range )const;
		/**
		*\brief
		*	Retrieves the layout state of an image view, at the end of the last recording of this graph.
		*\param[in] view
		*	The image view.
		*\param[in] passIndex
		*	For a merged view, the index of the source view to use.
		*\return
		*	The layout state (with an undefined layout if not found).
		*/
		CRG_API LayoutState getFinalLayoutState( ImageViewId view
			, uint32_t passIndex = 0u )const;
		/**
		*\brief
		*	Retrieves the access state of a buffer range, at the end of the last recording of this graph.
		*\param[in] buffer
		*	The buffer.
		*\param[in] range
		*	The subresource range.
		*\return
		*	The access state.
		*/
		CRG_API AccessState const & getFinalAccessState( BufferId buffer
			, BufferSubresourceRange const & range )const;
		/**
		*\brief
		*	Retrieves the access state of a buffer view, at the end of the last recording of this graph.
		*\param[in] view
		*	The buffer view.
		*\param[in] passIndex
		*	For a merged view, the index of the source view to use.
		*\return
		*	The access state.
		*/
		CRG_API AccessState const & getFinalAccessState( BufferViewId view
			, uint32_t passIndex = 0u )const;
		/**
		*\brief
		*	Registers the layout state an external image subresource range is in, when entering the graph.
		*\param[in] image
		*	The image.
		*\param[in] viewType
		*	The view type used to interpret the range.
		*\param[in] range
		*	The subresource range.
		*\param[in] outputLayout
		*	The layout state.
		*/
		CRG_API void addInput( ImageId image
			, ImageViewType viewType
			, ImageSubresourceRange const & range
			, LayoutState const & outputLayout );
		/**
		*\brief
		*	Registers the layout state an external image view is in, when entering the graph.
		*\param[in] view
		*	The image view.
		*\param[in] outputLayout
		*	The layout state.
		*/
		CRG_API void addInput( ImageViewId view
			, LayoutState const & outputLayout );
		/**
		*\brief
		*	Retrieves the input layout state of an image subresource range, as registered through addInput().
		*\param[in] image
		*	The image.
		*\param[in] viewType
		*	The view type used to interpret the range.
		*\param[in] range
		*	The subresource range.
		*\return
		*	The layout state (with an undefined layout if not registered).
		*/
		CRG_API LayoutState getInputLayoutState( ImageId image
			, ImageViewType viewType
			, ImageSubresourceRange const & range )const;
		/**
		*\brief
		*	Retrieves the input layout state of an image view, as registered through addInput().
		*\param[in] view
		*	The image view.
		*\return
		*	The layout state (with an undefined layout if not registered).
		*/
		CRG_API LayoutState getInputLayoutState( ImageViewId view )const;
		/**
		*\brief
		*	Registers the layout state an image subresource range must be in, when exiting the graph.
		*\param[in] image
		*	The image.
		*\param[in] viewType
		*	The view type used to interpret the range.
		*\param[in] range
		*	The subresource range.
		*\param[in] outputLayout
		*	The layout state.
		*/
		CRG_API void addOutput( ImageId image
			, ImageViewType viewType
			, ImageSubresourceRange const & range
			, LayoutState const & outputLayout );
		/**
		*\brief
		*	Registers the layout state an image view must be in, when exiting the graph.
		*\param[in] view
		*	The image view.
		*\param[in] outputLayout
		*	The layout state.
		*/
		CRG_API void addOutput( ImageViewId view
			, LayoutState const & outputLayout );
		/**
		*\brief
		*	Retrieves the output layout state of an image subresource range, as registered through addOutput().
		*\param[in] image
		*	The image.
		*\param[in] viewType
		*	The view type used to interpret the range.
		*\param[in] range
		*	The subresource range.
		*\return
		*	The layout state (with an undefined layout if not registered).
		*/
		CRG_API LayoutState getOutputLayoutState( ImageId image
			, ImageViewType viewType
			, ImageSubresourceRange const & range )const;
		/**
		*\brief
		*	Retrieves the output layout state of an image view, as registered through addOutput().
		*\param[in] view
		*	The image view.
		*\return
		*	The layout state (with an undefined layout if not registered).
		*/
		CRG_API LayoutState getOutputLayoutState( ImageViewId view )const;
		/**
		*\return
		*	All the output layout states, as registered through addOutput().
		*/
		CRG_API LayerLayoutStatesMap const & getOutputLayoutStates()const;
		/**
		*\return
		*	The resource handler.
		*/
		ResourceHandler & getHandler()noexcept
		{
			return m_handler;
		}
		/**
		*\return
		*	The graph name.
		*/
		std::string const & getName()const noexcept
		{
			return m_name;
		}
		/**
		*\return
		*	The graphs this graph depends on.
		*/
		FrameGraphArray const & getDependencies()const noexcept
		{
			return m_depends;
		}
		/**
		*\return
		*	The resources states at the end of the last recording of this graph.
		*/
		RecordContext const & getFinalStates()const noexcept
		{
			return m_finalState;
		}
		/**
		*\return
		*	The default (root) passes group.
		*/
		FramePassGroup & getDefaultGroup()const noexcept
		{
			return *m_defaultGroup;
		}
		/**@}*/

	private:
		void registerFinalState( RecordContext const & context );

	private:
		ResourceHandler & m_handler;
		std::string m_name;
		FramePassGroupPtr m_defaultGroup;
		std::set< BufferId > m_buffers;
		std::set< BufferViewId > m_bufferViews;
		std::set< ImageId > m_images;
		std::set< ImageViewId > m_imageViews;
		std::map< std::string, ImageViewId, std::less<> > m_attachViews;
		RecordContext m_finalState;
		FrameGraphArray m_depends;
		LayerLayoutStatesHandler m_inputs;
		LayerLayoutStatesHandler m_outputs;
		std::unordered_map< size_t, AttachmentPtr > m_mergedAttachments;
	};
}
