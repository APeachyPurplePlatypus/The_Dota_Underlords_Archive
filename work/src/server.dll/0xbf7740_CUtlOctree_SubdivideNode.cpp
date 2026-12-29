// src: str "CUtlOctree" (server.dll:0xbf79e0), class CUtlOctree in work/include/source2/tier1/utloctree.h;
//      CUtlOctree::SubdivideNode (server.dll:0xbf7740, client.dll:0xc18ff0, 663 B x 2 = 1,326 B).
//      Canonical tier1 recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include.

#include "source2/tier1/utloctree.h"

int CUtlOctree::SubdivideNode(int nNode) {
    if (m_Nodes[nNode].m_Box.m_Size.x == 1 && m_Nodes[nNode].m_Box.m_Size.y == 1 && m_Nodes[nNode].m_Box.m_Size.z == 1) {
        return 0;
    }

    int nChildCount = 0;
    for (int i = 0; i < OCTREE_CHILD_COUNT; ++i) {
        int nChildX = (i >> 0) & 1;
        int nChildY = (i >> 1) & 1;
        int nChildZ = (i >> 2) & 1;
        const OctreeBox_t& box = m_Nodes[nNode].m_Box;
        int nHalfX = (box.m_Size.x + 1) / 2;
        int nHalfY = (box.m_Size.y + 1) / 2;
        int nHalfZ = (box.m_Size.z + 1) / 2;

        OctreeBox_t child;
        child.m_Origin.x = box.m_Origin.x + (nChildX ? nHalfX : 0);
        child.m_Origin.y = box.m_Origin.y + (nChildY ? nHalfY : 0);
        child.m_Origin.z = box.m_Origin.z + (nChildZ ? nHalfZ : 0);
        child.m_Size.x = nChildX ? box.m_Size.x - nHalfX : nHalfX;
        child.m_Size.y = nChildY ? box.m_Size.y - nHalfY : nHalfY;
        child.m_Size.z = nChildZ ? box.m_Size.z - nHalfZ : nHalfZ;

        if (child.HasVolume()) {
            int nChild;
            if (m_FreeNodes.Count() == 0) {
                nChild = m_Nodes.AddToTail();
            } else {
                nChild = m_FreeNodes[m_FreeNodes.Count() - 1];
                --m_FreeNodes.m_Size;
            }
            m_Nodes[nNode].m_nChildren[nChildCount++] = nChild;
            m_Nodes[nChild].m_Box = child;
            InitChildren(m_Nodes[nChild]);
        }
    }
    return nChildCount;
}
