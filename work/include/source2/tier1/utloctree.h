#pragma once
// CUtlOctree: octree over an integer grid, used by the light probe volumes.
// src: the class writes its own name as the tag of its serialized form (str "CUtlOctree", server.dll:0xbf79e0);
//      the owner is CBaseLightProbeVolume +0x70 (server.dll:0x3b6b30 loads "<model>_octree.dat").
// guess: member and method names, and the file name; the layout comes from the constructor (server.dll:0xbf5b70) and
//        the destructor (server.dll:0xbf5d80).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "kv3.h"
#include "utlbuffer.h"
#include "utlvector.h"

// src: public SDK basetypes.h
#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif
#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif

struct OctreeCoord_t {
    int x;
    int y;
    int z;
};

// Grid box; both ends are part of the box.
struct OctreeBox_t {
    bool Contains(const Vector& vPoint) const {
        return vPoint.x >= m_Origin.x && vPoint.y >= m_Origin.y && vPoint.z >= m_Origin.z &&
               vPoint.x <= m_Origin.x + m_Size.x && vPoint.y <= m_Origin.y + m_Size.y &&
               vPoint.z <= m_Origin.z + m_Size.z;
    }
    bool Contains(int x, int y, int z) const {
        return x >= m_Origin.x && y >= m_Origin.y && z >= m_Origin.z && x <= m_Origin.x + m_Size.x &&
               y <= m_Origin.y + m_Size.y && z <= m_Origin.z + m_Size.z;
    }
    bool IsCorner(int x, int y, int z) const {
        return (x == m_Origin.x || x == m_Origin.x + m_Size.x) && (y == m_Origin.y || y == m_Origin.y + m_Size.y) &&
               (z == m_Origin.z || z == m_Origin.z + m_Size.z);
    }

    // Reduces the box to the part inside other; without a common part a size becomes zero or less.
    void ClipTo(const OctreeBox_t& other) {
        int nStartX = MAX(other.m_Origin.x, m_Origin.x);
        int nStartY = MAX(other.m_Origin.y, m_Origin.y);
        int nStartZ = MAX(other.m_Origin.z, m_Origin.z);
        int nEndX = MIN(other.m_Origin.x + other.m_Size.x, m_Origin.x + m_Size.x);
        int nEndY = MIN(other.m_Origin.y + other.m_Size.y, m_Origin.y + m_Size.y);
        int nEndZ = MIN(other.m_Origin.z + other.m_Size.z, m_Origin.z + m_Size.z);
        m_Origin.x = nStartX;
        m_Origin.y = nStartY;
        m_Origin.z = nStartZ;
        m_Size.x = nEndX - nStartX;
        m_Size.y = nEndY - nStartY;
        m_Size.z = nEndZ - nStartZ;
    }
    bool HasVolume() const { return m_Size.x > 0 && m_Size.y > 0 && m_Size.z > 0; }

    OctreeCoord_t m_Origin; // +0x00
    OctreeCoord_t m_Size;   // +0x0c
};

// Corner i of a box: bit 0 is the far x end, bit 1 the far y end, bit 2 the far z end.
inline OctreeCoord_t GetBoxCorner(const OctreeBox_t& box, int nCorner) {
    OctreeCoord_t corner;
    corner.x = box.m_Origin.x + ((nCorner & 1) ? box.m_Size.x : 0);
    corner.y = box.m_Origin.y + ((nCorner & 2) ? box.m_Size.y : 0);
    corner.z = box.m_Origin.z + ((nCorner & 4) ? box.m_Size.z : 0);
    return corner;
}

inline int GetCornerIndex(const OctreeBox_t& grid, const OctreeCoord_t& corner) {
    return (corner.z * (grid.m_Size.y + 1) + corner.y) * (grid.m_Size.x + 1) + corner.x;
}

enum { OCTREE_CHILD_COUNT = 8, OCTREE_INVALID_NODE = -1 };

struct OctreeNode_t {
    OctreeBox_t m_Box;                    // +0x00
    int m_nChildren[OCTREE_CHILD_COUNT]; // +0x18
};
static_assert(sizeof(OctreeNode_t) == 0x38, "OctreeNode_t size");

class CUtlOctree {
public:
    CUtlOctree();  // src: server.dll:0xbf5b70
    ~CUtlOctree(); // src: server.dll:0xbf5d80

    void Reset();                                        // src: server.dll:0xbf7730
    void Init(int nCornersX, int nCornersY, int nCornersZ); // src: server.dll:0xbf7560
    bool Unserialize(CUtlBuffer& buf);                   // src: server.dll:0xbf79e0

    int GetInterpolationWeights(int* pIndices, float* pWeights, const Vector& vNormalizedPos) const; // src: server.dll:0xbf5ec0, parked
    int FindLeaf(const Vector& vNormalizedPos) const;            // src: server.dll:0xbf6600
    void GetCornerIndices(CUtlVector<int>& cornerIndices) const; // src: server.dll:0xbf7180

private:
    int SubdivideNode(int nNode); // src: server.dll:0xbf7740
    void AddCornerIndices(int nNode, CUtlVector<int>& cornerIndices) const; // src: server.dll:0xbf7380
    int FindDeepestLeaf(int* pLeaf, int nNode, int nDepth, const Vector& vPos) const; // src: server.dll:0xbf6a90
    int FindDeepestNeighbor(int* pLeaf, int nNode, int nDepth, const Vector& vPos, const OctreeBox_t& reference,
                            const OctreeBox_t& bounds, int bMatchX, int bMatchY, int bMatchZ) const; // src: server.dll:0xbf67e0
    bool IsNodeCorner(int nNode, int x, int y, int z) const; // src: server.dll:0xbf6c00

    static void InitChildren(OctreeNode_t& node) {
        memset(node.m_nChildren, OCTREE_INVALID_NODE, sizeof(node.m_nChildren));
    }

    bool IsValidNode(int nNode) const { return nNode >= 0 && nNode < m_Nodes.Count(); }

    // Both use the kv3.h containers: their unsigned grow size gives the shipped code of Purge (`bts eax,0x1f`), the
    // signed one of tier1/utlmemory.h does not (see the OPEN note at CUtlMemoryFixedGrowable there).
    CUtlVectorFixedGrowableKV3<OctreeNode_t, 64> m_Nodes; // +0x000
    CUtlVectorFixedGrowableKV3<int, 64> m_FreeNodes;      // +0xe18
};
static_assert(sizeof(CUtlOctree) == 0xf30, "CUtlOctree size");
