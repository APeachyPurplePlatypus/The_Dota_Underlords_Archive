// src: disasm (server.dll:0xb0f500, 385 B; choreo/animcurve cubic Bezier evaluation using 0xb10e50 and 0xb111c0)
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#include <stddef.h>
#include <stdint.h>

// src: RTTI Vector2D (public/mathlib/vector2d.h, user-defined constructors match MSVC x64 hidden-return ABI)
class Vector2D {
public:
    float x, y;
    Vector2D() {}
    Vector2D(float X, float Y) : x(X), y(Y) {}
};

// src: guess - server.dll:0xb111c0 (finds real roots of polynomial of degree nDegree on [flMin, flMax])
int FindPolynomialRoots(const float* pCoeffs, int nDegree, float flMin, int bIncludeMin, float flMax, int bIncludeMax, float* pRoots);

// src: guess - cubic Bezier curve segment initialized by server.dll:0xb10e50
struct CubicBezierSegment_t {
    CubicBezierSegment_t() : m_bIsLinear(false) {}

    void Initialize(float* pX, float* pY); // src: guess - server.dll:0xb10e50

    bool m_bWeighted;   // +0x00
    bool m_bStatic;     // +0x01
    bool m_bIsLinear;   // +0x02
    float m_flStartX;   // +0x04
    float m_flEndX;     // +0x08
    float m_flPolyX[4]; // +0x0c
    float m_flPolyY[4]; // +0x1c

    float EvaluateY(float flTargetX) const {
        float flParam;
        if (m_flStartX == flTargetX) {
            flParam = 0.0f;
        } else if (m_flEndX == flTargetX) {
            flParam = 1.0f;
        } else {
            flParam = (flTargetX - m_flStartX) / (m_flEndX - m_flStartX);
        }

        if (!m_bIsLinear) {
            float flPoly[4];
            flPoly[3] = m_flPolyX[3];
            flPoly[2] = m_flPolyX[2];
            flPoly[1] = m_flPolyX[1];
            flPoly[0] = m_flPolyX[0] - flParam;
            float flRoots[6];
            if (FindPolynomialRoots(flPoly, 3, 0.0f, 1, 1.0f, 1, flRoots) == 1) {
                flParam = flRoots[0];
            } else {
                flParam = 0.0f;
            }
        }

        return ((m_flPolyY[3] * flParam + m_flPolyY[2]) * flParam + m_flPolyY[1]) * flParam + m_flPolyY[0];
    }
};
static_assert(sizeof(CubicBezierSegment_t) == 0x2c, "CubicBezierSegment_t size");
static_assert(offsetof(CubicBezierSegment_t, m_bIsLinear) == 0x02, "m_bIsLinear");
static_assert(offsetof(CubicBezierSegment_t, m_flStartX) == 0x04, "m_flStartX");
static_assert(offsetof(CubicBezierSegment_t, m_flPolyX) == 0x0c, "m_flPolyX");
static_assert(offsetof(CubicBezierSegment_t, m_flPolyY) == 0x1c, "m_flPolyY");

// src: guess - server.dll:0xb0f500 (evaluates 2D cubic Bezier curve at x = lerp(p0.x, p3.x, flFrac))
Vector2D EvalCubicBezier(float flFrac, const Vector2D& p0, const Vector2D& p1, const Vector2D& p2, const Vector2D& p3) {
    float flTargetX = (p3.x - p0.x) * flFrac + p0.x;
    CubicBezierSegment_t seg;
    {
        float x[4] = { p0.x, p1.x, p2.x, p3.x };
        float y[4] = { p0.y, p1.y, p2.y, p3.y };
        seg.Initialize(x, y);
    }
    float flY = seg.EvaluateY(flTargetX);
    return Vector2D(flTargetX, flY);
}
