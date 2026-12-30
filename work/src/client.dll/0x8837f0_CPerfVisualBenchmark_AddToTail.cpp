// src: guess - CPerfVisualBenchmark::Init passes a stack descriptor separate from the vector (client.dll:0x86f3eb).
#include "source2/client_perf_visual_benchmark.h"

int CPerfVisualBenchmark::RunInfoVector_t::AddToTail(const RunInfo_t& __restrict run) {
    return CUtlVector<RunInfo_t>::AddToTail(run);
}
