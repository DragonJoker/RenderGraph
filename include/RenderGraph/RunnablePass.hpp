/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/FramePass.hpp"
#include "RenderGraph/FramePassTimer.hpp"
#include "RenderGraph/RecordContext.hpp"
#include "RenderGraph/WriteDescriptorSet.hpp"

#include <optional>

namespace crg
{
	/**
	*\brief
	*	Logs a warning if the given input attachment view is in an undefined layout.
	*\remarks
	*	Transition image views, and attachments that are not inputs, are ignored.
	*\param[in] stepName
	*	The name of the current step, used as log prefix.
	*\param[in] attach
	*	The attachment.
	*\param[in] view
	*	The attachment's view.
	*\param[in] currentLayout
	*	The current layout of the view.
	*/
	CRG_API void checkUndefinedInput( std::string const & stepName
		, Attachment const & attach
		, ImageViewId const & view
		, ImageLayout currentLayout );
	/**
	*\brief
	*	Strongly typed wrapper around a callback returning a value.
	*\tparam StrongT
	*	A tag type, used to differentiate callbacks returning the same value type.
	*\tparam ValueT
	*	The returned value type.
	*/
	template< typename StrongT, typename ValueT >
	struct GetValueCallbackT
	{
		/**
		*\brief
		*	The wrapped callback type.
		*/
		using CallbackT = std::function< ValueT() >;

		/**
		*\brief
		*	Move constructor.
		*/
		GetValueCallbackT( GetValueCallbackT && )noexcept = default;
		/**
		*\brief
		*	Move assignment operator.
		*/
		GetValueCallbackT & operator=( GetValueCallbackT && )noexcept = default;
		/**
		*\brief
		*	Copy constructor.
		*/
		GetValueCallbackT( GetValueCallbackT const & ) = default;
		/**
		*\brief
		*	Copy assignment operator.
		*/
		GetValueCallbackT & operator=( GetValueCallbackT const & ) = default;
		/**
		*\brief
		*	Constructor.
		*\param[in] callback
		*	The wrapped callback.
		*/
		explicit GetValueCallbackT( CallbackT callback = {} )
			: m_callback{ std::move( callback ) }
		{
		}
		/**
		*\brief
		*	Calls the wrapped callback.
		*\return
		*	The callback result.
		*/
		ValueT operator()()const
		{
			return m_callback();
		}

	private:
		CallbackT m_callback;
	};
	/**
	*\brief
	*	Creates a GetValueCallbackT from a function.
	*\tparam StrongT
	*	The tag type.
	*\tparam ValueT
	*	The returned value type.
	*\param[in] callback
	*	The function to wrap.
	*\return
	*	The strongly typed callback.
	*/
	template< typename StrongT, typename ValueT >
	GetValueCallbackT< StrongT, ValueT > makeValueCallback( std::function< ValueT() > callback )
	{
		return GetValueCallbackT< StrongT, ValueT >{ callback };
	}
	/**
	*\brief
	*	Wrapper around a VkFence.
	*\remarks
	*	Remembers whether it has been waited, so that reset() waits for it if it hasn't.
	*/
	class Fence
	{
	public:
		/**
		*\brief
		*	Constructor, creates the fence.
		*\param[in] context
		*	The context used to create the fence.
		*\param[in] name
		*	The fence debug name.
		*\param[in] create
		*	The fence creation informations.
		*/
		CRG_API Fence( GraphContext & context
			, std::string const & name
			, VkFenceCreateInfo create );

		Fence( Fence const & ) = delete;
		Fence & operator=( Fence const & ) = delete;
		Fence & operator=( Fence && rhs )noexcept = delete;
		/**
		*\brief
		*	Move constructor.
		*/
		CRG_API Fence( Fence && rhs )noexcept;
		CRG_API ~Fence()noexcept;
		/**
		*\brief
		*	Resets the fence, waiting for it first if it hasn't been waited since last reset.
		*/
		CRG_API void reset();
		/**
		*\brief
		*	Waits for the fence to be signaled.
		*\param[in] timeout
		*	The timeout, in nanoseconds.
		*\return
		*	The wait result (VK_SUCCESS if there is no fence).
		*/
		CRG_API VkResult wait( uint64_t timeout );
		/**
		*\return
		*	VK_SUCCESS if the fence is signaled, VK_NOT_READY if not, or an error.
		*/
		CRG_API VkResult getStatus()const;
		/**
		*\return
		*	The Vulkan fence.
		*/
		VkFence getInternal()const noexcept
		{
			return m_fence;
		}

