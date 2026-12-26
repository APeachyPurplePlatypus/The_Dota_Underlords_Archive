// src: guess - intersect a ray against a CNavPoly triangle fan via IntersectRayWithTriangle (server.dll:0xbb4210)
// Area: tier1 | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/mathlib_types.h"
#include <stddef.h>
#include <stdint.h>

struct Ray_t;

float IntersectRayWithTriangle(const Ray_t& ray, const Vector& v1, const Vector& v2, const Vector& v3, bool bOneSided); // src: server.dll:0x98ec80

class CNavPoly {
public:
    virtual ~CNavPoly();

    Vector GetCorner(int i) const { return m_aVerts[i]; }
    int GetPrevCornerIndex(int i) const { return (i + m_nVertCount - 1) % m_nVertCount; }

    float IntersectRay(const Ray_t& ray) const;

    Vector m_aVerts[4];   // +0x08..+0x38
    Vector m_vCenter;     // +0x38..+0x44
    Vector m_vNormal;     // +0x44..+0x50
    Vector m_vBoundsMin;  // +0x50..+0x5c
    Vector m_vBoundsMax;  // +0x5c..+0x68
    float m_flArea;       // +0x68
    int8_t m_nVertCount;  // +0x6c
    int8_t m_nPolyByte;   // +0x6d
    int16_t m_nHullIndex; // +0x6e
};
static_assert(offsetof(CNavPoly, m_aVerts) == 0x08, "CNavPoly::m_aVerts");
static_assert(offsetof(CNavPoly, m_nVertCount) == 0x6c, "CNavPoly::m_nVertCount");
static_assert(sizeof(CNavPoly) == 0x70, "CNavPoly size");

struct CNavPolyTriangleIterator {
    const CNavPoly* m_pPoly;
    int m_nIndex;
    Vector m_v0;
    Vector m_v1;
    Vector m_v2;

    explicit CNavPolyTriangleIterator(const CNavPoly* pPoly)
        : m_pPoly(pPoly) {
        m_nIndex = pPoly->GetPrevCornerIndex(0);
        m_v0 = pPoly->GetCorner(0);
        m_v1 = pPoly->GetCorner(m_nIndex);
        m_v2 = pPoly->GetCorner(pPoly->GetPrevCornerIndex(m_nIndex));
    }

    void GetTriangle(Vector& v0, Vector& v1, Vector& v2) const {
        v0 = m_v0;
        v1 = m_v1;
        v2 = m_v2;
    }

    bool IsValid() const {
        return m_nIndex != 1;
    }

    void Advance() {
        if (m_nIndex != 1) {
            m_nIndex = m_pPoly->GetPrevCornerIndex(m_nIndex);
            m_v1 = m_pPoly->GetCorner(m_nIndex);
            m_v2 = m_pPoly->GetCorner(m_pPoly->GetPrevCornerIndex(m_nIndex));
        }
    }
};

// server.dll:0xbb4210 (428 B)
float CNavPoly::IntersectRay(const Ray_t& ray) const {
    for (CNavPolyTriangleIterator it(this); it.IsValid(); it.Advance()) {
        Vector v0, v1, v2;
        it.GetTriangle(v0, v1, v2);
        float flHit = IntersectRayWithTriangle(ray, v0, v1, v2, false);
        if (flHit > 0.0f) {
            return flHit;
        }
    }
    return -1.0f;
}
