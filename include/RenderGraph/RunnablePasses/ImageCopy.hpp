/*
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/RunnablePass.hpp"

namespace crg
{
	/**
	*\brief
	*	Runnable pass recording image to image copies (vkCmdCopyImage).
	*\remarks
	*	Supports three configurations of the frame pass attachments:
	*	<ul>
	*	<li>As many inputs as outputs: each input view is copied to the output view at the same position.</li>
	*	<li>Several inputs, one output: every input view is copied to the single output view.</li>
	*	<li>One input, several outputs: the single input view is copied to every output view.</li>
	*	</ul>
	*	Source images are expected in transfer source layout, destination images in transfer destination layout.
	*	Configured through the constructor parameters.
	*/
	class ImageCopy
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
		*\param[in] copySize
		*	The extent of the copied region.
		*\param[in] ruConfig
		*	The runnable pass configuration.
		*\param[in] passIndex
		*	The callback retrieving the current pass index.
		*\param[in] isEnabled
		*	The callback telling if the pass is enabled.
		*/
		CRG_API ImageCopy( FramePass const & pass
			, GraphContext & context
			, RunnableGraph & graph
			, Extent3D const & copySize
			, ru::Config ruConfig = {}
			, GetPassIndexCallback passIndex = GetPassIndexCallback( [](){ return 0u; } )
			, IsEnabledCallback isEnabled = IsEnabledCallback( [](){ return true; } ) );
		/**
		*\brief
		*	Constructor.
		*\param[in] pass
		*	The parent frame pass.
		*\param[in] context
		*	The GPU context.
		*\param[in] graph
		*	The runnable graph.
		*\param[in] copySize
		*	The extent of the copied region.
		*\param[in] finalOutputLayout
		*	The layout the destination views are transitioned to after the copy.
		*	If ImageLayout::eUndefined, no transition is recorded.
		*\param[in] ruConfig
		*	The runnable pass configuration.
		*\param[in] passIndex
		*	The callback retrieving the current pass index.
		*\param[in] isEnabled
		*	The callback telling if the pass is enabled.
		*/
		CRG_API ImageCopy( FramePass const & pass
			, GraphContext & context
			, RunnableGraph & graph
			, Extent3D const & copySize
			, ImageLayout finalOutputLayout
			, ru::Config ruConfig = {}
			, GetPassIndexCallback passIndex = GetPassIndexCallback( [](){ return 0u; } )
			, IsEnabledCallback isEnabled = IsEnabledCallback( [](){ return true; } ) );

	private:
		void doRecordInto( RecordContext & context
			, VkCommandBuffer commandBuffer
			, uint32_t index )const;
		void doRecordMultiToMulti( RecordContext & context
			, VkCommandBuffer commandBuffer
			, uint32_t index )const;
		void doRecordMultiToSingle( RecordContext & context
			, VkCommandBuffer commandBuffer
			, uint32_t index )const;
		void doRecordSingleToMulti( RecordContext & context
			, VkCommandBuffer commandBuffer
			, uint32_t index )const;

	private:
		VkExtent3D m_copySize;
		ImageLayout m_finalOutputLayout;
	};
}
