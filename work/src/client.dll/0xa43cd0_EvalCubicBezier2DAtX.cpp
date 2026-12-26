// src: disasm client.dll:0xa43cd0 (385 B), callees 0xa45620 (cubic Bezier polynomial setup) and 0xa45990 (polyZeroes);
//      public Source SDK mathlib/vector2d.h (Vector2D with user-defined ctor -> hidden return pointer ABI).
// src: guess - EvalCubicBezier2DAtX (evaluates 2D cubic Bezier curve at interpolated X parameter).

#include <stddef.h>
#include <stdint.h>

class Vector2D {
public:
    float x, y;
    Vector2D() {}
    Vector2D(float ix, float iy) : x(ix), y(iy) {}
};

struct CubicBezierPoly2D {
    bool m_bValid;        // +0x00 guess: name
    bool m_bMonotonic;    // +0x01 guess: name
    bool m_bIsLinear;     // +0x02 guess: name
    float m_flStartX;     // +0x04 guess: name
    float m_flEndX;       // +0x08 guess: name
    float m_flPolyX[4];   // +0x0c guess: name
    float m_flPolyY[4];   // +0x1c guess: name

    CubicBezierPoly2D() : m_bIsLinear(false) {}

    void Build(const float xVals[4], const float yVals[4]); // src: client.dll:0xa45620

    inline void InitFromPoints(const Vector2D& p0, const Vector2D& p1, const Vector2D& p2, const Vector2D& p3) {
        float xVals[4];
        float yVals[4];
        xVals[0] = p0.x;
        xVals[1] = p1.x;
        xVals[2] = p2.x;
        xVals[3] = p3.x;
        yVals[0] = p0.y;
        yVals[1] = p1.y;
        yVals[2] = p2.y;
        yVals[3] = p3.y;
        Build(xVals, yVals);
    }
};
static_assert(offsetof(CubicBezierPoly2D, m_bIsLinear) == 0x02, "CubicBezierPoly2D::m_bIsLinear");
static_assert(offsetof(CubicBezierPoly2D, m_flStartX) == 0x04, "CubicBezierPoly2D::m_flStartX");
static_assert(offsetof(CubicBezierPoly2D, m_flPolyX) == 0x0c, "CubicBezierPoly2D::m_flPolyX");
static_assert(offsetof(CubicBezierPoly2D, m_flPolyY) == 0x1c, "CubicBezierPoly2D::m_flPolyY");
static_assert(sizeof(CubicBezierPoly2D) == 0x2c, "CubicBezierPoly2D size");

extern int FindCubicPolynomialRoots(const float* pCoeffs, int nDegree, float flMin, int bIncludeMin, float flMax, int bIncludeMax, float* pRoots); // src: client.dll:0xa45990

Vector2D EvalCubicBezier2DAtX(float t, const Vector2D& p0, const Vector2D& p1, const Vector2D& p2, const Vector2D& p3) {
    float flTargetX = (p3.x - p0.x) * t + p0.x;
    CubicBezierPoly2D curve;
    curve.InitFromPoints(p0, p1, p2, p3);

    float flParam;
    if (curve.m_flStartX == flTargetX) {
        flParam = 0.0f;
    } else if (curve.m_flEndX == flTargetX) {
        flParam = 1.0f;
    } else {
        flParam = (flTargetX - curve.m_flStartX) / (curve.m_flEndX - curve.m_flStartX);
    }

    if (!curve.m_bIsLinear) {
        float aCoeffs[4];
        aCoeffs[3] = curve.m_flPolyX[3];
        aCoeffs[2] = curve.m_flPolyX[2];
        aCoeffs[1] = curve.m_flPolyX[1];
        aCoeffs[0] = curve.m_flPolyX[0] - flParam;
        float aRoots[6];
        if (FindCubicPolynomialRoots(aCoeffs, 3, 0.0f, 1, 1.0f, 1, aRoots) == 1) {
            flParam = aRoots[0];
        } else {
            flParam = 0.0f;
        }
    }

    float flY = ((curve.m_flPolyY[3] * flParam + curve.m_flPolyY[2]) * flParam + curve.m_flPolyY[1]) * flParam + curve.m_flPolyY[0];
    return Vector2D(flTargetX, flY);
}
