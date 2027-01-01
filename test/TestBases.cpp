#include "Common.hpp"

#include <RenderGraph/FrameGraph.hpp>
#include <RenderGraph/FramePassTimer.hpp>
#include <RenderGraph/ImageData.hpp>
#include <RenderGraph/Log.hpp>
#include <RenderGraph/ResourceHandler.hpp>
#include <RenderGraph/RunnableGraph.hpp>
#include <RenderGraph/RunnablePass.hpp>
#include <RenderGraph/RunnablePasses/GenerateMipmaps.hpp>
#include <RenderGraph/RunnablePasses/RenderMeshConfig.hpp>

#include <set>
#include <sstream>
#include <thread>
#include <vector>

namespace
{
	crg::GraphContext & getContext()
	{
		return test::getDummyContext();
	}
}

TEST( Bases, BaseFuncs )
{
	testBegin( "testBaseFuncs" )
	crg::ResourceHandler handler;
	auto image = handler.createImageId( test::createImage( "image", crg::PixelFormat::eR16G16B16A16_SFLOAT, 8u, 6u ) );
	auto view = handler.createViewId( test::createView( "view", image, crg::PixelFormat::eR16G16B16A16_SFLOAT, 4u, 2u, 2u, 3u ) );
	getMipExtent( view );
	auto type = getImageType( image );
	check( getImageType( view ) == type )
	check( getImageViewType( view ) == view.data->info.viewType )
	check( getImageCreateFlags( view ) == getImageCreateFlags( image ) )
	check( getMipLevels( image ) == 8u )
	check( getMipLevels( view ) == 2u )
	check( getArrayLayers( image ) == 6u )
	check( getArrayLayers( view ) == 3u )
	check( crg::getAccessMask( crg::ImageLayout::ePresentSrc ) == crg::AccessFlags::eMemoryRead )
	check( crg::getAccessMask( crg::ImageLayout::eSharedPresent ) == crg::AccessFlags::eMemoryRead )
	check( crg::getAccessMask( crg::ImageLayout::eColorAttachment ) == crg::AccessFlags::eColorAttachmentWrite )
	check( crg::getAccessMask( crg::ImageLayout::eDepthStencilAttachment ) == crg::AccessFlags::eDepthStencilAttachmentWrite )
	check( crg::getAccessMask( crg::ImageLayout::eDepthStencilReadOnly ) == crg::AccessFlags::eDepthStencilAttachmentRead )
	check( crg::getAccessMask( crg::ImageLayout::eShaderReadOnly ) == crg::AccessFlags::eShaderRead )
	check( crg::getAccessMask( crg::ImageLayout::eTransferSrc ) == crg::AccessFlags::eTransferRead )
	check( crg::getAccessMask( crg::ImageLayout::eTransferDst ) == crg::AccessFlags::eTransferWrite )
	check( crg::getAccessMask( crg::ImageLayout::eDepthReadOnlyStencilAttachment ) == ( crg::AccessFlags::eDepthStencilAttachmentRead | crg::AccessFlags::eDepthStencilAttachmentWrite ) )
	check( crg::getAccessMask( crg::ImageLayout::eDepthAttachmentStencilReadOnly ) == ( crg::AccessFlags::eDepthStencilAttachmentRead | crg::AccessFlags::eDepthStencilAttachmentWrite ) )
#ifdef VK_NV_shading_rate_image
	check( crg::getAccessMask( crg::ImageLayout::eFragmentShadingRateAttachment ) == crg::AccessFlags::eFragmentShadingRateAttachmentRead )
	check( crg::getPipelineState( crg::PipelineStageFlags::eFragmentShadingRateAttachment ).access == crg::AccessFlags::eFragmentShadingRateAttachmentRead )
	check( crg::getStageMask( crg::ImageLayout::eFragmentShadingRateAttachment ) == crg::PipelineStageFlags::eFragmentShadingRateAttachment )
#endif
#ifdef VK_EXT_fragment_density_map
	check( crg::getAccessMask( crg::ImageLayout::eFragmentDensityMap ) == crg::AccessFlags::eFragmentDensityMapRead )
	check( crg::getStageMask( crg::ImageLayout::eFragmentDensityMap ) == crg::PipelineStageFlags::eFragmentShader )
#endif

	check( crg::getPipelineState( crg::PipelineStageFlags::eBottomOfPipe ).access == crg::AccessFlags::eMemoryRead )
	check( crg::getPipelineState( crg::PipelineStageFlags::eColorAttachmentOutput ).access == ( crg::AccessFlags::eColorAttachmentWrite | crg::AccessFlags::eColorAttachmentRead ) )
	check( crg::getPipelineState( crg::PipelineStageFlags::eLateFragmentTests ).access == ( crg::AccessFlags::eDepthStencilAttachmentWrite | crg::AccessFlags::eDepthStencilAttachmentRead ) )
	check( crg::getPipelineState( crg::PipelineStageFlags::eFragmentShader ).access == crg::AccessFlags::eShaderRead )
	check( crg::getPipelineState( crg::PipelineStageFlags::eTransfer ).access == ( crg::AccessFlags::eTransferRead | crg::AccessFlags::eTransferWrite ) )
	check( crg::getPipelineState( crg::PipelineStageFlags::eComputeShader ).access == crg::AccessFlags::eShaderRead )

	check( crg::getStageMask( crg::ImageLayout::eUndefined ) == crg::PipelineStageFlags::eHost )
	check( crg::getStageMask( crg::ImageLayout::eGeneral ) == crg::PipelineStageFlags::eBottomOfPipe )
	check( crg::getStageMask( crg::ImageLayout::ePresentSrc ) == crg::PipelineStageFlags::eBottomOfPipe )
	check( crg::getStageMask( crg::ImageLayout::eSharedPresent ) == crg::PipelineStageFlags::eBottomOfPipe )
	check( crg::getStageMask( crg::ImageLayout::eDepthStencilReadOnly ) == crg::PipelineStageFlags::eLateFragmentTests )
	check( crg::getStageMask( crg::ImageLayout::eDepthReadOnlyStencilAttachment ) == crg::PipelineStageFlags::eLateFragmentTests )
	check( crg::getStageMask( crg::ImageLayout::eDepthAttachmentStencilReadOnly ) == crg::PipelineStageFlags::eLateFragmentTests )
	check( crg::getStageMask( crg::ImageLayout::eDepthStencilAttachment ) == crg::PipelineStageFlags::eLateFragmentTests )
	check( crg::getStageMask( crg::ImageLayout::eColorAttachment ) == crg::PipelineStageFlags::eColorAttachmentOutput )
	check( crg::getStageMask( crg::ImageLayout::eShaderReadOnly ) == crg::PipelineStageFlags::eFragmentShader )
	check( crg::getStageMask( crg::ImageLayout::eTransferSrc ) == crg::PipelineStageFlags::eTransfer )
	check( crg::getStageMask( crg::ImageLayout::eTransferDst ) == crg::PipelineStageFlags::eTransfer )

	for ( uint32_t i = 0; i <= uint32_t( crg::PixelFormat::eASTC_12x12_SRGB_BLOCK ); ++i )
		checkNoThrow( getName( crg::PixelFormat( i ) ) )

	for ( uint32_t i = 0; i <= uint32_t( crg::FilterMode::eLinear ); ++i )
		checkNoThrow( getName( crg::FilterMode( i ) ) )

	for ( uint32_t i = 0; i <= uint32_t( crg::MipmapMode::eLinear ); ++i )
		checkNoThrow( getName( crg::MipmapMode( i ) ) )

	for ( uint32_t i = 0; i <= uint32_t( crg::WrapMode::eMirrorClampToEdge ); ++i )
		checkNoThrow( getName( crg::WrapMode( i ) ) )

	auto vb1 = crg::VertexBuffer{ handler.createViewId( test::createView( "vtx1", handler.createBufferId( test::createBuffer( "vtx1" ) ) ) ) };
	auto vb2 = crg::VertexBuffer{ handler.createViewId( test::createView( "vtx2", handler.createBufferId( test::createBuffer( "vtx2" ) ) ) ) };
	vb2 = std::move( vb1 );
	vb1 = vb2;
	crg::VertexBuffer vb3{ vb1 };
	crg::VertexBuffer vb4{ std::move( vb1 ) };

	crg::GetIndexCountCallback cb0;
	crg::GetIndexCountCallback cb1;
	cb1 = cb0;

	testEnd()
}

