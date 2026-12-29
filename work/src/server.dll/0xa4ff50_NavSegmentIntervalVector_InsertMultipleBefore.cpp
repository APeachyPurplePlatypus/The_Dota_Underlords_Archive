// src: disasm server.dll:0xa4ff50..0xa50086 (310 B, 7 chunks);
//      called by server.dll:0xa3f210 (segment interval sweep using CUtlVectorFixedGrowable<NavSegmentInterval_t, 64>).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include <stdint.h>

#include "source2/tier1/utlvector.h"

// guess: struct and field names (matches 0xa4b870_NavMesh_SortSegmentIntervals.cpp; layout proven by server.dll:0xa3f2b0..0xa3f2f5).
struct NavSegmentInterval_t {
    int32_t m_nIndex; // +0x00
    float m_flMin;    // +0x04
    float m_flMax;    // +0x08
};
static_assert(sizeof(NavSegmentInterval_t) == 12, "NavSegmentInterval_t size");

// server.dll:0xa4ff50 (310 B, 7 chunks)
template int CUtlVector<NavSegmentInterval_t, CUtlMemoryFixedGrowable<NavSegmentInterval_t, 64>>::InsertMultipleBefore(int, int);
