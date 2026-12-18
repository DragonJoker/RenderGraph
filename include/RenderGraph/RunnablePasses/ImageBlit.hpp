/*
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/RunnablePass.hpp"

namespace crg
{
	/**
	*\brief
	*	Runnable pass recording image blits (vkCmdBlitImage).
	*\remarks
	*	Each input image view of the frame pass is blitted to the output image view at the same position,
	*	so the pass must have as many inputs as outputs.
	*	Source images are expected in transfer source layout, destination images in transfer destination layout.
	*	Configured through the constructor parameters.
	*/
	class ImageBlit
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
		*\param[in] blitSrc
		*	The source region.
		*	Its extent is used as the second corner (end offset) of the blit region.
		*\param[in] blitDst
		*	The destination region.
		*	Its extent is used as the second corner (end offset) of the blit region.
		*\param[in] filter
		*	The filter applied if the blit requires scaling.
		*\param[in] ruConfig
		*	The runnable pass configuration.
		*\param[in] passIndex
		*	The callback retrieving the current pass index.
		*\param[in] isEnabled
		*	The callback telling if the pass is enabled.
		*/
		CRG_API ImageBlit( FramePass const & pass
			, GraphContext & context
			, RunnableGraph & graph
			, Rect3D const & blitSrc
			, Rect3D const & blitDst
			, FilterMode filter
			, ru::Config ruConfig = {}
			, GetPassIndexCallback passIndex = GetPassIndexCallback( [](){ return 0u; } )
			, IsEnabledCallback isEnabled = IsEnabledCallback( [](){ return true; } ) );

	private:
		void doRecordInto( RecordContext const & context
			, VkCommandBuffer commandBuffer
			, uint32_t index )const;

	private:
		VkOffset3D m_srcOffset;
		VkExtent3D m_srcSize;
		VkOffset3D m_dstOffset;
		VkExtent3D m_dstSize;
		FilterMode m_filter;
	};
}
