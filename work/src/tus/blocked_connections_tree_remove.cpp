// The trees of the blocked navigation connections: the removal fix-up
// src: see source2/server_blocked_connections.h. The linker folded trees of other elements of the same size into both.
#include "source2/server_blocked_connections.h"
#include "source2/tier1/utlrbtree.h"

// server.dll:0xa4ea20 (1,084 B); the removal of a full block, 0x9e3a90, reaches it through CUtlRBTree::Unlink (0xa4a160)
template void CUtlRBTree<CBlockedConnectionsFull::Block_t, unsigned int>::RemoveRebalance(unsigned int);

// server.dll:0xa52640 (1,084 B); the removal of a partial block, 0x9e46e0, reaches it through CUtlRBTree::Unlink (0xa4e100)
template void CUtlRBTree<CBlockedConnectionsPartial::BlockPartial_t, unsigned int>::RemoveRebalance(unsigned int);
