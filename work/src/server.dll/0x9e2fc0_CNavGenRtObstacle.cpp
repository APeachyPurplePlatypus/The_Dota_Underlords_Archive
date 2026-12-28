// src: RTTI (.?AVCNavGenRtObstacle@@ in server.dll), str ("CNavGenParams", "NavTileSize", "NavCellSize" in server.dll)
#include <float.h>
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/mathlib/vector_inlines.h"
#include "source2/navlib_volumes.h"

extern QAngle vec3_angle; // src: server.dll:0x12557b0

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
    if (g_pTheNavMesh) {
        CNavGenParams params = g_pTheNavMesh->GetGenParams();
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
