// src: disasm server.dll:0xa3f227..0xa3f360 (CNavMesh segment interval sweep builds 12-byte
//      {index, min, max} intervals from 24-byte segments and calls std::sort by m_flMin at +0x04);
//      server.dll:0xa4b870 (_Sort_unchecked, 1081 B, 5ch),
//      server.dll:0xa51c30 (_Partition_by_median_guess_unchecked, 981 B),
//      server.dll:0xa546e0 (_Guess_median_unchecked, 842 B, 3ch).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#include <algorithm>
#include <stdint.h>

// guess: names; layout proven by server.dll:0xa3f2b0..0xa3f2f5
struct NavSegmentInterval_t {
    int32_t m_nIndex; // +0x00
    float m_flMin;    // +0x04
    float m_flMax;    // +0x08
};
static_assert(sizeof(NavSegmentInterval_t) == 12, "NavSegmentInterval_t size");

struct NavSegmentIntervalLess {
    bool operator()(const NavSegmentInterval_t& a, const NavSegmentInterval_t& b) const {
        return a.m_flMin < b.m_flMin;
    }
};

void NavMesh_SortSegmentIntervals(NavSegmentInterval_t* pBegin, NavSegmentInterval_t* pEnd) {
    std::sort(pBegin, pEnd, NavSegmentIntervalLess());
}
