#pragma once
// CNavObstacleOverlap: which navigation areas lie under an obstacle, for every hull size.
// src: stored type name struct CNavObstacleOverlap::Overlap_t (server.dll:0xfaa6d0, in CUtlRBTree<...>::NewNode 0xa4e7d0);
//      server.dll:0xa25970 walks the hulls and hands CNavMesh::ForAllAreasOverlappingExtent (0xa47c50) a function object that
//      fills one Overlap_t (0xa480c0..0xa480de) and inserts it into the two trees at +0x40 and +0x70.
#include <stdint.h>

class CNavObstacleOverlap {
public:
    // guess: member names
    struct Overlap_t {
        uint64_t m_nObstacleID; // +0x00 second parameter of 0xa25970, the key of the hash table at +0x00
        uint32_t m_nAreaID;     // +0x08 CNavArea::m_nID (0xa480ce)
        int m_nHull;            // +0x0c index of the hull loop (0xa25b6e), below the count at +0x138
    };
};
static_assert(sizeof(CNavObstacleOverlap::Overlap_t) == 0x10, "CNavObstacleOverlap::Overlap_t size");
