// src: RTTI (.?AVCNavGenRtObstacle@@ in server.dll), str ("CNavGenParams", "NavTileSize", "NavCellSize" in server.dll)
#include <float.h>
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/mathlib/vector_inlines.h"
#include "source2/navlib_volumes.h"

extern QAngle vec3_angle; // src: server.dll:0x12557b0

// src: server.dll:0xbbcad7..0xbbcdc7 (KeyValues "NavSystem" loader into g_DefaultNavGenParams at 0x11360d0, size 0x90)
struct CNavGenParams {
    int32_t m_nVersion;                         // +0x00
    float m_flTileSize;                         // +0x04 ("NavTileSize")
    float m_flCellSize;                         // +0x08 ("NavCellSize")
    float m_flCellHeight;                       // +0x0c ("NavCellHeight")
    int32_t m_nMinRegionSize;                   // +0x10 ("NavRegionMinSize")
    int32_t m_nMergedRegionSize;                // +0x14 ("NavRegionMergeSize")
    float m_flDetailSampleDistance;             // +0x18 ("NavDetailSampleDistance")
    float m_flDetailSampleMaxError;             // +0x1c ("NavDetailSampleMaxError")
    int32_t m_nMaxEdgeLength;                   // +0x20 ("NavEdgeMaxLen")
    float m_flMaxEdgeError;                     // +0x24 ("NavEdgeMaxError")
    int32_t m_nVertsPerPoly;                    // +0x28 ("NavVertsPerPoly")
    float m_flSmallAreaOnEdgeRemovalSize;       // +0x2c ("NavSmallAreaOnEdgeRemovalSize")
    int32_t m_nHullCount;                       // +0x30 ("NavAgentNumHulls")
    float m_flHullRadius[3];                    // +0x34 ("NavAgentRadius_%d")
    float m_flHullHeight[3];                    // +0x40 ("NavAgentHeight_%d")
    float m_flHullMaxClimb[3];                  // +0x4c ("NavAgentMaxClimb_%d")
    int32_t m_nHullMaxSlope[3];                 // +0x58 ("NavAgentMaxSlope_%d")
    float m_flHullMaxJumpDownDist[3];           // +0x64 ("NavAgentMaxJumpDownDist_%d")
    float m_flHullMaxJumpHorizDistBase[3];      // +0x70 ("NavAgentMaxJumpHorizDistBase_%d")
    float m_flHullMaxJumpUpDist[3];             // +0x7c ("NavAgentMaxJumpUpDist_%d")
    int32_t m_nBorderErosion;                   // +0x88 guess: navgen border parameter
    int32_t m_nOptimizeDynamicObstacles;        // +0x8c guess: navgen dynamic-obstacle flag
};
static_assert(sizeof(CNavGenParams) == 0x90, "CNavGenParams size");
static_assert(offsetof(CNavGenParams, m_flTileSize) == 0x04, "CNavGenParams::m_flTileSize");
static_assert(offsetof(CNavGenParams, m_flCellSize) == 0x08, "CNavGenParams::m_flCellSize");

class CNavMeshGenView : public CNavMesh {
public:
    CNavGenParams GetGenParams() const { return m_GenParams; }

    int32_t m_nLadderAlloc;       // +0x108
    int32_t m_nLadderGrow;        // +0x10c
    void* m_pCustomData110;       // +0x110
    void* m_pCustomData118;       // +0x118
    void* m_pCustomData120;       // +0x120
    CNavGenParams m_GenParams;    // +0x128
};
static_assert(offsetof(CNavMeshGenView, m_GenParams) == 0x128, "CNavMeshGenView::m_GenParams");

// src: RTTI (.?AVCNavGenRtObstacle@@ in server.dll)
class CNavGenRtObstacle {
public:
    virtual ~CNavGenRtObstacle();
    virtual void GetWorldBounds(Vector& vMins, Vector& vMaxs) const; // src: guess - server.dll:0x9e2f40 (127 B)
    virtual void GetBounds(Vector& vOrigin, Vector& vMins, Vector& vMaxs, QAngle& angAngles) const; // src: guess - server.dll:0x9e2fc0 (266 B)

    int32_t m_nTileX; // +0x08
    int32_t m_nTileY; // +0x0c
};
static_assert(offsetof(CNavGenRtObstacle, m_nTileX) == 0x08, "CNavGenRtObstacle::m_nTileX");
static_assert(offsetof(CNavGenRtObstacle, m_nTileY) == 0x0c, "CNavGenRtObstacle::m_nTileY");

static inline float GetNavGenTileWorldSize() {
    CNavMeshGenView* pMesh = static_cast<CNavMeshGenView*>(g_pTheNavMesh);
    if (pMesh) {
        CNavGenParams params = pMesh->GetGenParams();
        return params.m_flTileSize * params.m_flCellSize;
    }
    return 0.0f;
}

void CNavGenRtObstacle::GetWorldBounds(Vector& vMins, Vector& vMaxs) const {
    float flTileSize = GetNavGenTileWorldSize();
    Vector vMin(static_cast<float>(m_nTileX) * flTileSize, static_cast<float>(m_nTileY) * flTileSize, -FLT_MAX);
    Vector vMax(vMin.x + flTileSize, vMin.y + flTileSize, FLT_MAX);
    vMins = vMin;
    vMaxs = vMax;
}

void CNavGenRtObstacle::GetBounds(Vector& vOrigin, Vector& vMins, Vector& vMaxs, QAngle& angAngles) const {
    Vector vWorldMins, vWorldMaxs;
    CNavGenRtObstacle::GetWorldBounds(vWorldMins, vWorldMaxs);
    vOrigin = (vWorldMaxs + vWorldMins) * 0.5f;
    vMins = vWorldMins - vOrigin;
    vMaxs = vWorldMaxs - vOrigin;
    angAngles = vec3_angle;
}
