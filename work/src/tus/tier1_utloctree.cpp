// tier1 octree over an integer grid.
// src: str "CUtlOctree" (server.dll:0xbf79e0); server.dll 0xbf5b70..0xbf7e50, client.dll 0xc17420..0xc19700.

#include <algorithm>
#include <string.h>

#include "../../include/source2/tier1/utlbuffer_inlines.h"
#include "../../include/source2/tier1/utloctree.h"
#include "../../include/source2/tier1/utlstack.h"

CUtlOctree::CUtlOctree() { Reset(); }

CUtlOctree::~CUtlOctree() {}

void CUtlOctree::Reset() { Init(2, 2, 2); }

void CUtlOctree::Init(int nCornersX, int nCornersY, int nCornersZ) {
    m_Nodes.Purge();
    m_FreeNodes.Purge();

    m_Nodes.AddToTail();
    OctreeNode_t& root = m_Nodes[0];
    InitChildren(root);
    root.m_Box.m_Origin.x = 0;
    root.m_Box.m_Origin.y = 0;
    root.m_Box.m_Origin.z = 0;
    root.m_Box.m_Size.x = nCornersX - 1;
    root.m_Box.m_Size.y = nCornersY - 1;
    root.m_Box.m_Size.z = nCornersZ - 1;
}

int CUtlOctree::FindDeepestLeaf(int* pLeaf, int nNode, int nDepth, const Vector& vPos) const {
    if (!IsValidNode(nNode)) {
        return -1;
    }
    const OctreeNode_t& node = m_Nodes[nNode];
    if (!node.m_Box.Contains(vPos)) {
        return -1;
    }
    int nDeepest = -1;
    int nDeepestLeaf = -1;
    for (int i = 0; i < OCTREE_CHILD_COUNT; ++i) {
        int nLeaf;
        int nLeafDepth = FindDeepestLeaf(&nLeaf, node.m_nChildren[i], nDepth + 1, vPos);
        if (nLeafDepth > nDeepest) {
            nDeepest = nLeafDepth;
            nDeepestLeaf = nLeaf;
        }
    }
    if (nDeepest >= 0) {
        *pLeaf = nDeepestLeaf;
        return nDeepest;
    }
    *pLeaf = nNode;
    return nDepth;
}

int CUtlOctree::FindLeaf(const Vector& vNormalizedPos) const {
    const OctreeCoord_t& size = m_Nodes[0].m_Box.m_Size;
    Vector vPos;
    vPos.x = (size.x + 1) * vNormalizedPos.x - 0.5f;
    vPos.y = (size.y + 1) * vNormalizedPos.y - 0.5f;
    vPos.z = (size.z + 1) * vNormalizedPos.z - 0.5f;
    if (vPos.x > size.x) {
        vPos.x = size.x;
    } else if (vPos.x < 0.0f) {
        vPos.x = 0.0f;
    }
    if (vPos.y > size.y) {
        vPos.y = size.y;
    } else if (vPos.y < 0.0f) {
        vPos.y = 0.0f;
    }
    if (vPos.z > size.z) {
        vPos.z = size.z;
    } else if (vPos.z < 0.0f) {
        vPos.z = 0.0f;
    }
    int nLeaf;
    FindDeepestLeaf(&nLeaf, 0, 0, vPos);
    return nLeaf;
}

int CUtlOctree::FindDeepestNeighbor(int* pLeaf, int nNode, int nDepth, const Vector& vPos, const OctreeBox_t& reference,
                                    const OctreeBox_t& bounds, int bMatchX, int bMatchY, int bMatchZ) const {
    if (nNode < 0) {
        return -1;
    }
    const OctreeNode_t& node = m_Nodes[nNode];
    if (!node.m_Box.Contains(vPos)) {
        return -1;
    }
    OctreeBox_t box = node.m_Box;
    if (bMatchX) {
        box.m_Origin.x = reference.m_Origin.x;
        box.m_Size.x = reference.m_Size.x;
    }
    if (bMatchY) {
        box.m_Origin.y = reference.m_Origin.y;
        box.m_Size.y = reference.m_Size.y;
    }
    if (bMatchZ) {
        box.m_Origin.z = reference.m_Origin.z;
        box.m_Size.z = reference.m_Size.z;
    }
    box.ClipTo(bounds);
    if (!box.HasVolume()) {
        return -1;
    }
    int nDeepest = -1;
    int nDeepestLeaf = -1;
    for (int i = 0; i < OCTREE_CHILD_COUNT; ++i) {
        int nLeaf;
        int nLeafDepth = FindDeepestNeighbor(&nLeaf, node.m_nChildren[i], nDepth + 1, vPos, reference, bounds, bMatchX,
                                             bMatchY, bMatchZ);
        if (nLeafDepth > nDeepest) {
            nDeepest = nLeafDepth;
            nDeepestLeaf = nLeaf;
        }
    }
    if (nDeepest >= 0) {
        *pLeaf = nDeepestLeaf;
        return nDeepest;
    }
    *pLeaf = nNode;
    return nDepth;
}

bool CUtlOctree::IsNodeCorner(int nNode, int x, int y, int z) const {
    if (!IsValidNode(nNode)) {
        return false;
    }
    const OctreeNode_t& node = m_Nodes[nNode];
    if (!node.m_Box.Contains(x, y, z)) {
        return false;
    }
    if (node.m_Box.IsCorner(x, y, z)) {
        return true;
    }
    for (int i = 0; i < OCTREE_CHILD_COUNT; ++i) {
        if (IsNodeCorner(node.m_nChildren[i], x, y, z)) {
            return true;
        }
    }
    return false;
}

