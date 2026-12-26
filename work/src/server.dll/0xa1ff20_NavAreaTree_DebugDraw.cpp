// src: called for every tree of a search (server.dll:0xa1fd8b) and by itself; draws the leaves
// server.dll:0xa1ff20 (191 B)
#include "source2/navlib_volumes.h"

// Draws an area; slot 0 draws the edges, slot 1 fills it (both are called at server.dll:0xa54aec / 0xa54b20). guess: names
class INavAreaDrawer {
public:
    virtual void DrawAreaEdges(const CNavArea* pArea, NavColor32_t color, float flDuration, int nMode, const NavVector3* pvOffset, float flHeight) = 0;
    virtual void DrawArea(const CNavArea* pArea, NavColor32_t color, float flDuration, int nMode, const NavVector3* pvOffset, float flHeight) = 0;
};
extern INavAreaDrawer* g_pNavAreaDrawer; // src: server.dll:0x125a1c8

static inline void DrawNavArea(const CNavArea* pArea, NavColor32_t color) {
    if (g_pNavAreaDrawer)
        g_pNavAreaDrawer->DrawArea(pArea, color, 0.0f, 1, &g_vNavVec3Origin, 0.0f);
}

// A node of the tree; a node without the member at +0x10 is a leaf. guess: names; the layout is also read by 0xa1c910
struct NavAreaTreeNode_t {
    enum { CHILD_COUNT = 10 };

    int m_nArea;                                // +0x00 index in the mesh
    uint64_t m_nUnk08;                          // +0x08
    void* m_pGroup;                             // +0x10
    NavAreaTreeNode_t* m_pChildren[CHILD_COUNT]; // +0x18
};

class CNavAreaTreeDrawer { // guess: name
public:
    void DrawLeaves(const NavAreaTreeNode_t* pNode);
};

// server.dll:0xa1ff20
void CNavAreaTreeDrawer::DrawLeaves(const NavAreaTreeNode_t* pNode) {
    const CNavArea* pArea = g_pTheNavMesh->m_areas[pNode->m_nArea];
    if (!pArea)
        return;

    if (!pNode->m_pGroup) {
        if (pArea->m_nUnknownAC)
            DrawNavArea(pArea, NavColor32_t{ 0xff, 0x96, 0xc8, 0xff });
        else
            DrawNavArea(pArea, NavColor32_t{ 0x96, 0xff, 0xc8, 0xff });
    } else {
        for (int i = 0; i < NavAreaTreeNode_t::CHILD_COUNT; ++i) {
            if (pNode->m_pChildren[i])
                DrawLeaves(pNode->m_pChildren[i]);
        }
    }
}
