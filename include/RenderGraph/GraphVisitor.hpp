/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/GraphNode.hpp"

namespace crg
{
	/**
	*\brief
	*	Base class for the graph nodes visitors.
	*/
	class GraphVisitor
	{
	public:
		virtual ~GraphVisitor()noexcept = default;
		/**
		*\brief
		*	Visits a root node.
		*\param[in] node
		*	The node.
		*/
		CRG_API virtual void visitRootNode( RootNode const * node ) = 0;
		/**
		*\brief
		*	Visits a frame pass node.
		*\param[in] node
		*	The node.
		*/
		CRG_API virtual void visitFramePassNode( FramePassNode const * node ) = 0;
	};
}