	private:
		GraphContext * m_context;
		VkFence m_fence{};
		bool m_fenceWaited{};
	};

	namespace ru
	{
		/**
		*\brief
		*	The configuration of a RunnablePass.
		*\remarks
		*	Implicit actions registered on a view are run when a later pass uses this view,
		*	but only if this pass is disabled (e.g. to copy or clear the view instead of the disabled pass).
		*/
		struct Config
		{
			/**
			*\brief
			*	Registers an implicit action for an image view.
			*\param[in] view
			*	The action's target view.
			*\param[in] action
			*	The implicit action.
			*\return
			*	This configuration.
			*/
			auto & implicitAction( ImageViewId view
				, RecordContext::ImplicitAction action )
			{
				implicitImageActions.try_emplace( view, action );
				return *this;
			}
			/**
			*\brief
			*	Registers an implicit action for a buffer view.
			*\param[in] view
			*	The action's target view.
			*\param[in] action
			*	The implicit action.
			*\return
			*	This configuration.
			*/
			auto & implicitAction( BufferViewId view
				, RecordContext::ImplicitAction action )
			{
				implicitBufferActions.try_emplace( view, action );
				return *this;
			}
			/**
			*\brief
			*	Adds an action run before the pass recording (after the resources transitions).
			*\param[in] action
			*	The action to run before the pass recording.
			*\return
			*	This configuration.
			*/
			auto & prePassAction( RecordContext::ImplicitAction action )
			{
				prePassActions.emplace_back( action );
				return *this;
			}
			/**
			*\brief
			*	Adds an action run after the pass recording.
			*\param[in] action
			*	The action to run after the pass recording.
			*\return
			*	This configuration.
			*/
			auto & postPassAction( RecordContext::ImplicitAction action )
			{
				postPassActions.emplace_back( action );
				return *this;
			}
			/**
			*\brief
			*	The maximum number of pass instances (pass indices) the pass can have.
			*/
			uint32_t maxPassCount{ 1u };
			/**
			*\brief
			*	Tells if the pass can be re-recorded (through RunnablePass::reRecordCurrent).
			*/
			bool resettable{ false };
			/**
			*\brief
			*	The actions run before the pass recording.
			*/
			std::vector< RecordContext::ImplicitAction > prePassActions{};
			/**
			*\brief
			*	The actions run after the pass recording.
			*/
			std::vector< RecordContext::ImplicitAction > postPassActions{};
			/**
			*\brief
			*	The implicit actions, per image view.
			*/
			std::map< ImageViewId, RecordContext::ImplicitAction > implicitImageActions{};
			/**
			*\brief
			*	The implicit actions, per buffer view.
			*/
			std::map< BufferViewId, RecordContext::ImplicitAction > implicitBufferActions{};
		};
	}
	/**
	*\brief
	*	Default value getter specialisation for ru::Config.
	*/
	template<>
	struct DefaultValueGetterT< ru::Config >
	{
		/**
		*\return
		*	The default configuration.
		*/
		static ru::Config get()
		{
			ru::Config const result{ []()
				{
						return ru::Config{};
				}() };
			return result;
		}
	};


	/**
	*\brief
	*	Callback called to initialise a pass instance, receives the pass index.
	*/
	using InitialiseCallback = std::function< void( uint32_t /*passIndex*/ ) >;
	/**
	*\brief
	*	Default value getter specialisation for InitialiseCallback (does nothing).
	*/
	template<>
	struct DefaultValueGetterT< InitialiseCallback >
	{
		/**
		*\return
		*	The default callback.
		*/
		static InitialiseCallback get()
		{
			InitialiseCallback const result{ []( uint32_t ){} };
			return result;
		}
	};
	/**
	*\brief
	*	Callback called to record a pass instance commands, receives the record context, the command buffer and the pass index.
	*/
	using RecordCallback = std::function< void( RecordContext &, VkCommandBuffer, uint32_t /*passIndex*/ ) >;
	/**
	*\brief
	*	Default value getter specialisation for RecordCallback (does nothing).
	*/
	template<>
	struct DefaultValueGetterT< RecordCallback >
	{
		/**
		*\return
		*	The default callback.
		*/
		static RecordCallback get()
		{
			RecordCallback const result{ []( RecordContext &, VkCommandBuffer, uint32_t ){} };
			return result;
		}
	};

