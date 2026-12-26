// CUtlRBTree<CNavObstacleOverlap::Overlap_t, unsigned int>: insertion fix-up and the two rotations.
// src: see source2/server_nav_obstacle_overlap.h; the insertion 0xa434b0, called for both trees of CNavObstacleOverlap
//      (0xa480e6, 0xa480f4), calls 0xa52150 at 0xa435bd. The linker folded the trees of other 16-byte elements into it.
// Targets: server.dll:0xa52150 InsertRebalance (640 B), 0xa53130 RotateLeft, 0xa53290 RotateRight.
#include "source2/server_nav_obstacle_overlap.h"
#include "source2/tier1/utlrbtree.h"

template void CUtlRBTree<CNavObstacleOverlap::Overlap_t, unsigned int>::InsertRebalance(unsigned int);
