// src: disasm
#include <cstdint>

struct Vec3Ray {
    float x;
    float y;
    float z;
};

struct CSegmentPair {
    Vec3Ray m_vStart;
    Vec3Ray m_vEnd;
};

struct CMeshFaceQuery {
    void* m_pMesh;
    uint32_t m_nFaceIndex;
    uint32_t m_nSubIndex;
};

extern void ExtractSegment(void* pMesh, int nParam, uint32_t nFace, uint32_t nSub, CSegmentPair* pOut);
extern float RaycastGeomA(void* pGeom, const Vec3Ray* pStart, const Vec3Ray* pEnd, int nFlags);
extern float RaycastGeomB(int nGeomId, void* pGeom, const Vec3Ray* pStart, const Vec3Ray* pEnd);

class CRayTesterA {
public:
    void* m_pVtable;
    void* m_pGeom;      // +0x08
    float m_flMaxDist;  // +0x10

    bool TestFace(int nParam, const CMeshFaceQuery* pQuery);
};

bool CRayTesterA::TestFace(int nParam, const CMeshFaceQuery* pQuery) {
    CSegmentPair seg;
    ExtractSegment(pQuery->m_pMesh, nParam, pQuery->m_nFaceIndex, pQuery->m_nSubIndex, &seg);
    float flHit = RaycastGeomA(m_pGeom, &seg.m_vStart, &seg.m_vEnd, 0);
    return flHit >= 0.0f && flHit <= m_flMaxDist;
}

class CRayTesterB {
public:
    void* m_pVtable;
    int m_nGeomId;      // +0x08
    void* m_pGeom;      // +0x10
    float m_flMaxDist;  // +0x18

    bool TestFace(int nParam, const CMeshFaceQuery* pQuery);
};

bool CRayTesterB::TestFace(int nParam, const CMeshFaceQuery* pQuery) {
    CSegmentPair seg;
    ExtractSegment(pQuery->m_pMesh, nParam, pQuery->m_nFaceIndex, pQuery->m_nSubIndex, &seg);
    float flHit = RaycastGeomB(m_nGeomId, m_pGeom, &seg.m_vStart, &seg.m_vEnd);
    return flHit >= 0.0f && flHit <= m_flMaxDist;
}