	struct PipelineStateT;
	/**
	*\brief
	*	Callback returning the pipeline state (access and stage) of a pass.
	*/
	using GetPipelineStateCallback = GetValueCallbackT< PipelineStateT, PipelineState >;
	/**
	*\brief
	*	Default value getter specialisation for GetPipelineStateCallback (shader read in fragment shader stage).
	*/
	template<>
	struct DefaultValueGetterT< GetPipelineStateCallback >
	{
		/**
		*\return
		*	The default callback.
		*/
		static GetPipelineStateCallback get()
		{
			GetPipelineStateCallback const result{ [](){ return PipelineState{ AccessFlags::eShaderRead, PipelineStageFlags::eFragmentShader }; } };
			return result;
		}
	};

	struct PassIndexT;
	/**
	*\brief
	*	Callback returning the index of the pass instance to record.
	*/
	using GetPassIndexCallback = GetValueCallbackT< PassIndexT, uint32_t >;
	/**
	*\brief
	*	Default value getter specialisation for GetPassIndexCallback (always 0).
	*/
	template<>
	struct DefaultValueGetterT< GetPassIndexCallback >
	{
		/**
		*\return
		*	The default callback.
		*/
		static GetPassIndexCallback get()
		{
			GetPassIndexCallback const result{ [](){ return 0u; } };
			return result;
		}
	};

	struct EnabledT;
	/**
	*\brief
	*	Callback telling if a pass is enabled.
	*/
	using IsEnabledCallback = GetValueCallbackT< EnabledT, bool >;
	/**
	*\brief
	*	Default value getter specialisation for IsEnabledCallback (always enabled).
	*/
	template<>
	struct DefaultValueGetterT< IsEnabledCallback >
	{
		/**
		*\return
		*	The default callback.
		*/
		static IsEnabledCallback get()
		{
			IsEnabledCallback const result{ [](){ return true; } };
			return result;
		}
	};

	struct ComputePassT;
	/**
	*\brief
	*	Callback telling if a pass is a compute pass.
	*/
	using IsComputePassCallback = GetValueCallbackT< ComputePassT, bool >;
	/**
	*\brief
	*	Default value getter specialisation for IsComputePassCallback (not a compute pass).
	*/
	template<>
	struct DefaultValueGetterT< IsComputePassCallback >
	{
		/**
		*\return
		*	The default callback.
		*/
		static IsComputePassCallback get()
		{
			IsComputePassCallback const result{ [](){ return false; } };
			return result;
		}
	};
	/**
	*\brief
	*	The runnable version of a FramePass.
	*\remarks
	*	Created when the FrameGraph is compiled, through the pass' RunnablePassCreator.
	*	Its behaviour is defined by its callbacks.
	*	When recorded, it first transitions its attachments to the needed layouts/accesses,
	*	then runs the pre-pass actions, the record callback, and the post-pass actions.
	*/
	class RunnablePass
	{
	public:
		/**
		*\brief
		*	Describes the layout transitions of an image view, for a pass.
		*/
		struct LayoutTransition
		{
			/**
			*\brief
			*	The layout the view is in, when coming to this pass.
			*/
			LayoutState from;
			/**
			*\brief
			*	The layout this pass needs the view to be in.
			*/
			LayoutState needed;
			/**
			*\brief
			*	The layout the view needs to be in, out from this pass.
			*/
			LayoutState to;
		};
		/**
		*\brief
		*	Describes the access transitions of a buffer view, for a pass.
		*/
		struct AccessTransition
		{
			/**
			*\brief
			*	The access state the buffer is in, when coming to this pass.
			*/
			AccessState from;
			/**
			*\brief
			*	The access state this pass needs the buffer to be in.
			*/
			AccessState needed;
			/**
			*\brief
			*	The access state the buffer needs to be in, out from this pass.
			*/
			AccessState to;
		};
		/**
		*\brief
		*	The callbacks defining a pass behaviour.
		*/
		struct Callbacks
		{
			/**
			*\brief
			*	Constructor, all callbacks get their default value.
			*/
			CRG_API Callbacks();
			/**
			*\brief
			*	Sets the initialisation callback.
			*\param[in] config
			*	The callback.
			*\return
			*	These callbacks.
			*/
			Callbacks & onInitialise( std::function< void( uint32_t passIndex ) > config )
			{
				initialise = std::move( config );
				return *this;
			}
			/**
			*\brief
			*	Sets the pipeline state retrieval callback.
			*\param[in] config
			*	The callback.
			*\return
			*	These callbacks.
			*/
			Callbacks & onGetPipelineState( std::function< PipelineState() > config )
			{
				getPipelineState = GetPipelineStateCallback{ std::move( config ) };
				return *this;
			}
			/**
			*\brief
			*	Sets the recording callback.
			*\param[in] config
			*	The callback.
			*\return
			*	These callbacks.
			*/
			Callbacks & onRecord( std::function< void( RecordContext &, VkCommandBuffer, uint32_t ) > config )
			{
				record = std::move( config );
				return *this;
			}
			/**
			*\brief
			*	Sets the pass index retrieval callback.
			*\param[in] config
			*	The callback.
			*\return
			*	These callbacks.
			*/
			Callbacks & onGetPassIndex( std::function< uint32_t() > config )
			{
				getPassIndex = GetPassIndexCallback{ std::move( config ) };
				return *this;
			}
			/**
			*\brief
			*	Sets the enabled status retrieval callback.
			*\param[in] config
			*	The callback.
			*\return
			*	These callbacks.
			*/
			Callbacks & onIsEnabled( std::function< bool() > config )
			{
				isEnabled = IsEnabledCallback{ std::move( config ) };
				return *this;
			}
			/**
			*\brief
			*	Sets the compute pass status retrieval callback.
			*\param[in] config
			*	The callback.
			*\return
			*	These callbacks.
			*/
			Callbacks & onIsComputePass( std::function< bool() > config )
			{
				isComputePass = IsComputePassCallback{ std::move( config ) };
				return *this;
			}
			/**
			*\brief
			*	Called to initialise a pass instance (once per pass index, before its first recording).
			*/
			InitialiseCallback initialise = defaultV< InitialiseCallback >;
			/**
			*\brief
			*	Retrieves the pipeline state of the pass (queried once, at construction).
			*/
			GetPipelineStateCallback getPipelineState = defaultV < GetPipelineStateCallback >;
			/**
			*\brief
			*	Records the pass commands.
			*/
			RecordCallback record = defaultV < RecordCallback >;
			/**
			*\brief
			*	Retrieves the index of the pass instance to record.
			*/
			GetPassIndexCallback getPassIndex = defaultV < GetPassIndexCallback >;
			/**
			*\brief
			*	Tells if the pass is enabled.
			*/
			IsEnabledCallback isEnabled = defaultV < IsEnabledCallback >;
			/**
			*\brief
			*	Tells if the pass is a compute pass (used to deduce the attachments pipeline stages).
			*/
			IsComputePassCallback isComputePass = defaultV < IsComputePassCallback >;
		};
		/**
		*\brief
		*	The index returned for disabled passes.
		*/
		static constexpr uint32_t InvalidIndex = ~0u;

