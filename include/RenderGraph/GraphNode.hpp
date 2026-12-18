/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/AttachmentTransition.hpp"

#include <cassert>
#include <map>

namespace crg
{
	/**
	*\brief
	*	Base class for all graph nodes
	*\remarks
	*	It holds a name, its predecessors (the nodes it depends on), and the attachments transitions from them.
	*/
	struct GraphNode
	{
		/**
		*\brief
		*	The node kinds.
		*/
		enum class Kind
		{
			/**
			*\brief
			*	Invalid node (e.g. moved from).
			*/
			Undefined,
			/**
			*\brief
			*	The graph root node (RootNode).
			*/
			Root,
			/**
			*\brief
			*	A node created from a FramePass (FramePassNode).
			*/
			FramePass,
		};

		/**
		*\brief
		*	Move assignment operator.
		*/
		GraphNode & operator=( GraphNode && rhs )noexcept = default;
		CRG_API virtual ~GraphNode()noexcept;
		/**
		*\brief
		*	Move constructor.
		*/
		CRG_API GraphNode( GraphNode && rhs )noexcept;
		/**
		*\brief
		*	Adds a node to this node's predecessors, if it isn't already one.
		*\param[in] child
		*	The node to add.
		*/
		CRG_API void attachNode( GraphNode & child );
		/**
		*\brief
		*	Visitor pattern acceptance function.
		*\param[in] vis
		*	The visitor.
		*/
		CRG_API virtual void accept( GraphVisitor * vis )const = 0;
		/**
		*\brief
		*	Sets the attachments transitions for which this node is the destination.
		*\param[in] transitions
		*	The transitions.
		*/
		void setTransitions( AttachmentTransitions transitions )noexcept
		{
			m_transitions = std::move( transitions );
		}
		/**
		*\brief
		*	Casts this node to the given node type (asserts the kind matches).
		*\tparam NodeT
		*	The node type.
		*\return
		*	The cast node.
		*/
		template< typename NodeT >
		NodeT const & cast()const noexcept
		{
			assert( kind == NodeT::MyKind );
			return static_cast< NodeT const & >( *this );
		}
		/**
		*\brief
		*	Casts this node to the given node type (asserts the kind matches).
		*\tparam NodeT
		*	The node type.
		*\return
		*	The cast node.
		*/
		template< typename NodeT >
		NodeT & cast()noexcept
		{
			assert( kind == NodeT::MyKind );
			return static_cast< NodeT & >( *this );
		}
		/**
		*\return
		*	The node kind.
		*/
		Kind getKind()const noexcept
		{
			return kind;
		}
		/**
		*\return
		*	The node name.
		*/
		std::string const & getName()const noexcept
		{
			return name;
		}
		/**
		*\return
		*	The passes group the node belongs to.
		*/
		FramePassGroup const & getGroup()const noexcept
		{
			return *group;
		}
		/**
		*\return
		*	The node ID (the pass ID for pass nodes, 0 for the root node).
		*/
		uint32_t getId()const noexcept
		{
			return id;
		}
		/**
		*\return
		*	The nodes this node depends on.
		*/
		GraphAdjacentNodeArray const & getPredecessors()const noexcept
		{
			return prev;
		}
		/**
		*\return
		*	The nodes this node depends on.
		*/
		GraphAdjacentNodeArray & getPredecessors()noexcept
		{
			return prev;
		}
		/**
		*\return
		*	The image attachments transitions for which this node is the destination.
		*/
		ImageTransitionArray const & getImageTransitions()const noexcept
		{
			return m_transitions.imageTransitions;
		}
		/**
		*\return
		*	The buffer attachments transitions for which this node is the destination.
		*/
		BufferTransitionArray const & getBufferTransitions()const noexcept
		{
			return m_transitions.bufferTransitions;
		}

	protected:
		/**
		*\brief
		*	Constructor.
		*\param[in] kind
		*	The node kind.
		*\param[in] id
		*	The node ID.
		*\param[in] name
		*	The node name.
		*\param[in] group
		*	The passes group the node belongs to.
		*/
		CRG_API GraphNode( Kind kind
			, uint32_t id
			, std::string name
			, FramePassGroup const & group );

	private:
		GraphNode( GraphNode const & ) = delete;
		GraphNode & operator=( GraphNode const & ) = delete;

