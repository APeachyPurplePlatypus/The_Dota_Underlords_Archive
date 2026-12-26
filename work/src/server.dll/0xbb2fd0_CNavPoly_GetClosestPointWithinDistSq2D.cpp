// src: guess - CNavPoly closest point within 2D squared distance (server.dll:0xbb2fd0, 255 B)
#include <stdint.h>

struct Vector {
    float x, y, z;
};

class CNavPoly {
public:
    virtual void Slot0() = 0;

    Vector m_vVerts[4];      // +0x08..+0x38
    Vector m_vNormal;        // +0x38..+0x44
    Vector m_vCenter;        // +0x44..+0x50
    Vector m_vMins;          // +0x50..+0x5c
    Vector m_vMaxs;          // +0x5c..+0x68
    uint32_t m_nFlags;       // +0x68
    uint16_t m_nNumVerts;    // +0x6c
    uint16_t m_nAreaId;      // +0x6e
    uint16_t m_nState;       // +0x70
    uint8_t m_bValid;        // +0x72

    void GetClosestPoint(Vector* pOut, const Vector& vPoint, bool bClampZ) const;
    float GetClosestPointWithinDistSq2D(const Vector& vPoint, float flMaxDistSq, Vector* pOut) const;
};

float CNavPoly::GetClosestPointWithinDistSq2D(const Vector& vPoint, float flMaxDistSq, Vector* pOut) const {
    float dx = 0.0f;
    if (vPoint.x < m_vMins.x) {
        dx = m_vMins.x - vPoint.x;
    } else if (vPoint.x > m_vMaxs.x) {
        dx = vPoint.x - m_vMaxs.x;
    }
    float dy = 0.0f;
    if (vPoint.y < m_vMins.y) {
        dy = m_vMins.y - vPoint.y;
    } else if (vPoint.y > m_vMaxs.y) {
        dy = vPoint.y - m_vMaxs.y;
    }
    if (dy * dy + dx * dx < flMaxDistSq) {
        Vector vClosest;
        GetClosestPoint(&vClosest, vPoint, true);
        float cdx = vPoint.x - vClosest.x;
        float cdy = vPoint.y - vClosest.y;
        float flDistSq = cdy * cdy + cdx * cdx;
        if (flDistSq < flMaxDistSq) {
            if (pOut) {
                pOut->z = vClosest.z;
                pOut->x = vClosest.x;
                pOut->y = vClosest.y;
            }
            return flDistSq;
        }
    }
    return -1.0f;
}