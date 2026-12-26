// src: Source 2 public/tier1/utlrbtree.h; static-tree CUtlRBTree<T, unsigned short>::InsertRebalance (24-byte node stride)
// Matches server.dll:0x0af3c0 (613 B, x4 twins: server.dll:0x0af3c0, 0x3c56f0, 0x992740, client.dll:0x8bcd60 = 2,452 B)
// plus RotateLeft / RotateRight helpers under /GL LTCG constant-propagation of the static tree address.

#include <stdint.h>
#include "source2/tier1/utlrbtree.h"

struct TreeEntry16 {
    void* m_pKey;
    void* m_pValue;
};
static_assert(sizeof(UtlRBTreeNode_t<TreeEntry16, unsigned short>) == 24, "24-byte RBTree node");

static CUtlRBTree<TreeEntry16, unsigned short> s_GlobalTree;

extern "C" __declspec(dllexport) void LtcgKeep_InsertRebalance(unsigned short elem) {
    s_GlobalTree.InsertRebalance(elem);
}

extern "C" __declspec(dllexport) void LtcgKeep_RotateLeft(unsigned short elem) {
    s_GlobalTree.RotateLeft(elem);
}

extern "C" __declspec(dllexport) void LtcgKeep_RotateRight(unsigned short elem) {
    s_GlobalTree.RotateRight(elem);
}

extern "C" __declspec(dllexport) void* LtcgKeep_GetGlobalTree() {
    return &s_GlobalTree;
}
