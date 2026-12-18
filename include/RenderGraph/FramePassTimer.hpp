/*
See LICENSE file in root folder
*/
#ifndef ___CRG_RenderPassTimer_H___
#define ___CRG_RenderPassTimer_H___

#include "FrameGraphPrerequisites.hpp"
#include "Signal.hpp"

#include <array>
#include <chrono>

namespace crg
{
	/**
	*\brief
	*	The clock used to measure CPU times.
	*/
	using Clock = std::chrono::high_resolution_clock;
	/**
	*\brief
	*	The duration type used for CPU and GPU times.
	*/
	using Nanoseconds = std::chrono::nanoseconds;
	/**
	*\brief
	*	Function called when a FramePassTimer is destroyed.
	*/
	using FramePassDestroyFunc = std::function< void( FramePassTimer & ) >;
	/**
	*\brief
	*	Signal emitted when a FramePassTimer is destroyed.
	*/
	using OnFramePassDestroy = Signal< FramePassDestroyFunc >;
	/**
	*\brief
	*	Connection to an OnFramePassDestroy signal.
	*/
	using OnFramePassDestroyConnection = SignalConnection< OnFramePassDestroy >;
	/**
	*\brief
	*	An RGBA colour, used for debug blocks.
	*/
	using PassColour = std::array< float, 4u >;
	/**
	*\brief
	*	The scope measured by a FramePassTimer.
	*/
	enum class TimerScope
	{
		/**
		*\brief
		*	The timer measures a whole graph.
		*/
		eGraph,
		/**
		*\brief
		*	The timer measures a single pass.
		*/
		ePass,
		/**
		*\brief
		*	The timer measures an update operation (not created by the library).
		*/
		eUpdate,
	};
	/**
	*\brief
	*	RAII helper measuring CPU time: when destroyed, adds the elapsed time since FramePassTimer::start() to the timer's CPU time.
	*/
	class FramePassTimerBlock
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] timer
		*	The timer.
		*/
		CRG_API explicit FramePassTimerBlock( FramePassTimer & timer );
		/**
		*\brief
		*	Move constructor.
		*\param[in,out] rhs
		*	The moved block, which won't stop the timer anymore.
		*/
		CRG_API FramePassTimerBlock( FramePassTimerBlock && rhs )noexcept;
		FramePassTimerBlock & operator=( FramePassTimerBlock && rhs )noexcept = delete;
		FramePassTimerBlock( FramePassTimerBlock const & ) = delete;
		FramePassTimerBlock & operator=( FramePassTimerBlock const & ) = delete;
		/**
		*\brief
		*	Destructor, stops the timer's CPU measure.
		*/
		CRG_API ~FramePassTimerBlock()noexcept;
		/**
		*\return
		*	The timer.
		*/
		FramePassTimer * operator->()const
		{
			return m_timer;
		}

	private:
		FramePassTimer * m_timer;
	};
	/**
	*\brief
	*	Measures the CPU and GPU times of a pass, or a graph.
	*\remarks
	*	The CPU time is measured through start() and the returned FramePassTimerBlock.
	*	The GPU time is measured through timestamp queries, written by beginPass() and endPass(),
	*	and read by retrieveGpuTime().
	*	beginPass() and endPass() also open and close a debug block, named after the pass.
	*/
	class FramePassTimer
	{
		friend class FramePassTimerBlock;

	public:
		FramePassTimer( FramePassTimer const & rhs ) = delete;
		FramePassTimer( FramePassTimer && rhs )noexcept = delete;
		FramePassTimer & operator=( FramePassTimer const & rhs ) = delete;
		FramePassTimer & operator=( FramePassTimer && rhs )noexcept = delete;
		/**
		*\brief
		*	Reserves queries from given pool.
		*\param[in] context
		*	The graph context.
		*\param[in] name
		*	The timer name.
		*\param[in] scope
		*	The timer scope.
		*\param[in] timerQueries
		*	The timestamp queries pool.
		*\param[in,out] baseQueryOffset
		*	The offset of the first query reserved by the timer, incremented by the reserved queries count (8).
		*/
		CRG_API FramePassTimer( GraphContext & context
			, std::string const & name
			, TimerScope scope
			, VkQueryPool timerQueries
			, uint32_t & baseQueryOffset );
		/**
		*\brief
		*	Owns its query pool.
		*\param[in] context
		*	The graph context.
		*\param[in] name
		*	The timer name.
		*\param[in] scope
		*	The timer scope.
		*/
		CRG_API FramePassTimer( GraphContext & context
			, std::string const & name
			, TimerScope scope );
		/**
		*\brief
		*	Destructor, emits onDestroy, and destroys the query pool if the timer owns it.
		*/
		CRG_API ~FramePassTimer()noexcept;
		/**
		*\brief
		*	Starts the CPU timer.
		*\return
		*	The block which, when destroyed, adds the elapsed time to the CPU time.
		*/
		CRG_API FramePassTimerBlock start();
		/**
		*\brief
		*	Notifies the given pass render (its commands have been submitted),
		*	allowing retrieveGpuTime() to read the queries results.
		*\param[in] passIndex
		*	The pass index (unused).
		*/
		CRG_API void notifyPassRender( uint32_t passIndex = 0u )noexcept;
		/**
		*\brief
		*	Reset the timer's times.
		*/
		CRG_API void reset()noexcept;
		/**
		*\brief
		*	Opens a debug block, and writes the timestamp for the beginning of the pass.
		*\param[in] commandBuffer
		*	The command buffer used to record the begin timestamp.
		*\param[in] groupName
		*	The pass name, used for the debug block name.
		*\param[in] passId
		*	The pass ID, used for the debug block name.
		*/
		CRG_API void beginPass( VkCommandBuffer commandBuffer
			, std::string const & groupName
			, uint32_t passId )noexcept;
		/**
		*\brief
		*	Writes the timestamp for the end of the pass, and closes the debug block.
		*\param[in] commandBuffer
		*	The command buffer used to record the end timestamp.
		*/
		CRG_API void endPass( VkCommandBuffer commandBuffer )noexcept;
		/**
		*\brief
		*	Retrieves GPU time from the query.
		*\remarks
		*	The GPU time is reset, then computed from the current queries if they have been written and submitted
		*	(waiting for their results).
		*	The time spent in this function is added to the CPU time.
		*/
		CRG_API void retrieveGpuTime()noexcept;
		/**
		*\name
		*	Getters.
		*/
		/**@{*/
		/**
		*\return
		*	The accumulated CPU time.
		*/
		Nanoseconds getCpuTime()const noexcept
		{
			return m_cpuTime;
		}
		/**
		*\return
		*	The GPU time, as computed by the last call to retrieveGpuTime().
		*/
		Nanoseconds getGpuTime()const noexcept
		{
			return m_gpuTime;
		}
		/**
		*\return
		*	The timer name.
		*/
		std::string const & getName()const noexcept
		{
			return m_name;
		}
		/**
		*\return
		*	The timer colour, used for the debug blocks.
		*/
		PassColour const & getColour()const noexcept
		{
			return m_colour;
		}
		/**
		*\return
		*	The timer scope.
		*/
		TimerScope getScope()const noexcept
		{
			return m_scope;
		}
		/**@}*/
		/**
		*\brief
		*	Signal emitted when the timer is destroyed.
		*/
		OnFramePassDestroy onDestroy;

	private:
		void stop()noexcept;

	private:
		GraphContext & m_context;
		TimerScope m_scope{};
		std::string m_name{};
		PassColour m_colour;
		Clock::time_point m_cpuSaveTime{};
		Nanoseconds m_cpuTime{};
		Nanoseconds m_gpuTime{};
		VkQueryPool m_timerQueries{};
		bool m_ownPool{};
		struct Query
		{
			uint32_t offset{};
			bool written{};
			bool started{};
		};
		std::array< Query, 4u > m_queries;
		uint32_t m_queryIndex{ 0 };
	};
}

#endif
