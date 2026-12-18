/*
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/FrameGraphPrerequisites.hpp"

#pragma warning( push )
#pragma warning( disable: 4365 )
#pragma warning( disable: 5262 )
#include <map>
#include <ostream>
#include <string>
#include <sstream>
#pragma warning( pop )

namespace crg::dot
{
	/**
	*\brief
	*	The configuration of the export to GraphViz dot format.
	*/
	struct Config
	{
		/**
		*\brief
		*	Tells if the nodes, edges and groups are coloured.
		*/
		bool withColours{};
		/**
		*\brief
		*	Tells if the pass nodes are written with their ID.
		*/
		bool withIds{};
		/**
		*\brief
		*	Tells if the passes groups are written as clusters (subgraphs).
		*/
		bool withGroups{};
		/**
		*\brief
		*	Tells if each passes group is written as a separate graph.
		*/
		bool splitGroups{};
		/**
		*\brief
		*	A text removed from the output (when written to a stream).
		*/
		std::string toRemove{};
	};
	/**
	*\brief
	*	The export result: the dot streams, per group name.
	*\remarks
	*	The empty name holds the whole graph, when the groups are not split.
	*/
	using DisplayResult = std::map< std::string, std::stringstream, std::less<> >;
	/**
	*\brief
	*	Exports the graph passes to dot format.
	*\param[in] value
	*	The graph.
	*\param[in] config
	*	The export configuration.
	*\return
	*	The dot streams, per group name.
	*/
	CRG_API DisplayResult displayPasses( RunnableGraph const & value
		, Config const & config );
	/**
	*\brief
	*	Exports the graph transitions to dot format.
	*\remarks
	*	Passes are written as nodes, and each attachment transition between two passes
	*	(or with an external source/destination) is written as an intermediate node.
	*\param[in] value
	*	The graph.
	*\param[in] config
	*	The export configuration.
	*\return
	*	The dot streams, per group name.
	*/
	CRG_API DisplayResult displayTransitions( RunnableGraph const & value
		, Config const & config );
	/**
	*\brief
	*	Exports the graph passes to dot format, into the given stream.
	*\param[out] stream
	*	Receives the dot text.
	*\param[in] value
	*	The graph.
	*\param[in] config
	*	The export configuration.
	*/
	CRG_API void displayPasses( std::ostream & stream
		, RunnableGraph const & value
		, Config const & config );
	/**
	*\brief
	*	Exports the graph transitions to dot format, into the given stream.
	*\remarks
	*	If the groups are split, all the groups graphs are written, one after the other.
	*\param[out] stream
	*	Receives the dot text.
	*\param[in] value
	*	The graph.
	*\param[in] config
	*	The export configuration.
	*/
	CRG_API void displayTransitions( std::ostream & stream
		, RunnableGraph const & value
		, Config const & config );
}
