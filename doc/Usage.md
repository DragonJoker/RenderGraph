## Frames in flight

By default, `RunnableGraph::run` waits for the previous submission of the graph to complete before recording the next one.  
To let the CPU record up to N frames ahead of the GPU, either set `GraphContext::maxFramesInFlight` before compiling the graphs, or use `FrameGraph::compile( context, N )`.  
Each frame in flight then gets its own command buffer, fence and signal semaphore, and `RunnableGraph::run` only waits for the submission that last used the current slot, before moving on to the next one.  
`RunnableGraph::getFrameIndex()` gives the slot the next record or run will use. `RunnableGraph::getFence()` returns the last submitted frame's fence, and `getFence( index )` returns a given slot's fence.  
Objects released through `GraphContext::delQueue` are destroyed once the GPU is done with the frames that may use them.  
`RunnableGraph::waitIdle()` waits for all submitted frames (the destructor calls it). Call it yourself before destroying or modifying resources that frames still in flight may use.  
Resources written by the host every frame (mapped uniform buffers, for example) are not duplicated by the graph: use `RunnableGraph::getFrameIndex()` to select per-frame copies if needed.  
GPU timings retrieved with `FramePassTimer::retrieveGpuTime` are then those of the frame recorded N frames ago, so that reading them doesn't stall.

```cpp
context.maxFramesInFlight = 2u;
auto runnable = graph.compile( context );

while ( rendering )
{
	updateUniforms( uniformBuffers[runnable->getFrameIndex()] );
	auto toWait = runnable->run( queue );
	present( toWait );
}

runnable->waitIdle();
```