TEST( Bases, ClearValues )
{
	testBegin( "testClearValues" )
	crg::ClearColorValue clearColorInt32{ std::array< int32_t, 4u >{ 1, 2, 3, 4 } };
	crg::ClearColorValue clearColorUInt32{ std::array< uint32_t, 4u >{ 1u, 2u, 3u, 4u } };
	crg::ClearColorValue clearColorFloat32{ std::array< float, 4u >{ 1.0f, 2.0f, 3.0f, 4.0f } };
	crg::ClearDepthStencilValue clearDepthStencil{ 1.0f, 255u };

	checkNoThrow( getClearDepthStencilValue( crg::ClearValue{ clearColorFloat32 } ) )
	checkNoThrow( getClearColorValue( crg::ClearValue{ clearDepthStencil } ) )
	checkNoThrow( getClearColorValue( crg::ClearValue{ clearColorFloat32 } ) )
	checkNoThrow( getClearDepthStencilValue( crg::ClearValue{ clearDepthStencil } ) )
	checkNoThrow( convert( crg::ClearValue{ clearColorFloat32 } ) )
	checkNoThrow( convert( crg::ClearValue{ clearDepthStencil } ) )
	check( clearColorFloat32.isFloat32() )
	check( !clearColorFloat32.isInt32() )
	check( !clearColorFloat32.isUInt32() )
	check( !clearColorUInt32.isFloat32() )
	check( !clearColorUInt32.isInt32() )
	check( clearColorUInt32.isUInt32() )
	check( !clearColorInt32.isFloat32() )
	check( clearColorInt32.isInt32() )
	check( !clearColorInt32.isUInt32() )
	check( crg::ClearValue{ clearColorFloat32 }.isColor() )
	check( !crg::ClearValue{ clearColorFloat32 }.isDepthStencil() )
	check( !crg::ClearValue{ clearDepthStencil }.isColor() )
	check( crg::ClearValue{ clearDepthStencil }.isDepthStencil() )
	{
		auto vkClearColorFloat32 = crg::convert( clearColorFloat32 );
		for ( uint32_t i = 0; i < 4u; ++i )
			check( vkClearColorFloat32.float32[i] == clearColorFloat32.float32()[i] )
	}
	{
		auto vkClearColorFloat32 = crg::convert( crg::ClearValue{ clearColorFloat32 } );
		for ( uint32_t i = 0; i < 4u; ++i )
			check( vkClearColorFloat32.color.float32[i] == clearColorFloat32.float32()[i] )
	}
	{
		auto vkClearColorInt32 = crg::convert( clearColorInt32 );
		for ( uint32_t i = 0; i < 4u; ++i )
			check( vkClearColorInt32.int32[i] == clearColorInt32.int32()[i] )
	}
	{
		auto vkClearColorInt32 = crg::convert( crg::ClearValue{ clearColorInt32 } );
		for ( uint32_t i = 0; i < 4u; ++i )
			check( vkClearColorInt32.color.int32[i] == clearColorInt32.int32()[i] )
	}
	{
		auto vkClearColorUInt32 = crg::convert( clearColorUInt32 );
		for ( uint32_t i = 0; i < 4u; ++i )
			check( vkClearColorUInt32.uint32[i] == clearColorUInt32.uint32()[i] )
	}
	{
		auto vkClearColorUInt32 = crg::convert( crg::ClearValue{ clearColorUInt32 } );
		for ( uint32_t i = 0; i < 4u; ++i )
			check( vkClearColorUInt32.color.uint32[i] == clearColorUInt32.uint32()[i] )
	}
	{
		auto vkClearDepthStencil = crg::convert( clearDepthStencil );
		check( vkClearDepthStencil.depth == clearDepthStencil.depth )
		check( vkClearDepthStencil.stencil == clearDepthStencil.stencil )
	}
	{
		auto vkClearDepthStencil = crg::convert( crg::ClearValue{ clearDepthStencil } );
		check( vkClearDepthStencil.depthStencil.depth == clearDepthStencil.depth )
		check( vkClearDepthStencil.depthStencil.stencil == clearDepthStencil.stencil )
	}

	testEnd()
}

TEST( Bases, Signal )
{
	testBegin( "testSignal" )
	{
		using DummyFunc = std::function< void() >;
		using OnDummy = crg::Signal< DummyFunc >;
		OnDummy onDummy;

		auto connection = onDummy.connect( []()
			{
				// Nothing to do here...
			} );
		onDummy();
		connection.disconnect();
		onDummy();
		connection = onDummy.connect( []()
			{
				// Nothing to do here...
			} );
		onDummy();
		connection = onDummy.connect( []()
			{
				// Nothing to do here...
			} );
		onDummy();
		auto connection2 = onDummy.connect( []()
			{
				// Nothing to do here...
			} );
		onDummy();
	}
	{
		using DummyFunc = std::function< void() >;
		using OnDummy = crg::Signal< DummyFunc >;
		auto onDummy = std::make_unique< OnDummy >();

		auto connection = onDummy->connect( []()
			{
				// Nothing to do here...
			} );
		( *onDummy )();
		auto connection2 = onDummy->connect( []()
			{
				// Nothing to do here...
			} );
		( *onDummy )();

		onDummy.reset();
	}
	{
		using DummyFunc = std::function< void( bool ) >;
		using OnDummy = crg::Signal< DummyFunc >;
		using OnDummyConnection = crg::SignalConnection< OnDummy >;
		auto onDummy = std::make_unique< OnDummy >();
		OnDummyConnection tmpConn;

		auto connection = onDummy->connect( []( bool )
			{
				// Nothing to do here...
			} );
		( *onDummy )( false );
		auto connection2 = onDummy->connect( [&tmpConn, &onDummy]( bool )
			{
				tmpConn = onDummy->connect( []( bool )
					{
						// Nothing to do here...
					} );
			} );
		( *onDummy )( true );

		onDummy.reset();
	}
	testEnd()
}

