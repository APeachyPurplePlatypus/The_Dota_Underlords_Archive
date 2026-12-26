// The tree with the block addresses of a growing memory pool (mempool.cpp); its destructor
// src: host.dll:0x2a4850 (names mempool.cpp) clears the pool; the exit function of the one global pool (0x2cc4d0) then destroys the
//      object that the pool grows into, the tree at +0x10 (0x2cc576). server.dll:0xbed560 inserts the block addresses there (0xbed6e9).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlrbtree.h"

// host.dll:0x2a4420 (227 B)
template CUtlRBTree<void*, int>::~CUtlRBTree();
