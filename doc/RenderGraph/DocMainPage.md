RenderGraph {#mainpage}
===========

RenderGraph handles Vulkan render passes, resource barriers and image layout
transitions for you. You describe your passes and the resources each one reads
and writes. The library works out the execution order and the synchronisation,
then builds a graph you can record and submit to a queue.

All the library's symbols live in the `crg` namespace.

Overview
--------

Working with RenderGraph has two phases.

**1. Description** (no Vulkan objects are created yet)

- A crg::ResourceHandler owns the description of every image and buffer, and later
  the Vulkan objects created for them. It can be shared by several graphs.
- A crg::FrameGraph registers resources (crg::ImageData, crg::ImageViewData,
  crg::BufferData, crg::BufferViewData), which yield lightweight ids
  (crg::ImageId, crg::ImageViewId, crg::BufferId, crg::BufferViewId).
- crg::FrameGraph::createPass creates a crg::FramePass. The pass declares its
  attachments: sampled images, storage buffers, colour and depth targets, transfer
  sources and destinations, and so on. See crg::Attachment. Each pass also gets a
  crg::RunnablePassCreator callback, which creates the object that records its
  commands.
- Passes can be organised into crg::FramePassGroup instances, which can be nested.
- Graphs can depend on other graphs (crg::FrameGraph::addDependency), so that the
  final resource states of one graph are the initial states of the next one.

**2. Execution**

- crg::FrameGraph::compile takes a crg::GraphContext, which wraps the Vulkan device
  and its function pointers. It builds the pass dependency graph (crg::GraphNode)
  and returns a crg::RunnableGraph.
- The crg::RunnableGraph calls each pass's creator to get a crg::RunnablePass,
  creates the Vulkan resources, and records the command buffers with the required
  barriers and layout transitions (crg::RunnableGraph::record).
- crg::RunnableGraph::run submits the recorded work to a queue and returns the
  semaphores to wait on.

Frames in flight
----------------

By default, crg::RunnableGraph::run waits for the graph's previous submission to
complete before it records the next one. To let the CPU record up to N frames ahead
of the GPU, set crg::GraphContext::maxFramesInFlight before compiling the graphs,
or call `crg::FrameGraph::compile( context, N )` for a single graph.

- Each frame in flight has its own command buffer, fence and signal semaphore.
  crg::RunnableGraph::run only waits for the submission that last used the current
  slot, then moves on to the next one.
- crg::RunnableGraph::getFrameIndex gives the slot the next record or run will use.
  crg::RunnableGraph::getFence returns the last submitted frame's fence, and
  `getFence( index )` returns a given slot's fence.
- Objects released through crg::GraphContext::delQueue are destroyed once the GPU
  is done with the frames that may still use them.
- crg::RunnableGraph::waitIdle waits for every submitted frame. The destructor calls
  it. Call it yourself before you destroy or change resources that frames still in
  flight may use.
- The graph doesn't duplicate resources that the host writes every frame, such as
  mapped uniform buffers. Use crg::RunnableGraph::getFrameIndex to pick the
  per-frame copy.
- crg::FramePassTimer::retrieveGpuTime returns the GPU time of the frame recorded
  N frames ago, which is already complete, so reading it doesn't stall the CPU.

~~~{.cpp}
context.maxFramesInFlight = 2u;
auto runnable = graph.compile( context );

while ( rendering )
{
	updateUniforms( uniformBuffers[runnable->getFrameIndex()] );
	auto toWait = runnable->run( queue );
	present( toWait );
}

runnable->waitIdle();
~~~

Ready-made runnable passes
--------------------------

The `RenderGraph/RunnablePasses` folder provides common crg::RunnablePass
implementations:

| Pass                       | Purpose                                                    |
|----------------------------|------------------------------------------------------------|
| crg::RenderQuad            | Full-screen quad rendering, configured with a builder.     |
| crg::RenderMesh            | Mesh rendering, configured with a builder.                 |
| crg::RenderPass            | Base class for custom passes that use a Vulkan render pass. |
| crg::ComputePass           | Compute shader dispatch.                                   |
| crg::ImageCopy             | Image to image copy.                                       |
| crg::ImageBlit             | Image to image blit.                                       |
| crg::BufferCopy            | Buffer to buffer copy.                                     |
| crg::BufferToImageCopy     | Buffer to image copy.                                      |
| crg::ImageToBufferCopy     | Image to buffer copy.                                      |
| crg::GenerateMipmaps       | Mip chain generation by successive blits.                  |

Example
-------

~~~{.cpp}
#include <RenderGraph/FrameGraph.hpp>
#include <RenderGraph/GraphContext.hpp>
#include <RenderGraph/ResourceHandler.hpp>
#include <RenderGraph/RunnableGraph.hpp>
#include <RenderGraph/RunnablePasses/BufferToImageCopy.hpp>

void example( crg::GraphContext & context, VkQueue queue )
{
	crg::ResourceHandler handler;
	crg::FrameGraph graph{ handler, "Example" };

	// Describe the resources.
	auto image = graph.createImageId( crg::ImageData{ "image"
		, crg::ImageCreateFlags{}
		, crg::ImageType::e2D
		, crg::PixelFormat::eR16G16B16A16_SFLOAT
		, crg::Extent3D{ 1024u, 1024u, 1u }
		, crg::ImageUsageFlags::eTransferDst | crg::ImageUsageFlags::eSampled } );
	auto imagev = graph.createViewId( crg::ImageViewData{ "imagev"
		, image
		, crg::ImageViewCreateFlags{}
		, crg::ImageViewType::e2D
		, crg::PixelFormat::eR16G16B16A16_SFLOAT
		, crg::ImageSubresourceRange{ crg::ImageAspectFlags::eColor, 0u, 1u, 0u, 1u } } );
	auto buffer = graph.createBufferId( crg::BufferData{ "buffer"
		, crg::BufferCreateFlags{}
		, 1024u * 1024u * 8u
		, crg::BufferUsageFlags::eTransferSrc } );
	auto bufferv = graph.createViewId( crg::BufferViewData{ "bufferv"
		, buffer
		, crg::BufferSubresourceRange{ 0u, 1024u * 1024u * 8u } } );

	// Describe a pass that uploads the buffer into the image.
	auto & upload = graph.createPass( "Upload"
		, []( crg::FramePass const & pass
			, crg::GraphContext & ctx
			, crg::RunnableGraph & runGraph )
		{
			return std::make_unique< crg::BufferToImageCopy >( pass, ctx, runGraph
				, crg::Offset3D{}, crg::Extent3D{ 1024u, 1024u, 1u } );
		} );
	upload.addInputTransfer( crg::Attachment::createDefault( bufferv ) );
	upload.addOutputTransferImage( imagev );

	// Build, record and submit.
	auto runnable = graph.compile( context );
	runnable->record();
	runnable->run( queue );
}
~~~

Debugging
---------

- crg::dot::displayTransitions exports the graph's passes and the transitions between
  them in Graphviz `dot` format.
- crg::Logger lets you redirect the library's trace, debug, info, warning and
  error messages.
- crg::FramePassTimer measures each pass's CPU and GPU time.
