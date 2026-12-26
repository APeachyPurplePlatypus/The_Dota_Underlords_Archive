// src: disasm server.dll:0xa1cb60..0xa1cca6 (326 B, 3 chunks); sibling of 0xa1cb10 (DigitTrieNode::CountNodes)
//      and 0xa1ff20 (NavAreaTree_DebugDraw).
// guess: class and method names (CNavAreaTreeNodePool::AllocNode).
#include <stdint.h>
#include <string.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"
#include "source2/navlib_volumes.h"

struct NavAreaTreeNode_t {
    enum { CHILD_COUNT = 10, SECONDARY_COUNT = 2 };

    explicit NavAreaTreeNode_t(uint32_t nAreaIndex)
        : m_nAreaIndex(nAreaIndex), m_pParent(nullptr), m_pGroup(nullptr) {
        memset(m_pChildren, 0, sizeof(m_pChildren));
        memset(m_pSecondary, 0, sizeof(m_pSecondary));
    }

    uint32_t m_nAreaIndex;                         // +0x00
    void* m_pParent;                               // +0x08
    void* m_pGroup;                                // +0x10
    NavAreaTreeNode_t* m_pChildren[CHILD_COUNT];   // +0x18
    void* m_pSecondary[SECONDARY_COUNT];           // +0x68
};
static_assert(sizeof(NavAreaTreeNode_t) == 0x78, "NavAreaTreeNode_t size");

struct NavAreaTreeNodeEntry_t {
    NavAreaTreeNode_t* m_pNode;
    bool m_bVisited;
};
static_assert(sizeof(NavAreaTreeNodeEntry_t) == 0x10, "NavAreaTreeNodeEntry_t size");

class CNavAreaTreeNodePool {
public:
    NavAreaTreeNode_t* AllocNode(const CNavArea* pArea);

    CUtlVector<NavAreaTreeNodeEntry_t> m_vecNodes;
};

// server.dll:0xa1cb60 (326 B, 3 chunks)
NavAreaTreeNode_t* CNavAreaTreeNodePool::AllocNode(const CNavArea* pArea) {
    NavAreaTreeNode_t* pNode = new NavAreaTreeNode_t(pArea->m_nBlockFlags);
    NavAreaTreeNodeEntry_t entry;
    entry.m_pNode = pNode;
    entry.m_bVisited = false;
    m_vecNodes.AddToTail(entry);
    return pNode;
}