static void AddCornerWeight(int* pIndices, float* pWeights, int& nCount, int nIndex, float flWeight) {
    if (flWeight == 0.0f) {
        return;
    }
    for (int i = 0; i < nCount; ++i) {
        if (pIndices[i] == nIndex) {
            pWeights[i] += flWeight;
            return;
        }
    }
    pIndices[nCount] = nIndex;
    pWeights[nCount] = flWeight;
    ++nCount;
}

void AddBoxCornerWeights(int* pIndices, float* pWeights, int& nCount, const OctreeCoord_t& point, const OctreeBox_t& box,
                         const OctreeBox_t& grid, float flWeight, int nMaxCount) {
    if (flWeight == 0.0f) {
        return;
    }
    float flX = (float)(point.x - box.m_Origin.x) / box.m_Size.x;
    float flY = (float)(point.y - box.m_Origin.y) / box.m_Size.y;
    float flZ = (float)(point.z - box.m_Origin.z) / box.m_Size.z;
    for (int i = 0; i < OCTREE_CHILD_COUNT; ++i) {
        OctreeCoord_t corner = GetBoxCorner(box, i);
        AddCornerWeight(pIndices, pWeights, nCount, GetCornerIndex(grid, corner), flWeight * (((i & 1) ? flX : 1.0f - flX) * (((i & 2) ? flY : 1.0f - flY) * ((i & 4) ? flZ : 1.0f - flZ))));
    }
}

void CUtlOctree::GetCornerIndices(CUtlVector<int>& cornerIndices) const {
    cornerIndices.Purge();
    AddCornerIndices(0, cornerIndices);
    std::sort_heap(cornerIndices.begin(), cornerIndices.end());

    int nLast = -1;
    for (int i = 0; i < cornerIndices.Count(); ++i) {
        if (nLast != cornerIndices[i]) {
            nLast = cornerIndices[i];
        } else {
            cornerIndices[i] = -1;
        }
    }

    int nRead = 0;
    int nWrite = 0;
    for (; nWrite < cornerIndices.Count(); ++nWrite) {
        while (nRead < cornerIndices.Count() && cornerIndices[nRead] == -1) {
            ++nRead;
        }
        if (nRead >= cornerIndices.Count() || cornerIndices[nRead] == -1) {
            break;
        }
        cornerIndices[nWrite] = cornerIndices[nRead];
        ++nRead;
    }
    cornerIndices.RemoveMultipleFromTail(cornerIndices.Count() - nWrite);
}

void CUtlOctree::AddCornerIndices(int nNode, CUtlVector<int>& cornerIndices) const {
    if (!IsValidNode(nNode)) {
        return;
    }
    const OctreeNode_t& node = m_Nodes[nNode];
    for (int i = 0; i < OCTREE_CHILD_COUNT; ++i) {
        cornerIndices.AddToTail(GetCornerIndex(m_Nodes[0].m_Box, GetBoxCorner(node.m_Box, i)));
        std::push_heap(cornerIndices.begin(), cornerIndices.end());
    }
    for (int i = 0; i < OCTREE_CHILD_COUNT; ++i) {
        AddCornerIndices(node.m_nChildren[i], cornerIndices);
    }
}

int CUtlOctree::SubdivideNode(int nNode) {
    if (m_Nodes[nNode].m_Box.m_Size.x == 1 && m_Nodes[nNode].m_Box.m_Size.y == 1 && m_Nodes[nNode].m_Box.m_Size.z == 1) {
        return 0;
    }
    int nChildCount = 0;
    for (int i = 0; i < OCTREE_CHILD_COUNT; ++i) {
        const OctreeBox_t& box = m_Nodes[nNode].m_Box;
        int nHalfX = (box.m_Size.x + 1) / 2;
        int nHalfY = (box.m_Size.y + 1) / 2;
        int nHalfZ = (box.m_Size.z + 1) / 2;
        OctreeBox_t child;
        child.m_Origin.x = box.m_Origin.x + ((i & 1) ? nHalfX : 0);
        child.m_Origin.y = box.m_Origin.y + ((i & 2) ? nHalfY : 0);
        child.m_Origin.z = box.m_Origin.z + ((i & 4) ? nHalfZ : 0);
        child.m_Size.x = (i & 1) ? box.m_Size.x - nHalfX : nHalfX;
        child.m_Size.y = (i & 2) ? box.m_Size.y - nHalfY : nHalfY;
        child.m_Size.z = (i & 4) ? box.m_Size.z - nHalfZ : nHalfZ;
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

bool CUtlOctree::Unserialize(CUtlBuffer& buf) {
    char szTag[260];
    buf.GetString(szTag);
    if (strcmp(szTag, "CUtlOctree") != 0) {
        return false;
    }
    buf.GetInt();
    int nCornersX = buf.GetInt();
    int nCornersY = buf.GetInt();
    int nCornersZ = buf.GetInt();
    Init(nCornersX, nCornersY, nCornersZ);

    unsigned char nSubdivideBits = buf.GetUnsignedChar();
    int nBit = 0;
    CUtlStack<int, CUtlMemoryKV3<int> > pendingNodes;
    pendingNodes.Push(0);
    while (pendingNodes.Count() != 0) {
        int nNode = pendingNodes.Top();
        pendingNodes.Pop();
        if (nSubdivideBits & (1 << nBit)) {
            int nChildCount = SubdivideNode(nNode);
            for (int i = 0; i < nChildCount; ++i) {
                int nChild = m_Nodes[nNode].m_nChildren[i];
                pendingNodes.Push(nChild);
            }
        }
        if (++nBit == 8) {
            nBit = 0;
            nSubdivideBits = buf.GetUnsignedChar();
        }
    }
    return true;
}
