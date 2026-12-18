/*
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/RunnablePass.hpp"

namespace crg
{
	/**
	*\brief
	*	Runnable pass generating the mipmaps of images, through successive blits (vkCmdBlitImage, linear filter).
	*\remarks
	*	Processes every input/output image view of the frame pass: for each array layer of the view,
	*	each mip level is blitted from the previous one, starting from mip level 0,
	*	up to the image's mip levels count.
	*	The mip levels are then transitioned to the layout expected by the next pass using them.
	*	Configured through the constructor parameters.
	*/
	class GenerateMipmaps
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
		*\param[in] outputLayout
		*	The wanted output layout.
		*	Currently not used by the recording: the mip levels are transitioned
		*	to the layout expected by the next pass using the image view.
		*\param[in] ruConfig
		*	The runnable pass configuration.
		*\param[in] passIndex
		*	The callback retrieving the current pass index.
		*\param[in] isEnabled
		*	The callback telling if the pass is enabled.
		*/
		CRG_API GenerateMipmaps( FramePass const & pass
			, GraphContext & context
			, RunnableGraph & graph
			, ImageLayout outputLayout = ImageLayout::eUndefined
			, ru::Config ruConfig = {}
			, GetPassIndexCallback passIndex = GetPassIndexCallback( [](){ return 0u; } )
			, IsEnabledCallback isEnabled = IsEnabledCallback( [](){ return true; } ) );

	private:
		void doRecordInto( RecordContext & context
			, VkCommandBuffer commandBuffer
			, uint32_t index )const;
		void doProcessImageView( RecordContext & context
			, VkCommandBuffer commandBuffer
			, ImageViewId viewId )const;

	private:
		LayoutState m_outputLayout;
	};
}
