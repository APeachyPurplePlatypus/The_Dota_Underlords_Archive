// src: RTTI (.?AVCNavVolumeMarkupVolume@@ in server.dll);
//      schema (work/schemas/server.dll.json: CNavVolumeMarkupVolume 0xe0, base CNavVolume 0x78);
//      reuses work/include/source2/navlib_volumes.h read-only;
//      callees (server.dll:0xbb7910 NavBoxOverlapsPolygon, server.dll:0xbaf070 DrawNavAreaDebug, server.dll:0xbaf5c0 NavAreaFilter_t::Passes).
// Reconstructed Source 2 server CNavVolumeMarkupVolume::ContainsArea (server.dll:0xa55cf0, 190 B).

#include "../../include/source2/navlib_volumes.h"

// src: guess - server.dll:0xbb7910, tests an oriented bounding box against a convex nav polygon
extern bool NavBoxOverlapsPolygon(
    const Vector& vLocalMins,
    const Vector& vLocalMaxs,
    const matrix3x4_t& matWorldToLocal,
    const Vector* pVerts,
    int nVertCount);

class CNavVolumeMarkupVolume : public CNavVolume {
public:
    bool ContainsArea(const CNavArea* pArea) const override;

    void* m_pMarkupEntity;          // +0x78
    Vector m_vWorldMins;            // +0x80
    Vector m_vWorldMaxs;            // +0x8c
    Vector m_vLocalMins;            // +0x98
    Vector m_vLocalMaxs;            // +0xa4
    matrix3x4_t m_matWorldToLocal;  // +0xb0
};
static_assert(sizeof(CNavVolumeMarkupVolume) == 0xe0, "CNavVolumeMarkupVolume size");

struct NavVector2D {
    float x, y;
};

static inline bool NavBoxesOverlap2D(NavVector2D vMinA, NavVector2D vMaxA, const Vector& vMinB, const Vector& vMaxB) {
    return vMinA.x <= vMaxB.x && vMinB.x <= vMaxA.x && vMaxB.y >= vMinA.y && vMinB.y <= vMaxA.y;
}

// server.dll:0xa55cf0 (190 B)
bool CNavVolumeMarkupVolume::ContainsArea(const CNavArea* pArea) const {
    NavVector2D vAreaMin = { pArea->m_aVerts[6].x, pArea->m_aVerts[6].y };
    NavVector2D vAreaMax = { pArea->m_aVerts[7].x, pArea->m_aVerts[7].y };
    bool bIn = NavBoxesOverlap2D(vAreaMin, vAreaMax, m_vWorldMins, m_vWorldMaxs) &&
               NavBoxOverlapsPolygon(m_vLocalMins, m_vLocalMaxs, m_matWorldToLocal, pArea->m_aVerts, pArea->m_nVertCount);
    if (m_nDebugLevel >= 2 && !bIn) {
        DrawNavAreaDebug(pArea);
    }
    return bIn && (!m_bHasFilter || m_Filter.Passes(pArea));
}
