/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/FramePass.hpp"

#include <unordered_set>

namespace crg
{
	/**
	*\brief
	*	A group of passes, used to organise the passes of a FrameGraph hierarchically.
	*\remarks
	*	A group can contain passes and other groups.
	*	The graph's default group is the root of the hierarchy.
	*/
	struct FramePassGroup
	{
		friend class FrameGraph;
		/**
		*\brief
		*	Passkey restricting the construction of groups to FrameGraph and FramePassGroup.
		*/
		class Token
		{
			friend class FrameGraph;
			friend struct FramePassGroup;

		private:
			Token() noexcept = default;
		};
		/**
		*\name
		*	Construction.
		*/
		/**@{*/
		/**
		*\brief
		*	Creates a root group.
		*\param[in] graph
		*	The frame graph containing the group.
		*\param[in] id
		*	The group ID.
		*\param[in] name
		*	The group name.
		*\param[in] token
		*	The passkey.
		*/
		CRG_API FramePassGroup( FrameGraph & graph
			, uint32_t id
			, std::string const & name
			, Token token );
		/**
		*\brief
		*	Creates a child group.
		*\param[in] parent
		*	The parent group.
		*\param[in] id
		*	The group ID.
		*\param[in] name
		*	The group name.
		*\param[in] token
		*	The passkey.
		*/
		CRG_API FramePassGroup( FramePassGroup & parent
			, uint32_t id
			, std::string const & name
			, Token token );
		/**@}*/

	public:
		/**
		*\name
		*	Passes.
		*/
		/**@{*/
		/**
		*\brief
		*	Creates a pass in this group.
		*\remarks
		*	Throws an Exception if a pass with the same name already exists in this group.
		*\param[in] name
		*	The pass name.
		*\param[in] runnableCreator
		*	The callback used to create the runnable pass, when the graph is compiled.
		*\return
		*	The created pass.
		*/
		CRG_API FramePass & createPass( std::string const & name
			, RunnablePassCreator runnableCreator );
		/**
		*\brief
		*	Creates a child group, or retrieves it if a child group with the same name already exists.
		*\param[in] name
		*	The group name.
		*\return
		*	The group.
		*/
		CRG_API FramePassGroup & createPassGroup( std::string const & name );
		/**
		*\param[in] name
		*	The pass name.
		*\return
		*	\p true if this group directly contains a pass with the given name (child groups are not searched).
		*/
		CRG_API bool hasPass( std::string const & name )const;
		/**
		*\brief
		*	Appends the passes of this group, then the passes of its child groups (recursively), to the given array.
		*\param[in,out] result
		*	Receives the passes.
		*/
		CRG_API void listPasses( FramePassArray & result )const;
		/**@}*/
		/**
		*\name
		*	Group I/O.
		*/
		/**@{*/
		/**
		*\brief
		*	Registers an image view as an input of the group.
		*\param[in] view
		*	The image view.
		*/
		CRG_API void addGroupInput( ImageViewId view );
		/**
		*\brief
		*	Registers an image view as an output of the group.
		*\param[in] view
		*	The image view.
		*/
		CRG_API void addGroupOutput( ImageViewId view );
		/**@}*/
		/**
		*\name
		*	Graph interface.
		*/
		/**@{*/
		/**
		*\copydoc crg::FrameGraph::getFinalLayoutState(ImageViewId,uint32_t)const
		*/
		CRG_API LayoutState getFinalLayoutState( ImageViewId view
			, uint32_t passIndex = 0u )const;
		/**
		*\copydoc crg::FrameGraph::createBufferId(BufferData const &)
		*/
		CRG_API BufferId createBufferId( BufferData const & img )const;
		/**
		*\copydoc crg::FrameGraph::createViewId(BufferViewData const &)
		*/
		CRG_API BufferViewId createViewId( BufferViewData const & view )const;
		/**
		*\copydoc crg::FrameGraph::createImageId(ImageData const &)
		*/
		CRG_API ImageId createImageId( ImageData const & img )const;
		/**
		*\copydoc crg::FrameGraph::createViewId(ImageViewData const &)
		*/
		CRG_API ImageViewId createViewId( ImageViewData const & view )const;
		/**
		*\copydoc crg::FrameGraph::addInput(ImageId,ImageViewType,ImageSubresourceRange const &,LayoutState const &)
		*/
		CRG_API void addInput( ImageId image
			, ImageViewType viewType
			, ImageSubresourceRange const & range
			, LayoutState const & outputLayout );
		/**
		*\copydoc crg::FrameGraph::addInput(ImageViewId,LayoutState const &)
		*/
		CRG_API void addInput( ImageViewId view
			, LayoutState const & outputLayout );
		/**
		*\copydoc crg::FrameGraph::addOutput(ImageId,ImageViewType,ImageSubresourceRange const &,LayoutState const &)
		*/
		CRG_API void addOutput( ImageId image
			, ImageViewType viewType
			, ImageSubresourceRange const & range
			, LayoutState const & outputLayout );
		/**
		*\copydoc crg::FrameGraph::addOutput(ImageViewId,LayoutState const &)
		*/
		CRG_API void addOutput( ImageViewId view
			, LayoutState const & outputLayout );
		/**
		*\copydoc crg::FrameGraph::mergeViews(ImageViewIdArray const &,bool,bool)
		*/
		CRG_API ImageViewId mergeViews( ImageViewIdArray const & views
			, bool mergeMipLevels = true
			, bool mergeArrayLayers = true );
		/**
		*\copydoc crg::FrameGraph::mergeViews(BufferViewIdArray const &)
		*/
		CRG_API BufferViewId mergeViews( BufferViewIdArray const & views );
		/**
		*\copydoc crg::FrameGraph::mergeAttachments(AttachmentArray const &,bool,bool)
		*/
		CRG_API Attachment const * mergeAttachments( AttachmentArray const & attachments
			, bool mergeMipLevels = true
			, bool mergeArrayLayers = true );
		/**@}*/
		/**
		*\name
		*	Getters.
		*/
		/**@{*/
		/**
		*\return
		*	The full name of the group: the graph name for the default group, otherwise the parent's full name followed by '/' and this group's name.
		*/
		CRG_API std::string getFullName()const;
		/**
		*\return
		*	The group name.
		*/
		std::string const & getName()const noexcept
		{
			return m_name;
		}
		/**
		*\return
		*	The child groups.
		*/
		FramePassGroupPtrArray const & getGroups()const noexcept
		{
			return m_groups;
		}
		/**
		*\return
		*	The passes directly contained in this group.
		*/
		FramePassPtrArray const & getPasses()const noexcept
		{
			return m_passes;
		}
		/**
		*\return
		*	The parent group, \p nullptr for a root group.
		*/
		FramePassGroup const * getParent()const noexcept
		{
			return m_parent;
		}
		/**
		*\return
		*	The group ID.
		*/
		uint32_t getId()const noexcept
		{
			return m_id;
		}
		/**@}*/

	private:
		uint32_t m_id;
		FramePassPtrArray m_passes;
		FramePassGroupPtrArray m_groups;
		FramePassGroup * m_parent{};
		std::string m_name;
		FrameGraph & m_graph;
		std::unordered_set< uint32_t > m_inputs;
		std::unordered_set< uint32_t > m_outputs;
	};
}