TEST( Bases, Exception )
{
	testBegin( "testException" )
	try
	{
		CRG_Exception( "Coin !!" );
	}
	catch ( crg::Exception & exc )
	{
		crg::Logger::logInfo( exc.what() );
	}
	testEnd()
}

TEST( Bases, Fence )
{
	testBegin( "testFence" )
	auto & context = getContext();
	{
		crg::Fence fence{ context, "test", {} };
		fence.reset();
		fence.wait( 0xFFFFFFFFFFFFFFFFULL );
		fence.reset();
	}
	testEnd()
}

namespace
{
	uint32_t g_lastReadQuery = ~0u;
	uint32_t g_readQueryCount = 0u;
}

TEST( Bases, FramePassTimerFramesInFlight )
{
	testBegin( "testFramePassTimerFramesInFlight" )
	auto & context = getContext();
	auto save = context.vkGetQueryPoolResults;
	context.vkGetQueryPoolResults = PFN_vkGetQueryPoolResults( []( VkDevice, VkQueryPool, uint32_t firstQuery, uint32_t, size_t, void *, VkDeviceSize, VkQueryResultFlags )
		{
			g_lastReadQuery = firstQuery;
			++g_readQueryCount;
			return VK_SUCCESS;
		} );
	auto frame = []( crg::FramePassTimer & timer )
		{
			timer.beginPass( VkCommandBuffer{}, "test", 0u );
			timer.endPass( VkCommandBuffer{} );
			timer.notifyPassRender();
		};
	{
		// One frame in flight: the last recorded frame is read.
		crg::FramePassTimer timer{ context, "test1", crg::TimerScope::eUpdate };
		g_readQueryCount = 0u;
		frame( timer );
		timer.retrieveGpuTime();
		checkEqual( g_readQueryCount, 1u )
		checkEqual( g_lastReadQuery, 2u )
		frame( timer );
		timer.retrieveGpuTime();
		checkEqual( g_readQueryCount, 2u )
		checkEqual( g_lastReadQuery, 4u )
	}
	{
		// Three frames in flight: the frame recorded three frames ago is read, nothing before.
		crg::FramePassTimer timer{ context, "test3", crg::TimerScope::eUpdate, 3u };
		g_readQueryCount = 0u;

		for ( uint32_t i = 0u; i < 3u; ++i )
		{
			frame( timer );
			timer.retrieveGpuTime();
			checkEqual( g_readQueryCount, 0u )
		}

		frame( timer );
		timer.retrieveGpuTime();
		checkEqual( g_readQueryCount, 1u )
		checkEqual( g_lastReadQuery, 2u )
		frame( timer );
		timer.retrieveGpuTime();
		checkEqual( g_readQueryCount, 2u )
		checkEqual( g_lastReadQuery, 4u )
	}
	context.vkGetQueryPoolResults = save;
	testEnd()
}

TEST( Bases, FramePassTimer )
{
	testBegin( "testFramePassTimer" )
	crg::ResourceHandler handler;
	crg::FrameGraph graph{ handler, testCounts.testName };
	crg::RunnablePass * runPass{};
	auto buffer = graph.createBufferId( test::createBuffer( "buffer" ) );
	auto bufferv = graph.createViewId( test::createView( "bufferv", buffer ) );
	auto & testPass = graph.createPass( "Mesh"
		, [&testCounts, &runPass]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
			auto res = createDummy( testCounts
				, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader );
			runPass = res.get();
			return res;
		} );
	testPass.addClearableOutputStorageBuffer( bufferv, 1u );

	crg::FramePassNode node1{ testPass };
	crg::FramePassNode node2{ testPass };
	node2 = std::move( node1 );

	checkThrow( crg::checkVkResult( VK_ERROR_VALIDATION_FAILED_EXT, std::string{ "Test" } ), crg::Exception )
	auto runnable = graph.compile( getContext() );
	test::checkRunnable( testCounts, runnable );
	{
		auto & timer = runPass->getTimer();
		auto save = timer.getCpuTime();
		{
			auto block = timer.start();
			std::this_thread::sleep_for( std::chrono::milliseconds{ 10u } );
		}
		timer.retrieveGpuTime();
		auto end = timer.getCpuTime();
		auto total = ( end - save ) + timer.getGpuTime();
		check( total >= std::chrono::milliseconds{ 10u } )
		timer.reset();
		check( timer.getCpuTime() >= std::chrono::milliseconds{ 0u } )
		check( timer.getGpuTime() >= std::chrono::milliseconds{ 0u } )
	}
	{
		crg::FramePassTimer timer{ getContext(), "test", crg::TimerScope::eUpdate };
		auto save = timer.getCpuTime();
		{
			auto block = std::make_unique< crg::FramePassTimerBlock >( timer.start() );
			std::this_thread::sleep_for( std::chrono::milliseconds{ 10u } );
			block.reset();
		}
		timer.retrieveGpuTime();
		auto end = timer.getCpuTime();
		auto total = ( end - save ) + timer.getGpuTime();
		check( total >= std::chrono::milliseconds{ 10u } )
		timer.reset();
		check( timer.getCpuTime() >= std::chrono::milliseconds{ 0u } )
		check( timer.getGpuTime() >= std::chrono::milliseconds{ 0u } )
	}
	{
		auto timer = std::make_unique< crg::FramePassTimer >( getContext(), "test", crg::TimerScope::eUpdate );
		auto connection = timer->onDestroy.connect( []( crg::FramePassTimer const & thisTimer )
			{
				if ( thisTimer.getScope() == crg::TimerScope::eUpdate )
				{
					CRG_Exception( "WTF???" );
				}
			} );
		timer.reset();
	}
	testEnd()
}