	public:
		/**
		*\brief
		*	Constructor.
		*\remarks
		*	Creates the data for config.maxPassCount pass instances, and registers the layouts/accesses
		*	needed by the pass attachments.
		*\param[in] pass
		*	The source frame pass.
		*\param[in] context
		*	The graph context.
		*\param[in] graph
		*	The runnable graph.
		*\param[in] callbacks
		*	The callbacks defining the pass behaviour.
		*\param[in] config
		*	The pass configuration.
		*/
		CRG_API RunnablePass( FramePass const & pass
			, GraphContext & context
			, RunnableGraph & graph
			, Callbacks callbacks
			, ru::Config config = {} );
		CRG_API virtual ~RunnablePass()noexcept;
		/**
		*\brief
		*	Initialises the pass GPU data for given index.
		*\param[in] passIndex
		*	The index of the pass to initialise.
		*/
		CRG_API void initialise( uint32_t passIndex );
		/**
		*\brief
		*	Records the pass commands into the given command buffer.
		*\remarks
		*	The pass index is retrieved through the getPassIndex callback.
		*	If the pass is disabled, only its implicit actions are registered.
		*\param[in,out] context
		*	Stores the states.
		*\param[in] commandBuffer
		*	Receives the commands.
		*\return
		*	The recorded pass index, InvalidIndex if the pass is disabled.
		*/
		CRG_API uint32_t recordCurrentInto( RecordContext & context
			, VkCommandBuffer commandBuffer );
		/**
		*\brief
		*	Re-records the pass commands into its command buffer.
		*\remarks
		*	Uses the record context saved during the last recording.
		*	The pass must have been configured as resettable.
		*\return
		*	The recorded pass index, InvalidIndex if the pass is disabled.
		*/
		CRG_API uint32_t reRecordCurrent();
		/**
		*\brief
		*	Resets the command buffer to initial state.
		*\param[in] passIndex
		*	The index of the pass instance.
		*\return
		*	\p true if a command buffer has been reset.
		*/
		CRG_API bool resetCommandBuffer( uint32_t passIndex );
		/**
		*\brief
		*	Notifies the pass timer that the pass has been submitted (if the pass is enabled).
		*/
		CRG_API void notifyPassRender();
		/**
		*\brief
		*	Retrieves the layout state the pass needs the given view to be in.
		*\param[in] view
		*	The image view.
		*\return
		*	The layout state (with an undefined layout if the view is not used by the pass).
		*/
		LayoutState getLayoutState( crg::ImageViewId view )const
		{
			return m_imageLayouts.getLayoutState( view );
		}
		/**
		*\return
		*	\p true if the pass is enabled.
		*/
		bool isEnabled()const
		{
			return m_callbacks.isEnabled();
		}
		/**
		*\return
		*	The current pass index, InvalidIndex if the pass is disabled.
		*/
		uint32_t getIndex()const
		{
			return isEnabled() ? m_callbacks.getPassIndex() : InvalidIndex;
		}
		/**
		*\return
		*	The source frame pass.
		*/
		FramePass const & getPass()const
		{
			return m_pass;
		}
		/**
		*\return
		*	The runnable graph.
		*/
		RunnableGraph & getGraph()const
		{
			return m_graph;
		}
		/**
		*\return
		*	The pass timer.
		*/
		FramePassTimer const & getTimer()const
		{
			return m_timer;
		}
		/**
		*\return
		*	The pass timer.
		*/
		FramePassTimer & getTimer()
		{
			return m_timer;
		}
		/**
		*\return
		*	The number of pass instances.
		*/
		uint32_t getMaxPassCount()const
		{
			return uint32_t( m_passes.size() );
		}
		/**
		*\return
		*	The pass pipeline state.
		*/
		PipelineState const & getPipelineState()const
		{
			return m_pipelineState;
		}
		/**
		*\return
		*	The layout states the pass needs its images to be in.
		*/
		LayerLayoutStatesMap const & getImageLayouts()const
		{
			return m_imageLayouts.images;
		}

