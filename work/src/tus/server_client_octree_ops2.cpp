// src: guess - octree corner-index collection, heap sort, and deduplication
//      (server.dll:0xbf7180..0xbf7373 / client.dll:0xc18a30..0xc18c23, 499 B x2 = 998 B;
//       server.dll:0xbf7380..0xbf7559 / client.dll:0xc18c30..0xc18e09, 473 B x2 = 946 B)
// Canonical recipe: tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include <algorithm>
#include "source2/tier1/utlvector.h"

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

struct OctreeTree {
    int m_nNodeCount;
    OctreeNode* m_pNodes;

    void CollectCornerIndices(CUtlVector<int>* pOut) const;
    void CollectCornerIndicesRecursive(int nNodeIndex, CUtlVector<int>* pOut) const;
};

void OctreeTree::CollectCornerIndicesRecursive(int nNodeIndex, CUtlVector<int>* pOut) const {
    if (nNodeIndex < 0 || nNodeIndex >= m_nNodeCount)
        return;

    const OctreeNode& node = m_pNodes[nNodeIndex];
    for (int i = 0; i < 8; i++) {
        int x = node.m_Box.x + ((i & 1) ? node.m_Box.w : 0);
        int y = node.m_Box.y + ((i & 2) ? node.m_Box.h : 0);
        int z = node.m_Box.z + ((i & 4) ? node.m_Box.d : 0);
        const OctreeBox& rootBox = m_pNodes[0].m_Box;
        int nIdx = x + (rootBox.w + 1) * (y + (rootBox.h + 1) * z);
        pOut->AddToTail(nIdx);
        std::push_heap(pOut->Base(), pOut->Base() + pOut->Count());
    }

    for (int i = 0; i < 8; i++) {
        CollectCornerIndicesRecursive(node.m_nChildren[i], pOut);
    }
}

void OctreeTree::CollectCornerIndices(CUtlVector<int>* pOut) const {
    pOut->Purge();
    CollectCornerIndicesRecursive(0, pOut);
    std::sort_heap(pOut->Base(), pOut->Base() + pOut->Count());

    int nPrev = -1;
    for (int i = 0; i < pOut->Count(); i++) {
        if (nPrev != pOut->Element(i)) {
            nPrev = pOut->Element(i);
        } else {
            pOut->Element(i) = -1;
        }
    }

    int nRead = 0;
    int nWrite = 0;
    while (nWrite < pOut->Count()) {
        while (nRead < pOut->Count() && pOut->Element(nRead) == -1) {
            nRead++;
        }
        if (nRead >= pOut->Count() || pOut->Element(nRead) == -1) {
            break;
        }
        pOut->Element(nWrite) = pOut->Element(nRead);
        nRead++;
        nWrite++;
    }
    pOut->m_Size = nWrite;
}
