/*
See LICENSE file in root folder
*/
#ifndef ___CRG_Log_H___
#define ___CRG_Log_H___

#include "FrameGraphPrerequisites.hpp"

#pragma warning( push )
#pragma warning( disable: 4365 )
#pragma warning( disable: 5262 )
#include <functional>
#include <memory>
#include <sstream>
#include <string>
#pragma warning( pop )

namespace crg
{
	/**
	*\brief
	*	The library logger.
	*\remarks
	*	By default, messages are written to stdout (errors to stderr).
	*	Each log level can be redirected through a callback.
	*/
	class Logger
	{
	public:
		/**
		*\brief
		*	The log callback, receives the message and whether a new line must be appended.
		*/
		using LogCallback = void( * )( std::string_view msg, bool newLine )noexcept;

	public:
		/**
		*\brief
		*	Logs a trace message.
		*\param[in] message
		*	The message.
		*\param[in] newLine
		*	\p true to append a new line.
		*/
		CRG_API static void logTrace( std::string_view message, bool newLine = true )noexcept;
		/**
		*\brief
		*	Logs a debug message.
		*\param[in] message
		*	The message.
		*\param[in] newLine
		*	\p true to append a new line.
		*/
		CRG_API static void logDebug( std::string_view message, bool newLine = true )noexcept;
		/**
		*\brief
		*	Logs an info message.
		*\param[in] message
		*	The message.
		*\param[in] newLine
		*	\p true to append a new line.
		*/
		CRG_API static void logInfo( std::string_view message, bool newLine = true )noexcept;
		/**
		*\brief
		*	Logs a warning message.
		*\param[in] message
		*	The message.
		*\param[in] newLine
		*	\p true to append a new line.
		*/
		CRG_API static void logWarning( std::string_view message, bool newLine = true )noexcept;
		/**
		*\brief
		*	Logs an error message.
		*\param[in] message
		*	The message.
		*\param[in] newLine
		*	\p true to append a new line.
		*/
		CRG_API static void logError( std::string_view message, bool newLine = true )noexcept;
		/**
		*\brief
		*	Sets the trace callback.
		*\param[in] callback
		*	The callback, \p nullptr to restore the default one.
		*/
		CRG_API static void setTraceCallback( LogCallback callback );
		/**
		*\brief
		*	Sets the debug callback.
		*\param[in] callback
		*	The callback, \p nullptr to restore the default one.
		*/
		CRG_API static void setDebugCallback( LogCallback callback );
		/**
		*\brief
		*	Sets the info callback.
		*\param[in] callback
		*	The callback, \p nullptr to restore the default one.
		*/
		CRG_API static void setInfoCallback( LogCallback callback );
		/**
		*\brief
		*	Sets the warning callback.
		*\param[in] callback
		*	The callback, \p nullptr to restore the default one.
		*/
		CRG_API static void setWarningCallback( LogCallback callback );
		/**
		*\brief
		*	Sets the error callback.
		*\param[in] callback
		*	The callback, \p nullptr to restore the default one.
		*/
		CRG_API static void setErrorCallback( LogCallback callback );

	private:
		Logger();

		static Logger & doGetInstance()noexcept;

	private:
		LogCallback m_trace;
		LogCallback m_debug;
		LogCallback m_info;
		LogCallback m_warning;
		LogCallback m_error;
	};
}

#endif
