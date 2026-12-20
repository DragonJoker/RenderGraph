#include "RenderGraph/FramePassTimer.hpp"
#include "RenderGraph/GraphContext.hpp"
#include "RenderGraph/Log.hpp"

#include <cassert>

namespace crg
{
	using namespace std::literals::chrono_literals;

	//*********************************************************************************************

	namespace fpt
	{
		static std::vector< FramePassTimer::Query > makeQueries( uint32_t baseQueryOffset
			, uint32_t maxFramesInFlight )
		{
			std::vector< FramePassTimer::Query > result( FramePassTimer::getQueryRingSize( maxFramesInFlight ) );

			for ( auto & query : result )
			{
				query.offset = baseQueryOffset;
				baseQueryOffset += 2u;
			}

			return result;
		}

		static uint32_t getReadLag( uint32_t maxFramesInFlight )noexcept
		{
			// With a single frame in flight, the results are read from the last recorded frame (legacy behaviour).
			// Otherwise, read the frame recorded maxFramesInFlight frames ago: RunnableGraph::run has waited for it.
			return maxFramesInFlight > 1u ? maxFramesInFlight : 0u;
		}
	}

	//*********************************************************************************************

	FramePassTimerBlock::FramePassTimerBlock( FramePassTimer & timer )
		: m_timer{ &timer }
	{
	}

	FramePassTimerBlock::FramePassTimerBlock( FramePassTimerBlock && block )noexcept
		: m_timer{ block.m_timer }
	{
		block.m_timer = {};
	}

	FramePassTimerBlock::~FramePassTimerBlock()noexcept
	{
		if ( m_timer )
		{
			m_timer->stop();
		}
	}

	//*********************************************************************************************

	FramePassTimer::FramePassTimer( GraphContext & context
		, std::string const & name
		, TimerScope scope
		, VkQueryPool timerQueries
		, uint32_t & baseQueryOffset
		, uint32_t maxFramesInFlight )
		: m_context{ context }
		, m_scope{ scope }
		, m_name{ name }
		, m_colour{ context.getNextRainbowColour() }
		, m_timerQueries{ timerQueries }
		, m_queries{ fpt::makeQueries( baseQueryOffset, std::max( 1u, maxFramesInFlight ) ) }
		, m_readLag{ fpt::getReadLag( std::max( 1u, maxFramesInFlight ) ) }
	{
		baseQueryOffset += getQueryCount( std::max( 1u, maxFramesInFlight ) );
	}

	FramePassTimer::FramePassTimer( GraphContext & context
		, std::string const & name
		, TimerScope scope
		, uint32_t maxFramesInFlight )
		: m_context{ context }
		, m_scope{ scope }
		, m_name{ name }
		, m_colour{ context.getNextRainbowColour() }
		, m_timerQueries{ createQueryPool( context, name, getQueryCount( std::max( 1u, maxFramesInFlight ) ) ) }
		, m_ownPool{ true }
		, m_queries{ fpt::makeQueries( 0u, std::max( 1u, maxFramesInFlight ) ) }
		, m_readLag{ fpt::getReadLag( std::max( 1u, maxFramesInFlight ) ) }
	{
	}

	FramePassTimer::~FramePassTimer()noexcept
	{
		try
		{
			onDestroy( *this );

			if ( m_ownPool && m_timerQueries )
			{
				crgUnregisterObject( m_context, m_timerQueries );
				m_context.vkDestroyQueryPool( m_context.device
					, m_timerQueries
					, m_context.allocator );
			}
		}
		catch ( ... )
		{
			// Nothing to do here
		}
	}

	FramePassTimerBlock FramePassTimer::start()
	{
		m_cpuSaveTime = Clock::now();
		return FramePassTimerBlock{ *this };
	}

	void FramePassTimer::notifyPassRender( [[maybe_unused]] uint32_t passIndex )noexcept
	{
		auto & query = m_queries[m_queryIndex];
		query.started = true;
	}

	void FramePassTimer::stop()noexcept
	{
		auto current = Clock::now();
		m_cpuTime += ( current - m_cpuSaveTime );
	}

	void FramePassTimer::reset()noexcept
	{
		m_cpuTime = 0ns;
		m_gpuTime = 0ns;
	}

	void FramePassTimer::beginPass( VkCommandBuffer commandBuffer
		, std::string const & groupName
		, uint32_t passId )noexcept
	{
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wrestrict"
		m_context.vkCmdBeginDebugBlock( commandBuffer
			, { "[" + std::to_string( passId ) + "] " + groupName
			, m_colour } );
#pragma GCC diagnostic pop
		m_queryIndex = ( m_queryIndex + 1u ) % uint32_t( m_queries.size() );
		auto const & query = m_queries[m_queryIndex];
		m_context.vkCmdResetQueryPool( commandBuffer
			, m_timerQueries
			, query.offset
			, 2u );
		m_context.vkCmdWriteTimestamp( commandBuffer
			, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT
			, m_timerQueries
			, query.offset + 0u );
	}

	void FramePassTimer::endPass( VkCommandBuffer commandBuffer )noexcept
	{
		auto & query = m_queries[m_queryIndex];
		m_context.vkCmdWriteTimestamp( commandBuffer
			, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT
			, m_timerQueries
			, query.offset + 1u );
		query.written = true;
		m_context.vkCmdEndDebugBlock( commandBuffer );
	}

	void FramePassTimer::retrieveGpuTime()noexcept
	{
		static float const period = m_context.properties.limits.timestampPeriod;

		auto before = Clock::now();
		m_gpuTime = 0ns;

		auto ringSize = uint32_t( m_queries.size() );

		if ( auto & query = m_queries[( m_queryIndex + ringSize - m_readLag ) % ringSize];
			query.started && query.written )
		{
			std::array< uint64_t, 2u > values{ 0u, 0u };
			m_context.vkGetQueryPoolResults( m_context.device
				, m_timerQueries
				, query.offset
				, 2u
				, sizeof( uint64_t ) * values.size()
				, values.data()
				, sizeof( uint64_t )
				, VK_QUERY_RESULT_WAIT_BIT | VK_QUERY_RESULT_64_BIT );

			auto gpuTime = Nanoseconds{ uint64_t( float( values[1] - values[0] ) / period ) };
			m_gpuTime += gpuTime;

			query.started = false;
			query.written = false;
		}

		auto after = Clock::now();
		m_cpuTime += ( after - before );
	}

	//*********************************************************************************************
}
