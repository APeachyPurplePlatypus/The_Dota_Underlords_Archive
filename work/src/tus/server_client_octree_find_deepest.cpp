// src: guess - octree node lookup helpers (contains-point, clamp-to-root, recursive find)
//      (server.dll:0xbf67e0 / client.dll:0xc18090, 683 B x2 = 1,366 B;
//       server.dll:0xbf6a90 / client.dll:0xc18340, 211 B head + chained tails x2;
//       server.dll:0xbf6600 / client.dll:0xc17eb0, 347 B head + chained tails x2)
// Canonical recipe: tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

struct OctreeBox {
    int x;
    int y;
    int z;
    int w;
    int h;
    int d;

    bool ContainsPoint(const float* pPoint) const {
        if (pPoint[0] < x || pPoint[1] < y || pPoint[2] < z ||
            pPoint[0] > x + w || pPoint[1] > y + h || pPoint[2] > z + d) {
            return false;
        }
        return true;
    }

    OctreeBox Intersect(const OctreeBox& other) const {
        OctreeBox res;
        res.x = (other.x > x) ? other.x : x;
        res.y = (other.y > y) ? other.y : y;
        res.z = (other.z > z) ? other.z : z;
        int x1 = (other.x + other.w < x + w) ? (other.x + other.w) : (x + w);
        int y1 = (other.y + other.h < y + h) ? (other.y + other.h) : (y + h);
        int z1 = (other.z + other.d < z + d) ? (other.z + other.d) : (z + d);
        res.w = x1 - res.x;
        res.h = y1 - res.y;
        res.d = z1 - res.z;
        return res;
    }

    bool IsEmpty() const {
        return w <= 0 || h <= 0 || d <= 0;
    }

    bool Overlaps(const OctreeBox& other) const {
        return !Intersect(other).IsEmpty();
    }
};

struct OctreeNode {
    OctreeBox m_Box;
    int m_nChildren[8];
};

struct OctreeTree {
    int m_nNodeCount;
    OctreeNode* m_pNodes;

    int FindDeepestNode(int* pOutNodeIndex, int nNodeIndex, int nDepth,
                        const float* pPoint, const OctreeBox* pOverrideBox,
                        const OctreeBox* pQueryBox,
                        int bOverrideX, int bOverrideY, int bOverrideZ) const;

    int FindDeepestNodeSimple(int* pOutNodeIndex, int nNodeIndex, int nDepth,
                              const float* pPoint) const;

    int FindNodeForNormalizedPoint(const float* pNormPoint) const;
};

int OctreeTree::FindDeepestNode(int* pOutNodeIndex, int nNodeIndex, int nDepth,
                                const float* pPoint, const OctreeBox* pOverrideBox,
                                const OctreeBox* pQueryBox,
                                int bOverrideX, int bOverrideY, int bOverrideZ) const {
    if (nNodeIndex < 0)
        return -1;

    const OctreeNode& node = m_pNodes[nNodeIndex];
    if (!node.m_Box.ContainsPoint(pPoint)) {
        return -1;
    }

    OctreeBox box = node.m_Box;
    if (bOverrideX) {
        box.x = pOverrideBox->x;
        box.w = pOverrideBox->w;
    }
    if (bOverrideY) {
        box.y = pOverrideBox->y;
        box.h = pOverrideBox->h;
    }
    if (bOverrideZ) {
        box.z = pOverrideBox->z;
        box.d = pOverrideBox->d;
    }

    if (!box.Overlaps(*pQueryBox))
        return -1;

    int nBestDepth = -1;
    int nBestNode = -1;
    for (int i = 0; i < 8; i++) {
        int nChildNode;
        int nChildDepth = FindDeepestNode(&nChildNode, node.m_nChildren[i], nDepth + 1,
                                          pPoint, pOverrideBox, pQueryBox,
                                          bOverrideX, bOverrideY, bOverrideZ);
        if (nChildDepth > nBestDepth) {
            nBestDepth = nChildDepth;
            nBestNode = nChildNode;
        }
    }

    if (nBestDepth >= 0) {
        *pOutNodeIndex = nBestNode;
        return nBestDepth;
    }

    *pOutNodeIndex = nNodeIndex;
    return nDepth;
}

int OctreeTree::FindDeepestNodeSimple(int* pOutNodeIndex, int nNodeIndex, int nDepth,
                                      const float* pPoint) const {
    if (nNodeIndex < 0 || nNodeIndex >= m_nNodeCount)
        return -1;

    const OctreeNode& node = m_pNodes[nNodeIndex];
    if (!node.m_Box.ContainsPoint(pPoint)) {
        return -1;
    }

    int nBestDepth = -1;
    int nBestNode = -1;
    for (int i = 0; i < 8; i++) {
        int nChildNode;
        int nChildDepth = FindDeepestNodeSimple(&nChildNode, node.m_nChildren[i], nDepth + 1, pPoint);
        if (nChildDepth > nBestDepth) {
            nBestDepth = nChildDepth;
            nBestNode = nChildNode;
        }
    }

    if (nBestDepth >= 0) {
        *pOutNodeIndex = nBestNode;
        return nBestDepth;
    }

    *pOutNodeIndex = nNodeIndex;
    return nDepth;
}

int OctreeTree::FindNodeForNormalizedPoint(const float* pNormPoint) const {
    const OctreeNode& root = m_pNodes[0];
    float pt[3];
    pt[0] = (root.m_Box.w + 1) * pNormPoint[0] - 0.5f;
    pt[1] = (root.m_Box.h + 1) * pNormPoint[1] - 0.5f;
    pt[2] = (root.m_Box.d + 1) * pNormPoint[2] - 0.5f;
    if (pt[0] > root.m_Box.w)
        pt[0] = static_cast<float>(root.m_Box.w);
    else if (pt[0] < 0.0f)
        pt[0] = 0.0f;
    if (pt[1] > root.m_Box.h)
        pt[1] = static_cast<float>(root.m_Box.h);
    else if (pt[1] < 0.0f)
        pt[1] = 0.0f;
    if (pt[2] > root.m_Box.d)
        pt[2] = static_cast<float>(root.m_Box.d);
    else if (pt[2] < 0.0f)
        pt[2] = 0.0f;

    int nNode;
    FindDeepestNodeSimple(&nNode, 0, 0, pt);
    return nNode;
}
