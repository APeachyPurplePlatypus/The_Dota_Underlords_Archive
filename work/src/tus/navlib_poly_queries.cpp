// Source 2 navlib CNavPoly geometric query methods.
// src: RTTI (.?AVCNavPoly@@ in server.dll);
//      server.dll:0xbb3d60 (CNavPoly::GetZ, 989 B, 2 chunks).
// Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include.

#include <float.h>
#include <math.h>

#include "source2/navlib_volumes.h"
#include "source2/tier0/basetypes.h"

// src: server.dll:0xbb3d60 (inlined 2D triangle barycentric helper invoked twice in CNavPoly::GetZ;
//      proven by home-slot spill of y and 0x120 stack frame); guess: name
static inline float ComputeBarycentric2D(const Vector& v0, const Vector& v1, const Vector& v2, float x, float y, float& u, float& v) {
    float e1x = v1.x - v0.x;
    float e1y = v1.y - v0.y;
    float e2x = v2.x - v0.x;
    float e2y = v2.y - v0.y;
    float dx = x - v0.x;
    float dy = y - v0.y;

    float det = e2x * e1y - e2y * e1x;
    if (fabsf(det) <= FLT_EPSILON) {
        u = 0.0f;
        v = 0.0f;
        return -1.0f;
    }

    v = (dx * e1y - dy * e1x) / det;
    if (fabsf(e1x) > fabsf(e1y)) {
        u = (dx - e2x * v) / e1x;
    } else {
        u = (dy - e2y * v) / e1y;
    }
    return det;
}

// src: server.dll:0xbb3d60 (989 B, 2 chunks); SDK name CNavArea::GetZ / CNavPoly::GetZ
float CNavPoly::GetZ(float x, float y) const {
    Vector2D pos = { x, y };
    int k = GetClosestCorner2D(pos);

    int n = m_nVertCount;
    Vector v1 = m_aVerts[(k + n - 1) % n];
    Vector v0 = m_aVerts[k];
    Vector v2 = m_aVerts[(k + 1) % n];

    float u, v;
    float det = ComputeBarycentric2D(v0, v1, v2, x, y, u, v);

    if (m_nVertCount > 3) {
        float flErr1 = Max(Max(Max(-u, -v), u + v - 1.0f), 0.0f);
        if (det < 0.0f || flErr1 > 0.0f) {
            int k2 = (k + 2) % n;
            Vector w1 = m_aVerts[(k2 + n - 1) % n];
            Vector w0 = m_aVerts[k2];
            Vector w2 = m_aVerts[(k2 + 1) % n];

            float u2, v2b;
            float det2 = ComputeBarycentric2D(w0, w1, w2, x, y, u2, v2b);
            if (det2 > 0.0f) {
                if (det < 0.0f || Max(Max(Max(-u2, -v2b), u2 + v2b - 1.0f), 0.0f) < flErr1) {
                    v1 = w1;
                    v0 = w0;
                    v2 = w2;
                    u = u2;
                    v = v2b;
                }
            }
        }
    }

    return (v1.z - v0.z) * u + v0.z + (v2.z - v0.z) * v;
}