	protected:
		/**
		*\brief
		*	A command buffer, and its recorded status.
		*/
		struct CommandBuffer
		{
			/**
			*\brief
			*	The Vulkan command buffer.
			*/
			VkCommandBuffer commandBuffer{};
			/**
			*\brief
			*	Tells if the command buffer has been recorded.
			*/
			bool recorded{};
		};

	private:
		void recordOne( CommandBuffer & enabled
			, uint32_t index
			, RecordContext & context );
		void recordInto( VkCommandBuffer commandBuffer
			, uint32_t index
			, RecordContext & context );

		VkCommandBuffer doCreateCommandBuffer( std::string const & suffix );

	private:
		using LayoutTransitionMap = std::map< ImageViewId, LayoutTransition >;
		using AccessTransitionMap = std::map< BufferViewId, AccessTransition >;

		struct PassData
		{
			PassData( PassData const & ) = delete;
			PassData & operator=( PassData const & ) = delete;
			PassData & operator=( PassData && )noexcept = delete;
			PassData( PassData && rhs )noexcept
				: graph{ rhs.graph }
				, context{ rhs.context }
				, commandBuffer{ std::move( rhs.commandBuffer ) }
				, semaphore{ std::move( rhs.semaphore ) }
				, fence{ std::move( rhs.fence ) }
				, layoutTransitions{ std::move( rhs.layoutTransitions ) }
				, accessTransitions{ std::move( rhs.accessTransitions ) }
				, initialised{ rhs.initialised }
			{
				rhs.commandBuffer.commandBuffer = {};
				rhs.commandBuffer.recorded = {};
				rhs.semaphore = {};
				rhs.initialised = {};
			}

			PassData( RunnableGraph & graph
				, GraphContext & context
				, std::string const & baseName );
			~PassData()noexcept;

			RunnableGraph & graph;
			GraphContext & context;
			CommandBuffer commandBuffer;
			VkSemaphore semaphore{};
			Fence fence;
			LayoutTransitionMap layoutTransitions;
			AccessTransitionMap accessTransitions;
			bool initialised{};
		};

	private:
		FramePass const & m_pass;
		GraphContext & m_context;
		RunnableGraph & m_graph;
		Callbacks m_callbacks;
		ru::Config m_ruConfig;
		PipelineState m_pipelineState;
		std::vector< PassData > m_passes;
		FramePassTimer m_timer;
		std::vector< RecordContext > m_passContexts;
		LayerLayoutStatesHandler m_imageLayouts;
		AccessStateMap m_bufferAccesses;
	};
}
