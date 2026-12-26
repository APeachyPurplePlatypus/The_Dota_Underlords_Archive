// src: guess - octree container reset initializing root node bounds and clearing free list
//      (server.dll:0xbf7560..0xbf772d / client.dll:0xc18e10..0xc18fdd, 461 B x2 = 922 B, chained 3 chunks)
// Canonical recipe: tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include "source2/tier1/kv3.h"

struct OctreeBox {
    int x;
    int y;
    int z;
    int w;
    int h;
    int d;
};

struct OctreeNode {
    OctreeBox m_Box;
    int m_nChildren[8];
};

static_assert(sizeof(OctreeNode) == 0x38, "OctreeNode size");

class OctreeContainer {
public:
    void Reset(int w, int h, int d);

    CUtlVectorFixedGrowableKV3<OctreeNode, 64> m_Nodes;
    CUtlVectorFixedGrowableKV3<int, 64> m_FreeList;
};

static_assert(offsetof(OctreeContainer, m_FreeList) == 0xe18, "OctreeContainer::m_FreeList offset");

void OctreeContainer::Reset(int w, int h, int d) {
    m_Nodes.Purge();
    m_FreeList.Purge();
    m_Nodes.AddToTail();
    OctreeNode& root = m_Nodes[0];
    memset(root.m_nChildren, -1, sizeof(root.m_nChildren));
    root.m_Box.w = w - 1;
    root.m_Box.h = h - 1;
    root.m_Box.d = d - 1;
    root.m_Box.x = 0;
    root.m_Box.y = 0;
    root.m_Box.z = 0;
}
