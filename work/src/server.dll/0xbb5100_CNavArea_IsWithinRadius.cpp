// src: guess - test whether position is within radius of nav area bounds and surface (server.dll:0xbb5100)
#include <stddef.h>
#include <stdint.h>
#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"

struct CNavAreaBounds {
    uint64_t m_nId;             // +0x00
    Vector m_vCorner[4];        // +0x08..+0x38
    Vector m_vCenter;           // +0x38..+0x44
    float m_flInvDxCorners;     // +0x44
    float m_flInvDyCorners;     // +0x48
    uint32_t m_nFlags;          // +0x4c
    Vector m_vMins;             // +0x50
    Vector m_vMaxs;             // +0x5c

    void GetClosestPointOnArea(Vector* pOut, const Vector& pos) const; // src: server.dll:0xbb2d90

    inline float GetDistSqrWithin(const Vector& pos, float flMaxDistSqr) const {
        float dx = 0.0f;
        if (pos.x < m_vMins.x)
            dx = m_vMins.x - pos.x;
        else if (pos.x > m_vMaxs.x)
            dx = pos.x - m_vMaxs.x;

        float dy = 0.0f;
        if (pos.y < m_vMins.y)
            dy = m_vMins.y - pos.y;
        else if (pos.y > m_vMaxs.y)
            dy = pos.y - m_vMaxs.y;

        float dz = 0.0f;
        if (pos.z < m_vMins.z)
            dz = m_vMins.z - pos.z;
        else if (pos.z > m_vMaxs.z)
            dz = pos.z - m_vMaxs.z;

        if (dy * dy + dx * dx + dz * dz >= flMaxDistSqr)
            return -1.0f;

        Vector vClosest;
        GetClosestPointOnArea(&vClosest, pos);
        float cx = pos.x - vClosest.x;
        float cy = pos.y - vClosest.y;
        float cz = pos.z - vClosest.z;
        float flDistSqr = cy * cy + cx * cx + cz * cz;
        if (flDistSqr >= flMaxDistSqr)
            return -1.0f;
        return flDistSqr;
    }

    bool IsWithinRadius(const Vector& pos, float flRadius) const;
};
static_assert(offsetof(CNavAreaBounds, m_vMins) == 0x50, "CNavAreaBounds::m_vMins");
static_assert(offsetof(CNavAreaBounds, m_vMaxs) == 0x5c, "CNavAreaBounds::m_vMaxs");

// server.dll:0xbb5100
bool CNavAreaBounds::IsWithinRadius(const Vector& pos, float flRadius) const {
    return GetDistSqrWithin(pos, flRadius * flRadius) >= 0.0f;
}
