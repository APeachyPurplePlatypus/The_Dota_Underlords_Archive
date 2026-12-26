// src: public Source SDK 2013 game/shared/choreoscene.cpp CChoreoScene::Think: the pending event tree
//      CUtlRBTree<ActiveList, int>; here the first 256 nodes are inside the tree (root at +0x2018,
//      server.dll:0xb07c20), so the memory is a CUtlMemoryFixedGrowable

#include "source2/choreo_scene.h"
#include "source2/tier1/utlrbtree.h"

static_assert(sizeof(UtlRBTreeNode_t<CChoreoScene::ActiveList, int>) == 0x20, "ActiveList node size");

typedef bool (*ActiveListLessFunc_t)(const CChoreoScene::ActiveList&, const CChoreoScene::ActiveList&);
typedef CUtlMemoryFixedGrowable<UtlRBTreeNode_t<CChoreoScene::ActiveList, int>, 256, int> ActiveListMemory_t;
typedef CUtlRBTree<CChoreoScene::ActiveList, int, ActiveListLessFunc_t, ActiveListMemory_t> ActiveListTree_t;
static_assert(offsetof(ActiveListTree_t, m_Root) == 0x2018, "ActiveListTree_t::m_Root offset");

template void ActiveListTree_t::RotateLeft(int);
template void ActiveListTree_t::RotateRight(int);
template void ActiveListTree_t::InsertRebalance(int);
