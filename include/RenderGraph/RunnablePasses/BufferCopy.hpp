/*
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/RunnablePass.hpp"

namespace crg
{
	/**
	*\brief
	*	Runnable pass recording buffer to buffer copies (vkCmdCopyBuffer).
	*\remarks
	*	Each input buffer view of the frame pass is copied to the output buffer view at the same position,
	*	so the pass must have as many inputs as outputs.
	*	The same offset (relative to each view's offset) and range are used for every copy.
	*	Buffer views spanning more than one buffer page are not supported.
	*	Configured through the constructor parameters.
	*/
	class BufferCopy
		: public RunnablePass
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] pass
		*	The parent frame pass.
		*\param[in] context
		*	The GPU context.
		*\param[in] graph
		*	The runnable graph.
		*\param[in] copyOffset
		*	The copy offset, relative to the source and destination views offsets.
		*\param[in] copyRange
		*	The size of the copied data.
		*\param[in] ruConfig
		*	The runnable pass configuration.
		*\param[in] passIndex
		*	The callback retrieving the current pass index.
		*\param[in] isEnabled
		*	The callback telling if the pass is enabled.
		*/
		CRG_API BufferCopy( FramePass const & pass
			, GraphContext & context
			, RunnableGraph & graph
			, DeviceSize copyOffset
			, DeviceSize copyRange
			, ru::Config ruConfig = {}
			, GetPassIndexCallback passIndex = GetPassIndexCallback( [](){ return 0u; } )
			, IsEnabledCallback isEnabled = IsEnabledCallback( [](){ return true; } ) );

	private:
		void doRecordInto( RecordContext & context
			, VkCommandBuffer commandBuffer
			, uint32_t index )const;

	private:
		DeviceSize m_copyOffset;
		DeviceSize m_copyRange;
	};
}