	private:
		Kind kind{};
		uint32_t id{};
		std::string name{};
		FramePassGroup const * group;
		GraphAdjacentNodeArray prev{};
		AttachmentTransitions m_transitions{};
	};
	/**
	*\brief
	*	Graph node coming from a render pass
	*\remarks
	*	The node name will be the FramePass group name (the group name followed by the pass name).
	*/
	struct FramePassNode
		: public GraphNode
	{
		/**
		*\brief
		*	The node kind.
		*/
		static constexpr Kind MyKind = Kind::FramePass;

		/**
		*\brief
		*	Move assignment operator.
		*/
		FramePassNode & operator=( FramePassNode && rhs )noexcept = default;
		/**
		*\brief
		*	Move constructor.
		*/
		FramePassNode( FramePassNode && rhs )noexcept = default;
		CRG_API ~FramePassNode()noexcept override;
		/**
		*\brief
		*	Constructor.
		*\param[in] pass
		*	The source frame pass.
		*/
		CRG_API explicit FramePassNode( FramePass const & pass );
		/**
		*\copydoc GraphNode::accept
		*/
		CRG_API void accept( GraphVisitor * vis )const override;
		/**
		*\return
		*	The source frame pass.
		*/
		FramePass const & getFramePass()const
		{
			return *pass;
		}

	private:
		FramePassNode( FramePassNode const & ) = delete;
		FramePassNode & operator=( FramePassNode const & ) = delete;

	private:
		FramePass const * pass;
	};
	/**
	*\brief
	*	Root node for the graph.
	*\remarks
	*	Logically, it has no dependency with a previous node.
	*/
	struct RootNode
		: public GraphNode
	{
		/**
		*\brief
		*	The node kind.
		*/
		static constexpr Kind MyKind = Kind::Root;

		/**
		*\brief
		*	Move assignment operator.
		*/
		RootNode & operator=( RootNode && rhs )noexcept = default;
		/**
		*\brief
		*	Move constructor.
		*/
		RootNode( RootNode && rhs )noexcept = default;
		CRG_API ~RootNode()noexcept override;
		/**
		*\brief
		*	Constructor.
		*\param[in] graph
		*	The frame graph, the node takes its name and default group.
		*/
		CRG_API explicit RootNode( FrameGraph const & graph );
		/**
		*\copydoc GraphNode::accept
		*/
		CRG_API void accept( GraphVisitor * vis )const override;
		/**
		*\return
		*	The frame graph.
		*/
		FrameGraph const & getFrameGraph()const
		{
			return *graph;
		}

	private:
		RootNode( RootNode const & ) = delete;
		RootNode & operator=( RootNode const & ) = delete;

	private:
		FrameGraph const * graph;
	};
	/**
	*\param[in] node
	*	The node.
	*\return
	*	The node's frame pass, \p nullptr if the node is not a FramePassNode.
	*/
	CRG_API FramePass const * getFramePass( GraphNode const & node );
	/**
	*\param[in] node
	*	The node.
	*\return
	*	\p true if the node is a FramePassNode.
	*/
	inline bool isFramePassNode( GraphNode const & node )
	{
		return node.getKind() == FramePassNode::MyKind;
	}
	/**
	*\param[in] node
	*	The node.
	*\return
	*	\p true if the node is a RootNode.
	*/
	inline bool isRootNode( GraphNode const & node )
	{
		return node.getKind() == RootNode::MyKind;
	}
	/**
	*\param[in] node
	*	The node.
	*\return
	*	\p true if the node is not null and is a FramePassNode.
	*/
	inline bool isFramePassNode( ConstGraphAdjacentNode node )
	{
		return node && isFramePassNode( *node );
	}
	/**
	*\param[in] node
	*	The node.
	*\return
	*	\p true if the node is not null and is a RootNode.
	*/
	inline bool isRootNode( ConstGraphAdjacentNode node )
	{
		return node && isRootNode( *node );
	}
	/**
	*\brief
	*	Casts a node to the given node type (asserts the kind matches).
	*\tparam NodeT
	*	The node type.
	*\param[in] node
	*	The node.
	*\return
	*	The cast node.
	*/
	template< typename NodeT >
	NodeT const & nodeCast( GraphNode const & node )
	{
		return node.cast< NodeT >();
	}
	/**
	*\brief
	*	Casts a node to the given node type (asserts the kind matches).
	*\tparam NodeT
	*	The node type.
	*\param[in] node
	*	The node.
	*\return
	*	The cast node.
	*/
	template< typename NodeT >
	NodeT & nodeCast( GraphNode & node )
	{
		return node.cast< NodeT >();
	}
}
