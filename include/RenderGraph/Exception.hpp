/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/FrameGraphPrerequisites.hpp"

#include <exception>

namespace crg
{
	/**
	*\brief
	*	The exception type thrown by the library.
	*/
	class Exception
		: public std::exception
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\remarks
		*	The resulting message is formatted as "file:line - desc".
		*\param[in] desc
		*	The error description.
		*\param[in] file
		*	The source file where the exception is thrown.
		*\param[in] line
		*	The source line where the exception is thrown.
		*/
		Exception( std::string const & desc
			, std::string const & file
			, int line )
			: text{ file + ":" + std::to_string( line ) + " - " + desc }
		{
		}

		/**
		*\brief
		*	Retrieves the exception message.
		*\return
		*	The message, formatted as "file:line - text".
		*/
		char const * what()const noexcept override
		{
			return text.c_str();
		}

	private:
		std::string text;
	};

	/**
	*\brief
	*	Throws a crg::Exception with the given text, and the current source file and line.
	*\param[in] text
	*	The error text.
	*/
#define CRG_Exception( text )\
	throw crg::Exception{ text, __FILE__, __LINE__ }
}