TEST( Bases, ImplicitActions )
{
	testBegin( "testImplicitActions" )
	crg::ResourceHandler handler;
	crg::FrameGraph graph{ handler, testCounts.testName };
	auto depth1 = graph.createImageId( test::createImage( "depth1", crg::PixelFormat::eD32_SFLOAT_S8_UINT ) );
	auto depth1v = graph.createViewId( test::createView( "depth1v", depth1, crg::PixelFormat::eD32_SFLOAT_S8_UINT, 0u, 1u, 0u, 1u ) );
	auto depth2 = graph.createImageId( test::createImage( "depth2", crg::PixelFormat::eD32_SFLOAT_S8_UINT ) );
	auto depth2v = graph.createViewId( test::createView( "depth2v", depth2, crg::PixelFormat::eD32_SFLOAT_S8_UINT, 0u, 1u, 0u, 1u ) );
	auto colour1 = graph.createImageId( test::createImage( "colour1", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colour1v = graph.createViewId( test::createView( "colour1v", colour1, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	auto colour2 = graph.createImageId( test::createImage( "colour2", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colour2v = graph.createViewId( test::createView( "colour2v", colour2, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	auto colour3 = graph.createImageId( test::createImage( "colour3", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colour3v = graph.createViewId( test::createView( "colour3v", colour3, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	auto colour4 = graph.createImageId( test::createImage( "colour4", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colour4v = graph.createViewId( test::createView( "colour4v", colour4, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	auto buffer1 = graph.createBufferId( test::createBuffer( "buffer1" ) );
	auto buffer1v = graph.createViewId( test::createView( "buffer1v", buffer1 ) );
	auto buffer2 = graph.createBufferId( test::createBuffer( "buffer2" ) );
	auto buffer2v = graph.createViewId( test::createView( "buffer2v", buffer2 ) );
	auto buffer3 = graph.createBufferId( test::createBuffer( "buffer3" ) );
	auto buffer3v = graph.createViewId( test::createView( "buffer3v", buffer3 ) );
	auto buffer4 = graph.createBufferId( test::createBuffer( "buffer4" ) );
	auto buffer4v = graph.createViewId( test::createView( "buffer4v", buffer4 ) );
	auto buffer5 = graph.createBufferId( test::createBuffer( "buffer5", 2u ) );
	auto buffer5v = graph.createViewId( test::createView( "buffer5v", buffer5 ) );
	auto buffer6 = graph.createBufferId( test::createBuffer( "buffer6", 2u ) );
	auto buf6 = handler.createBuffer( getContext(), buffer6 ).resource;
	buf6->resize( buf6->getMaxSize() );
	buf6->update();
	auto buffer6v = graph.createViewId( test::createView( "buffer6v", buffer6, crg::PixelFormat::eUNDEFINED, buf6->getAllocatedPageCount() ) );
	auto & testPass1 = graph.createPass( "Mesh"
		, [&testCounts, depth2v, colour1v, colour2v, colour3v, colour4v, buffer1v, buffer2v, buffer3v, buffer4v, buffer5v, buffer6v]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
			auto depthIt = framePass.getTargets().begin();
			auto colourIt = std::next( depthIt );
			auto extent3D = getExtent( colour2v );
			auto extent2D = crg::Extent2D{ extent3D.width, extent3D.height };
			return createDummy( testCounts
				, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader
				, test::checkDummy
				, 0u
				, false
				, crg::ru::Config{}
					.implicitAction( ( *depthIt )->view(), crg::RecordContext::clearAttachment( **depthIt, crg::ImageLayout::eDepthStencilAttachment ) )
					.implicitAction( depth2v, crg::RecordContext::clearAttachment( depth2v, crg::ClearDepthStencilValue{}, crg::ImageLayout::eDepthStencilAttachment ) )
					.implicitAction( ( *colourIt )->view(), crg::RecordContext::clearAttachment( **colourIt ) )
					.implicitAction( colour4v, crg::RecordContext::clearAttachment( colour4v, crg::ClearColorValue{}, crg::ImageLayout::eShaderReadOnly ) )
					.implicitAction( colour2v, crg::RecordContext::blitImage( colour1v, colour2v, { {}, extent2D }, { {}, extent2D }, crg::FilterMode::eLinear, crg::ImageLayout::eShaderReadOnly ) )
					.implicitAction( colour3v, crg::RecordContext::copyImage( colour2v, colour3v, extent2D, crg::ImageLayout::eShaderReadOnly ) )
					.implicitAction( buffer1v, crg::RecordContext::clearBuffer( buffer1v, { crg::AccessFlags::eShaderWrite, crg::PipelineStageFlags::eFragmentShader } ) )
					.implicitAction( buffer2v, crg::RecordContext::clearBuffer( buffer2v, 18u, { crg::AccessFlags::eShaderWrite, crg::PipelineStageFlags::eFragmentShader } ) )
					.implicitAction( buffer3v, crg::RecordContext::copyBuffer( buffer1v, buffer3v, 0u, 0u, 48u, { crg::AccessFlags::eShaderWrite, crg::PipelineStageFlags::eFragmentShader } ) )
					.implicitAction( buffer4v, crg::RecordContext::copyBuffer( buffer4v, buffer4v, 0u, 48u, 48u, { crg::AccessFlags::eShaderWrite, crg::PipelineStageFlags::eFragmentShader } ) )
					.implicitAction( buffer5v, crg::RecordContext::copyBuffer( buffer1v, buffer5v, 0u, 0u, getSize( buffer5v ), { crg::AccessFlags::eShaderWrite, crg::PipelineStageFlags::eFragmentShader } ) )
					.implicitAction( buffer6v, crg::RecordContext::copyBuffer( buffer1v, buffer6v, 0u, 0u, getSize( buffer6v ), { crg::AccessFlags::eShaderWrite, crg::PipelineStageFlags::eFragmentShader } ) ) );
		} );
	auto depth1a = testPass1.addOutputDepthStencilTarget( depth1v );
	auto colour1a = testPass1.addOutputColourTarget( colour1v );
	auto colour2a = testPass1.addOutputColourTarget( colour2v );
	auto colour3a = testPass1.addOutputColourTarget( colour3v );
	auto colour4a = testPass1.addOutputColourTarget( colour4v );
	auto depth2a = testPass1.addOutputStorageImage( depth2v, 0u );
	auto buffer2a = testPass1.addOutputStorageBuffer( buffer2v, 1 );
	auto buffer3a = testPass1.addOutputStorageBuffer( buffer3v, 2 );
	auto buffer4a = testPass1.addOutputStorageBuffer( buffer4v, 3 );
	auto buffer1a = testPass1.addOutputStorageBuffer( buffer1v, 4 );
	auto buffer5a = testPass1.addOutputStorageBuffer( buffer5v, 5 );
	auto buffer6a = testPass1.addOutputStorageBuffer( buffer6v, 6 );

	auto & testPass2 = graph.createPass( "Pass"
		, [&testCounts]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
			return createDummy( testCounts
				, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader
				, test::checkDummy
				, 0u );
		} );
	testPass2.addInOutDepthStencilTarget( *depth1a );
	testPass2.addInOutColourTarget( *colour1a );
	testPass2.addInOutColourTarget( *colour2a );
	testPass2.addInOutColourTarget( *colour3a );
	testPass2.addInOutColourTarget( *colour4a );
	testPass2.addInOutStorage( *depth2a, 0u );
	testPass2.addInOutStorage( *buffer2a, 1 );
	testPass2.addInOutStorage( *buffer3a, 2 );
	testPass2.addInOutStorage( *buffer4a, 3 );
	testPass2.addInOutStorage( *buffer1a, 4 );
	testPass2.addInOutStorage( *buffer5a, 5 );
	testPass2.addInOutStorage( *buffer6a, 6 );

	auto runnable = graph.compile( getContext() );
	test::checkRunnable( testCounts, runnable );
	testEnd()
}

TEST( Bases, PrePassActions )
{
	testBegin( "testPrePassActions" )
	crg::ResourceHandler handler;
	crg::FrameGraph graph{ handler, testCounts.testName };
	auto depth1 = graph.createImageId( test::createImage( "depth1", crg::PixelFormat::eD32_SFLOAT_S8_UINT ) );
	auto depth1v = graph.createViewId( test::createView( "depth1v", depth1, crg::PixelFormat::eD32_SFLOAT_S8_UINT, 0u, 1u, 0u, 1u ) );
	auto depth2 = graph.createImageId( test::createImage( "depth2", crg::PixelFormat::eD32_SFLOAT_S8_UINT ) );
	auto depth2v = graph.createViewId( test::createView( "depth2v", depth2, crg::PixelFormat::eD32_SFLOAT_S8_UINT, 0u, 1u, 0u, 1u ) );
	auto colour1 = graph.createImageId( test::createImage( "colour1", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colour1v = graph.createViewId( test::createView( "colour1v", colour1, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	auto colour2 = graph.createImageId( test::createImage( "colour2", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colour2v = graph.createViewId( test::createView( "colour2v", colour2, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	auto colour3 = graph.createImageId( test::createImage( "colour3", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colour3v = graph.createViewId( test::createView( "colour3v", colour3, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	auto colour4 = graph.createImageId( test::createImage( "colour4", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colour4v = graph.createViewId( test::createView( "colour4v", colour4, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	auto & testPass1 = graph.createPass( "Mesh"
		, [&testCounts, depth2v, colour1v, colour2v, colour3v, colour4v]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
			auto depthIt = framePass.getTargets().begin();
			auto colourIt = std::next( depthIt );
			auto extent3D = getExtent( colour2v );
			auto extent2D = crg::Extent2D{ extent3D.width, extent3D.height };
			return createDummy( testCounts
				, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader
				, test::checkDummy
				, crg::ru::Config{}
					.prePassAction( crg::RecordContext::clearAttachment( **depthIt, crg::ImageLayout::eDepthStencilAttachment ) )
					.prePassAction( crg::RecordContext::clearAttachment( depth2v, crg::ClearDepthStencilValue{}, crg::ImageLayout::eDepthStencilAttachment ) )
					.prePassAction( crg::RecordContext::clearAttachment( **colourIt ) )
					.prePassAction( crg::RecordContext::clearAttachment( colour4v, crg::ClearColorValue{} ) )
					.prePassAction( crg::RecordContext::blitImage( colour1v, colour2v, { {}, extent2D }, { {}, extent2D }, crg::FilterMode::eLinear, crg::ImageLayout::eShaderReadOnly ) )
					.prePassAction( crg::RecordContext::copyImage( colour2v, colour3v, extent2D, crg::ImageLayout::eShaderReadOnly ) ) );
		} );
	auto depth1a = testPass1.addOutputDepthStencilTarget( depth1v );
	auto colour1a = testPass1.addOutputColourTarget( colour1v );
	auto colour2a = testPass1.addOutputColourTarget( colour2v );
	auto colour3a = testPass1.addOutputColourTarget( colour3v );
	auto colour4a = testPass1.addOutputColourTarget( colour4v );
	auto depth2a = testPass1.addOutputStorageImage( depth2v, 0u );

	auto & testPass2 = graph.createPass( "Pass"
		, [&testCounts]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
			return createDummy( testCounts
				, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader
				, test::checkDummy
				, 0u );
		} );
	testPass2.addInOutDepthStencilTarget( *depth1a );
	testPass2.addInOutColourTarget( *colour1a );
	testPass2.addInOutColourTarget( *colour2a );
	testPass2.addInOutColourTarget( *colour3a );
	testPass2.addInOutColourTarget( *colour4a );
	testPass2.addInOutStorage( *depth2a, 0u );

	auto runnable = graph.compile( getContext() );
	test::checkRunnable( testCounts, runnable );
	testEnd()
}

TEST( Bases, PostPassActions )
{
	testBegin( "testPrePassActions" )
	crg::ResourceHandler handler;
	crg::FrameGraph graph{ handler, testCounts.testName };
	auto depth1 = graph.createImageId( test::createImage( "depth1", crg::PixelFormat::eD32_SFLOAT_S8_UINT ) );
	auto depth1v = graph.createViewId( test::createView( "depth1v", depth1, crg::PixelFormat::eD32_SFLOAT_S8_UINT, 0u, 1u, 0u, 1u ) );
	auto depth2 = graph.createImageId( test::createImage( "depth2", crg::PixelFormat::eD32_SFLOAT_S8_UINT ) );
	auto depth2v = graph.createViewId( test::createView( "depth2v", depth2, crg::PixelFormat::eD32_SFLOAT_S8_UINT, 0u, 1u, 0u, 1u ) );
	auto colour1 = graph.createImageId( test::createImage( "colour1", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colour1v = graph.createViewId( test::createView( "colour1v", colour1, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	auto colour2 = graph.createImageId( test::createImage( "colour2", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colour2v = graph.createViewId( test::createView( "colour2v", colour2, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	auto colour3 = graph.createImageId( test::createImage( "colour3", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colour3v = graph.createViewId( test::createView( "colour3v", colour3, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	auto colour4 = graph.createImageId( test::createImage( "colour4", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colour4v = graph.createViewId( test::createView( "colour4v", colour4, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	crg::RunnablePass const * runPass{};
	auto & testPass1 = graph.createPass( "Mesh"
		, [&runPass , &testCounts, depth2v, colour1v, colour2v, colour3v, colour4v]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
			auto depthIt = framePass.getTargets().begin();
			auto colourIt = std::next( depthIt );
			auto extent3D = getExtent( colour2v );
			auto extent2D = crg::Extent2D{ extent3D.width, extent3D.height };
			auto res = createDummy( testCounts
				, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader
				, test::checkDummy
				, crg::ru::Config{ 1u, true }
					.postPassAction( crg::RecordContext::clearAttachment( **depthIt, crg::ImageLayout::eDepthStencilAttachment ) )
					.postPassAction( crg::RecordContext::clearAttachment( depth2v, crg::ClearDepthStencilValue{}, crg::ImageLayout::eDepthStencilAttachment ) )
					.postPassAction( crg::RecordContext::clearAttachment( **colourIt ) )
					.postPassAction( crg::RecordContext::clearAttachment( colour4v, crg::ClearColorValue{} ) )
					.postPassAction( crg::RecordContext::blitImage( colour1v, colour2v, { {}, extent2D }, { {}, extent2D }, crg::FilterMode::eLinear, crg::ImageLayout::eShaderReadOnly ) )
					.postPassAction( crg::RecordContext::copyImage( colour2v, colour3v, extent2D, crg::ImageLayout::eShaderReadOnly ) ) );
			runPass = res.get();
			return res;
		} );
	auto depth1a = testPass1.addOutputDepthStencilTarget( depth1v );
	auto colour1a = testPass1.addOutputColourTarget( colour1v );
	auto colour2a = testPass1.addOutputColourTarget( colour2v );
	auto colour3a = testPass1.addOutputColourTarget( colour3v );
	auto colour4a = testPass1.addOutputColourTarget( colour4v );
	auto depth2a = testPass1.addOutputStorageImage( depth2v, 0u );

	auto & testPass2 = graph.createPass( "Pass"
		, [&testCounts]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
			return createDummy( testCounts
				, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader
				, test::checkDummy
				, 0u );
		} );
	testPass2.addInOutDepthStencilTarget( *depth1a );
	testPass2.addInOutColourTarget( *colour1a );
	testPass2.addInOutColourTarget( *colour2a );
	testPass2.addInOutColourTarget( *colour3a );
	testPass2.addInOutColourTarget( *colour4a );
	testPass2.addInOutStorage( *depth2a, 0u );

	auto runnable = graph.compile( getContext() );
	test::checkRunnable( testCounts, runnable );
	testEnd()
}

TEST( Bases, GraphDeps )
{
	testBegin( "testGraphDeps" )
	crg::ResourceHandler handler;
	crg::FrameGraph graph1{ handler, testCounts.testName + "1" };
	auto colour = graph1.createImageId( test::createImage( "colour", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colourv = graph1.createViewId( test::createView( "colourv", colour, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	auto iocolour = graph1.createImageId( test::createImage( "iocolour", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto iocolourv = graph1.createViewId( test::createView( "iocolourv", iocolour, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	auto buffer = graph1.createBufferId( test::createBuffer( "buffer" ) );
	auto bufferv = graph1.createViewId( test::createView( "bufferv", buffer ) );
	auto & testPass1 = graph1.createPass( "Mesh"
		, [&testCounts]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
			return createDummy( testCounts
				, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader );
		} );
	auto coloura = testPass1.addOutputColourTarget( colourv );
	auto iocoloura = testPass1.addOutputColourTarget( iocolourv );
	testPass1.addOutputStorageBuffer( bufferv, 0u );
	graph1.addOutput( colourv, crg::makeLayoutState( crg::ImageLayout::eShaderReadOnly ) );
	graph1.addOutput( iocolourv, crg::makeLayoutState( crg::ImageLayout::eColorAttachment ) );
	check( graph1.getOutputLayoutState( colourv ).layout == crg::ImageLayout::eShaderReadOnly )

	crg::FrameGraph graph2{ handler, testCounts.testName + "2" };
	graph2.addInput( colourv, crg::makeLayoutState( crg::ImageLayout::eShaderReadOnly ) );
	graph2.addInput( iocolourv, crg::makeLayoutState( crg::ImageLayout::eColorAttachment ) );
	check( graph2.getInputLayoutState( colourv ).layout == crg::ImageLayout::eShaderReadOnly )
	graph2.addDependency( graph1 );
	auto & testPass2 = graph2.createPass( "Pass"
		, [&testCounts]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
			return createDummy( testCounts
				, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader );
		} );
	testPass2.addInputSampled( *coloura, 0u );
	testPass2.addInOutColourTarget( *iocoloura );

	auto runnable1 = graph1.compile( getContext() );
	test::checkRunnable( testCounts, runnable1 );

	auto runnable2 = graph2.compile( getContext() );
	test::checkRunnable( testCounts, runnable2 );
	testEnd()
}

TEST( Bases, 2PassGraphDeps )
{
	testBegin( "test2PassGraphDeps" )
	crg::ResourceHandler handler;
	crg::FrameGraph graph1{ handler, testCounts.testName + "1" };
	auto buffer = graph1.createBufferId( test::createBuffer( "buffer" ) );
	auto bufferv = graph1.createViewId( test::createView( "bufferv", buffer ) );
	auto colour = graph1.createImageId( test::createImage( "colour", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colourv = graph1.createViewId( test::createView( "colourv", colour, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );

	auto & testPass11 = graph1.createPass( "Pass1"
		, [&testCounts]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
				return createDummy( testCounts
					, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader );
		} );
	auto coloura = testPass11.addOutputColourTarget( colourv );
	auto bufferAttach = testPass11.addOutputStorageBuffer( bufferv, 0u );

	auto & testPass12 = graph1.createPass( "Pass2"
		, [&testCounts]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
				return createDummy( testCounts
					, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader );
		} );
	bufferAttach = testPass12.addInOutStorage( *bufferAttach, 0u );
	coloura = testPass12.addInOutStorage( *coloura, 1u );

	graph1.addOutput( colourv, crg::makeLayoutState( crg::ImageLayout::eShaderReadOnly ) );
	check( graph1.getOutputLayoutState( colourv ).layout == crg::ImageLayout::eShaderReadOnly )

	crg::FrameGraph graph2{ handler, testCounts.testName + "2" };
	graph2.addInput( colourv, crg::makeLayoutState( crg::ImageLayout::eShaderReadOnly ) );
	check( graph2.getInputLayoutState( colourv ).layout == crg::ImageLayout::eShaderReadOnly )
	graph2.addDependency( graph1 );
	{
		auto & testPass21 = graph2.createPass( "Pass1"
			, [&testCounts]( crg::FramePass const & framePass
				, crg::GraphContext & context
				, crg::RunnableGraph & runGraph )
			{
					return createDummy( testCounts
						, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader );
			} );
		testPass21.addInputSampled( *coloura, 0u );

		auto & testPass22 = graph2.createPass( "Pass2"
			, [&testCounts]( crg::FramePass const & framePass
				, crg::GraphContext & context
				, crg::RunnableGraph & runGraph )
			{
					return createDummy( testCounts
						, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader );
			} );
		testPass22.addInputStorage( *bufferAttach, 0u );
	}

	auto runnable1 = graph1.compile( getContext() );
	test::checkRunnable( testCounts, runnable1 );

	auto runnable2 = graph2.compile( getContext() );
	test::checkRunnable( testCounts, runnable2 );
	testEnd()
}

TEST( Bases, PassGroupDeps )
{
	testBegin( "testPassGroupDeps" )
	crg::ResourceHandler handler;
	crg::FrameGraph graph1{ handler, testCounts.testName + "1" };
	auto & group1 = graph1.getDefaultGroup();
	auto colour = group1.createImageId( test::createImage( "colour", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colourv = group1.createViewId( test::createView( "colourv", colour, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	auto buffer = graph1.createBufferId( test::createBuffer( "buffer" ) );
	auto bufferv = graph1.createViewId( test::createView( "bufferv", buffer ) );
	auto & testPass1 = group1.createPass( "Mesh"
		, [&testCounts]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
			return createDummy( testCounts
				, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader );
		} );
	auto coloura = testPass1.addOutputColourTarget( colourv );
	testPass1.addOutputStorageBuffer( bufferv, 0u );
	group1.addOutput( colourv, crg::makeLayoutState( crg::ImageLayout::eShaderReadOnly ) );
	group1.addGroupOutput( colourv );

	crg::FrameGraph graph2{ handler, testCounts.testName + "2" };
	auto & group2 = graph2.getDefaultGroup();
	group2.addInput( colourv, crg::makeLayoutState( crg::ImageLayout::eShaderReadOnly ) );
	group2.addGroupInput( colourv );
	graph2.addDependency( graph1 );
	auto & testPass2 = group2.createPass( "Pass"
		, [&testCounts]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
			return createDummy( testCounts
				, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader );
		} );
	testPass2.addInputSampled( *coloura, 0u );

	auto runnable1 = graph1.compile( getContext() );
	test::checkRunnable( testCounts, runnable1 );

	auto runnable2 = graph2.compile( getContext() );
	test::checkRunnable( testCounts, runnable2 );
	testEnd()
}

TEST( Bases, PassGroups )
{
	testBegin( "testPassGroups" )
	crg::ResourceHandler handler;
	crg::FrameGraph graph{ handler, testCounts.testName };
	auto & group1 = graph.createPassGroup( "First" );
	auto colour = group1.createImageId( test::createImage( "colour", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
	auto colourv = group1.createViewId( test::createView( "colourv", colour, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
	auto buffer = group1.createBufferId( test::createBuffer( "buffer" ) );
	auto bufferv = group1.createViewId( test::createView( "bufferv", buffer ) );
	auto & testPass1 = group1.createPass( "Mesh"
		, [&testCounts]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
			return createDummy( testCounts
				, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader );
		} );
	auto coloura = testPass1.addOutputColourTarget( colourv );
	auto bufferAttach = testPass1.addOutputStorageBuffer( bufferv, 0u );
	group1.addGroupOutput( colourv );

	auto & group2 = graph.createPassGroup( "Second" ).createPassGroup( "Third" );
	group2.addGroupInput( colourv );
	auto & testPass2 = group2.createPass( "Pass"
		, [&testCounts]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
			return createDummy( testCounts
				, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader );
		} );
	testPass2.addInputSampled( *coloura, 0u );
	testPass2.addInputStorage( *bufferAttach, 0u );

	auto runnable2 = graph.compile( getContext() );
	test::checkRunnable( testCounts, runnable2 );
	testEnd()
}

TEST( Bases, PagedBuffers )
{
	testBegin( "testPagedBuffers" )
	auto & context = getContext();
	crgUnregisterObject( context, VkBuffer( 1 ) );
	crg::ResourceHandler handler;
	crg::ResourcesCache resources{ handler };
	{
		checkThrow( handler.createBufferId( test::createBuffer( "buffer", 0u ) ), crg::Exception )
		auto bufferId = handler.createBufferId( test::createBuffer( "buffer", 2u ) );
		auto bufferv1 = handler.createViewId( test::createView( "bufferv1", bufferId, crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
		checkEqual( handler.createBufferView( context, bufferv1 ).created, false )
		auto & buffer = resources.createBuffer( context, bufferId );
		auto pageSize = buffer.getPageSize();
		checkEqual( pageSize * 2u, buffer.getMaxSize() )
		checkEqual( buffer.getAllocatedPageCount(), 1u )
		buffer.resize( pageSize * 2u );
		buffer.update();
		checkEqual( buffer.getAllocatedPageCount(), 2u )
		buffer.resize( pageSize * 3u );
		buffer.update();
		checkEqual( buffer.getAllocatedPageCount(), 2u )

		auto bufferv2 = handler.createViewId( test::createView( "bufferv2", bufferId, crg::PixelFormat::eR16G16B16A16_SFLOAT, 2u ) );
		checkEqual( crg::getBufferPageRange( bufferId, crg::getSubresourceRange( bufferv2 ) ), std::make_pair( 0u, 2u ) )
		checkEqual( crg::getBufferPageRange( bufferId, crg::BufferSubresourceRange{ 0u, VK_WHOLE_SIZE } ), std::make_pair( 0u, 2u ) )
		checkEqual( crg::getBufferPageRange( bufferId, crg::BufferSubresourceRange{ getSize( bufferId ), VK_WHOLE_SIZE } ), std::make_pair( 2u, 0u ) )
		checkEqual( crg::getBufferPageRange( bufferId, crg::BufferSubresourceRange{ bufferId.data->info.size, VK_WHOLE_SIZE } ), std::make_pair( 1u, 1u ) )
	}
	testEnd()
}

TEST( Bases, ViewIdsLookup )
{
	testBegin( "testViewIdsLookup" )
	crg::ResourceHandler handler;
	auto const format = crg::PixelFormat::eR16G16B16A16_SFLOAT;
	auto image1 = handler.createImageId( test::createImage( "image1", format, 4u, 4u ) );
	auto image2 = handler.createImageId( test::createImage( "image2", format, 4u, 4u ) );
	std::vector< crg::ImageViewData > images;

	for ( auto const & image : { image1, image2 } )
		for ( uint32_t level = 0u; level < 4u; ++level )
			for ( uint32_t layer = 0u; layer < 4u; ++layer )
				images.push_back( test::createView( "view", image, format, level, 1u, layer, 1u ) );

	auto other = images.front();
	other.info.flags = crg::ImageViewCreateFlags::eFragmentDensityMapDynamic;
	images.push_back( other );
	other = images.front();
	other.info.viewType = crg::ImageViewType::e2DArray;
	images.push_back( other );
	other = images.front();
	other.info.format = crg::PixelFormat::eR32G32_SFLOAT;
	images.push_back( other );
	other = images.front();
	other.info.subresourceRange.aspectMask = crg::ImageAspectFlags::eDepth;
	images.push_back( other );
	other = images.front();
	other.info.subresourceRange.levelCount = 2u;
	images.push_back( other );
	other = images.front();
	other.info.subresourceRange.layerCount = 2u;
	images.push_back( other );

	auto buffer1 = handler.createBufferId( test::createBuffer( "buffer1" ) );
	auto buffer2 = handler.createBufferId( test::createBuffer( "buffer2" ) );
	std::vector< crg::BufferViewData > buffers;

	for ( auto const & buffer : { buffer1, buffer2 } )
		for ( auto bufferFormat : { crg::PixelFormat::eUNDEFINED, format } )
			for ( crg::DeviceSize offset = 0u; offset < 4u; ++offset )
				for ( crg::DeviceSize size = 1u; size < 4u; ++size )
					buffers.push_back( crg::BufferViewData{ "view", buffer, crg::BufferSubresourceRange{ offset, size }, bufferFormat } );

	auto checkViews = [&]( auto const & views )
		{
			std::set< uint32_t > ids;

			for ( auto const & view : views )
			{
				auto id = handler.createViewId( view );
				check( *id.data == view )
				ids.insert( id.id );
			}

			// Each different view has its own ID...
			checkEqual( ids.size(), views.size() )

			// ... and the same view, even with another name, always has the same one.
			for ( auto view : views )
			{
				auto id = handler.createViewId( view );
				view.name = "other";
				auto sameId = handler.createViewId( view );
				check( id == sameId )
				check( id.data == sameId.data )
				check( *id.data == view )
				check( ids.find( id.id ) != ids.end() )
			}
		};
	checkViews( images );
	checkViews( buffers );
	testEnd()
}

TEST( Bases, ResourcesCache )
{
	testBegin( "testResourcesCache" )
	{
		crg::ResourceHandler handler;
		crg::RecordContext context( handler );
		checkThrow( context.getContext(), crg::Exception )
	}
	auto & context = getContext();
	crgUnregisterObject( context, VkBuffer( 1 ) );
	checkThrow( context.deduceMemoryType( 0u, 0u ), crg::Exception )
	{
		crg::ResourceHandler handler;
		crg::ResourcesCache resources{ handler };
		auto bufferId = handler.createBufferId( test::createBuffer( "buffer" ) );
		auto imageId = handler.createImageId( test::createImage( "image", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
		crg::Buffer const & buffer = resources.createBuffer( context, bufferId );
		crg::Image const & image = resources.createImage( context, imageId );
		{
			auto & contextCache = resources.getContextCache( context );
			contextCache.destroyBuffer( buffer );
			contextCache.destroyImage( image );
		}
		resources.destroyContext( context );
	}
	{
		crg::ResourceHandler handler1;
		crg::ResourceHandler handler2;
		crg::ResourcesCache resources1{ handler1 };
		crg::ResourcesCache resources2{ handler2 };
		auto buffer = handler1.createBufferId( test::createBuffer( "buffer" ) );
		checkThrow( resources2.createBuffer( context, buffer ), crg::Exception )
		crg::Buffer const & buf = resources1.createBuffer( context, buffer );
		checkEqual( buf.getMaxPageCount(), 1u )
		auto image = handler1.createImageId( test::createImage( "image", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
		checkThrow( resources2.createImage( context, image ), crg::Exception )
		crg::Image const & img = resources1.createImage( context, image );
		checkEqual( resources2.destroyBuffer( buf.getBufferId() ), false )
		checkEqual( resources2.destroyImage( img.getImageId() ), false )
		checkEqual( resources1.destroyBuffer( buf.getBufferId() ), true )
		checkEqual( resources1.destroyImage( img.getImageId() ), true )
	}
	{
		crg::ResourceHandler handler;
		auto sampled = handler.createImageId( test::createImage( "sampled", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
		auto sampledv = handler.createViewId( test::createView( "sampledv", sampled, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
		auto buffer1 = handler.createBufferId( test::createBuffer( "buffer1" ) );
		auto buffer1v = handler.createViewId( test::createView( "buffer1v", buffer1, crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
		handler.createImage( context, sampled );
		handler.createImageView( context, sampledv );
		handler.createBuffer( context, buffer1 );
		handler.createBufferView( context, buffer1v );
		handler.createQuadTriVertexBuffer( context, "test", false, {} );
		handler.createQuadTriVertexBuffer( context, "test", true, {} );
		handler.createSampler( context, "test", crg::SamplerDesc{} );
	}
	crg::ResourceHandler handler;
	crg::ResourcesCache resources{ handler };
	{
		auto sampled = handler.createImageId( test::createImage( "sampled", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
		auto sampledv = handler.createViewId( test::createView( "sampledv", sampled, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
		resources.createImage( context, sampled );
		resources.createImageView( context, sampledv );
		resources.destroyImageView( context, sampledv );
		resources.destroyImage( context, sampled );
		auto buffer = handler.createBufferId( test::createBuffer( "buffer" ) );
		auto bufferv = handler.createViewId( test::createView( "bufferv", buffer, crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
		crg::Buffer const & buf = resources.createBuffer( context, buffer );
		checkEqual( buf.getAllocatedSize(), buf.getMaxSize() )
		resources.createBufferView( context, bufferv );
		resources.destroyBufferView( context, bufferv );
		resources.destroyBuffer( context, buffer );
	}
	{
		auto result = handler.createImageId( test::createImage( "result", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
		auto resultv = handler.createViewId( test::createView( "resultv", result, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
		resources.createImage( context, result );
		resources.createImageView( context, resultv );
		resources.destroyImageView( resultv );
		resources.destroyImage( result );
		auto buffer = handler.createBufferId( test::createBuffer( "resbuffer" ) );
		auto bufferv = handler.createViewId( test::createView( "resbufferv", buffer, crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
		resources.createBufferView( context, bufferv );
		resources.destroyBufferView( bufferv );
		resources.destroyBuffer( buffer );
	}
	{
		auto result = handler.createImageId( test::createImage( "result", crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
		auto resultv = handler.createViewId( test::createView( "resultv", result, crg::PixelFormat::eR16G16B16A16_SFLOAT, 0u, 1u, 0u, 1u ) );
		resources.createImage( context, result );
		resources.createImageView( context, resultv );
		resources.createSampler( context, crg::SamplerDesc{} );
		resources.createQuadTriVertexBuffer( context, false, {} );
		resources.createQuadTriVertexBuffer( context, true, {} );
		auto buffer = handler.createBufferId( test::createBuffer( "resbuffer" ) );
		auto bufferv = handler.createViewId( test::createView( "resbufferv", buffer, crg::PixelFormat::eR16G16B16A16_SFLOAT ) );
		resources.createBuffer( context, buffer );
		resources.createBufferView( context, bufferv );
		resources.destroyBufferView( context, bufferv );
		resources.destroyBuffer( context, buffer );
	}
	testEnd()
}

TEST( Bases, GraphNodes )
{
	testBegin( "testGraphNodes" )
	crg::ResourceHandler handler;
	crg::FrameGraph graph{ handler, testCounts.testName };
	crg::RootNode root{ graph };
	check( getFramePass( root ) == nullptr )

	auto const & testPass = graph.createPass( "testPass"
		, [&testCounts]( crg::FramePass const & framePass
			, crg::GraphContext & context
			, crg::RunnableGraph & runGraph )
		{
				return createDummy( testCounts
					, framePass, context, runGraph, crg::PipelineStageFlags::eFragmentShader );
		} );
	crg::FramePassNode node{ testPass };
	check( getFramePass( node ) == &testPass )
	testEnd()
}

testSuiteMain()
