// src: guess - 2D convex polygon point containment classification (0=boundary, 1=strictly inside, 2=outside; server.dll:0xbc5380, 334 B)
#include <xmmintrin.h>

#include "source2/mathlib_types.h"

static inline float FastSqrt(float x) {
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x)));
}

static inline float DotProduct2D(const Vector2D& a, const Vector2D& b) {
    return a.x * b.x + a.y * b.y;
}

static inline float Vector2DNormalize(Vector2D& v) {
    float flLen = FastSqrt(v.x * v.x + v.y * v.y);
    if (flLen != 0.0f) {
        float flInv = 1.0f / flLen;
        v.x *= flInv;
        v.y *= flInv;
    } else {
        v.x = v.y = 0.0f;
    }
    return flLen;
}

int TestPointInConvexPolygon2D(int nVertCount, const Vector2D* pVerts, const Vector2D& pt, float flEpsilon) {
    bool bStrictlyInside = true;
    for (int i = 0; i < nVertCount; ++i) {
        const Vector2D& v0 = pVerts[i];
        const Vector2D& v1 = pVerts[(i + 1) % nVertCount];
        Vector2D vNormal;
        vNormal = { v0.y - v1.y, v1.x - v0.x };
        Vector2DNormalize(vNormal);

        Vector2D vDelta = { pt.x - v0.x, pt.y - v0.y };
        float flDist = DotProduct2D(vDelta, vNormal);
        if (flDist > flEpsilon) {
            return 2;
        }
        bStrictlyInside = bStrictlyInside && (flDist < -flEpsilon);
    }
    return bStrictlyInside ? 1 : 0;
}
