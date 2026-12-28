// src: RTTI CNavVolumeSphericalShell (server.dll:0xbadcd0, 394 B, 1 chunk, 0 relocs);
//      navlib_volumes.h CNavVolumeSphericalShell::IntersectsBox (vtable slot 8 +0x40);
//      public Source 2 SDK mathlib/mathlib.h CalcSqrDistanceToAABB.
// Recipe: tier1 area, 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include "source2/navlib_volumes.h"

// src: public Source 2 SDK mathlib/mathlib.h CalcSqrDistanceToAABB
static inline float CalcSqrDistanceToAABB(const AABB_t& box, const NavVector3& pt) {
    float dx = 0.0f;
    if (pt.x < box.m_vMinBounds.x)
        dx = box.m_vMinBounds.x - pt.x;
    else if (pt.x > box.m_vMaxBounds.x)
        dx = pt.x - box.m_vMaxBounds.x;

    float dy = 0.0f;
    if (pt.y < box.m_vMinBounds.y)
        dy = box.m_vMinBounds.y - pt.y;
    else if (pt.y > box.m_vMaxBounds.y)
        dy = pt.y - box.m_vMaxBounds.y;

    float dz = 0.0f;
    if (pt.z < box.m_vMinBounds.z)
        dz = box.m_vMinBounds.z - pt.z;
    else if (pt.z > box.m_vMaxBounds.z)
        dz = pt.z - box.m_vMaxBounds.z;

    return dx * dx + dy * dy + dz * dz;
}

// src: server.dll:0xbadcd0 (394 B, 1 chunk, 0 relocs)
bool CNavVolumeSphericalShell::IntersectsBox(const AABB_t& box) const {
    float flOuterRadius = m_flRadius;
    bool bInOuter = CalcSqrDistanceToAABB(box, m_vCenter) < (flOuterRadius * flOuterRadius);
    float flInnerRadius = m_flRadiusInner;
    bool bInInner = CalcSqrDistanceToAABB(box, m_vCenter) < (flInnerRadius * flInnerRadius);
    return bInOuter && !bInInner;
}
