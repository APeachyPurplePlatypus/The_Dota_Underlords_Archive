// src: Source 2 public/tier1/utlrbtree.h; CUtlRBTree<T, int>::InsertRebalance/RotateLeft/RotateRight (0x210-byte node stride)
// Targets: server.dll:0x7e60a0 (707 B), server.dll:0x7e6370 (375 B, RotateLeft), server.dll:0x7e64f0 (376 B, RotateRight).
// Caller server.dll:0x7e32e0 inserts { const char* key; float value; char buffer[0x1f0]; } (0x200 B payload).

#include <stdint.h>
#include "source2/tier1/utlrbtree.h"

struct TimedStringNode {
    const char* m_pszKey;
    float m_flValue;
    char m_szText[0x1f0];
};
static_assert(sizeof(TimedStringNode) == 0x200, "TimedStringNode payload size");
static_assert(sizeof(UtlRBTreeNode_t<TimedStringNode, int>) == 0x210, "0x210-byte RBTree node");

template void CUtlRBTree<TimedStringNode, int>::InsertRebalance(int);
template void CUtlRBTree<TimedStringNode, int>::RotateLeft(int);
template void CUtlRBTree<TimedStringNode, int>::RotateRight(int);
