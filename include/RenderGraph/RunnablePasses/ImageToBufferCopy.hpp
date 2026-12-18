/*
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/RunnablePass.hpp"

namespace crg
{
	/**
	*\brief
	*	Runnable pass recording image to buffer copies (vkCmdCopyImageToBuffer).
	*\remarks
	*	Each input image view of the frame pass is copied to the output buffer view at the same position,
	*	so the pass must have as many inputs as outputs.
	*	The source image is expected in transfer source layout.
	*	Only the first page of multi-page destination buffers is used.
	*	Configured through the constructor parameters.
	*/
	class ImageToBufferCopy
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
		*	The offset of the copied region in the source image.
		*\param[in] copySize
		*	The extent of the copied region in the source image.
		*\param[in] ruConfig
		*	The runnable pass configuration.
		*\param[in] passIndex
		*	The callback retrieving the current pass index.
		*\param[in] isEnabled
		*	The callback telling if the pass is enabled.
		*/
		CRG_API ImageToBufferCopy( FramePass const & pass
			, GraphContext & context
			, RunnableGraph & graph
			, Offset3D const & copyOffset
			, Extent3D const & copySize
			, ru::Config ruConfig = {}
			, GetPassIndexCallback passIndex = GetPassIndexCallback( [](){ return 0u; } )
			, IsEnabledCallback isEnabled = IsEnabledCallback( [](){ return true; } ) );

	private:
		void doRecordInto( RecordContext const & context
			, VkCommandBuffer commandBuffer
			, uint32_t index )const;

	private:
		VkOffset3D m_copyOffset;
		VkExtent3D m_copySize;
	};
}
