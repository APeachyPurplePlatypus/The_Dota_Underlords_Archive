// src: guess - recursively checks whether an integer 3D point lies on the boundary of or inside an octree node
// server.dll:0xbf6c00 (244 B), twin: client.dll:0xc184b0 (244 B)

#include <stdint.h>

struct COctreeNode {
    int32_t m_nMinX;         // +0x00
    int32_t m_nMinY;         // +0x04
    int32_t m_nMinZ;         // +0x08
    int32_t m_nSizeX;        // +0x0c
    int32_t m_nSizeY;        // +0x10
    int32_t m_nSizeZ;        // +0x14
    int32_t m_aChildren[8];  // +0x18..+0x38
};

struct COctreeVolume {
    int32_t m_nCount;        // +0x00
    int32_t m_nPad04;        // +0x04
    COctreeNode* m_pNodes;   // +0x08

    bool IsPointOnBoundary(int32_t nNode, int32_t x, int32_t y, int32_t z) const;
};

bool COctreeVolume::IsPointOnBoundary(int32_t nNode, int32_t x, int32_t y, int32_t z) const {
    if (nNode < 0 || nNode >= m_nCount) {
        return false;
    }
    const COctreeNode& node = m_pNodes[nNode];
    int32_t minX = node.m_nMinX;
    if (x < minX) {
        return false;
    }
    int32_t minY = node.m_nMinY;
    if (y < minY) {
        return false;
    }
    int32_t minZ = node.m_nMinZ;
    if (z < minZ) {
        return false;
    }
    int32_t maxX = minX + node.m_nSizeX;
    if (x > maxX) {
        return false;
    }
    int32_t maxY = minY + node.m_nSizeY;
    if (y > maxY) {
        return false;
    }
    int32_t maxZ = minZ + node.m_nSizeZ;
    if (z > maxZ) {
        return false;
    }
    if ((x == minX || x == maxX) && (y == minY || y == maxY) && (z == minZ || z == maxZ)) {
        return true;
    }
    for (int i = 0; i < 8; ++i) {
        if (IsPointOnBoundary(node.m_aChildren[i], x, y, z)) {
            return true;
        }
    }
    return false;
}
