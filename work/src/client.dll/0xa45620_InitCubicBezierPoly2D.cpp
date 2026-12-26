// src: disasm client.dll:0xa45620 (870 B, 11-chunk chain), server.dll:0xb10e50 (870 B twin), called by EvalCubicBezier2DAtX (client.dll:0xa43cd0);
//      Maya animEngine checkMonotonic + bezToPower cubic Bezier polynomial builder.
// src: guess - InitCubicBezierPoly2D (clamps Bezier X handles for monotonicity and converts to power basis).

#include <math.h>
#include <stddef.h>
#include <stdint.h>

struct CubicBezierPoly2D {
    bool m_bValid;        // +0x00 guess: name
    bool m_bMonotonic;    // +0x01 guess: name
    bool m_bIsLinear;     // +0x02 guess: name
    float m_flStartX;     // +0x04 guess: name
    float m_flEndX;       // +0x08 guess: name
    float m_flPolyX[4];   // +0x0c guess: name
    float m_flPolyY[4];   // +0x1c guess: name
};
static_assert(offsetof(CubicBezierPoly2D, m_bIsLinear) == 0x02, "CubicBezierPoly2D::m_bIsLinear");
static_assert(offsetof(CubicBezierPoly2D, m_flStartX) == 0x04, "CubicBezierPoly2D::m_flStartX");
static_assert(offsetof(CubicBezierPoly2D, m_flPolyX) == 0x0c, "CubicBezierPoly2D::m_flPolyX");
static_assert(offsetof(CubicBezierPoly2D, m_flPolyY) == 0x1c, "CubicBezierPoly2D::m_flPolyY");
static_assert(sizeof(CubicBezierPoly2D) == 0x2c, "CubicBezierPoly2D size");

extern float g_flTolerance;
static bool s_bEpsInitialized = false;

static inline void InitTolerance() {
    if (!s_bEpsInitialized) {
        float flEps = 1.0f;
        while (flEps + 1.0 > 1.0) {
            flEps *= 0.5f;
        }
        flEps += flEps;
        s_bEpsInitialized = true;
        g_flTolerance = flEps;
    }
}

static inline void CheckMonotonic(float& x1, float& x2) {
    float d = 1.0f - x2;
    if (x1 < 0.0f) {
        x1 = 0.0f;
    }
    if (d < 0.0f) {
        d = 0.0f;
    }
    if (x1 > 1.0f || d > 1.0f) {
        float x1Minus2 = x1 - 2.0f;
        float test = (x1Minus2 + d) * x1 + (d - 2.0f) * d + 1.0f;
        if (test + g_flTolerance > 0.0f) {
            float flTol = g_flTolerance;
            if (flTol + x1 < 4.0 / 3.0) {
                float x1Minus1 = x1 - 1.0f;
                float root = sqrtf(x1Minus2 * x1Minus2 - 4.0f * x1Minus1 * x1Minus1);
                float hi = 0.5f * root - 0.5f * x1Minus2;
                if (flTol + d > hi) {
                    d = hi - flTol;
                } else {
                    float lo = (-x1Minus2 - root) * 0.5f;
                    if (d < lo + flTol) {
                        d = lo + flTol;
                    }
                }
            } else {
                x1 = static_cast<float>(4.0 / 3.0 - flTol);
                d = static_cast<float>(1.0 / 3.0 - flTol);
            }
        }
    }
    x2 = 1.0f - d;
}

static inline void BezToPower(float a1, float b1, float c1, float d1, float* a2, float* b2, float* c2, float* d2) {
    float a = b1 - a1;
    float b = c1 - b1;
    float c = d1 - c1;
    float d = b - a;
    *a2 = c - b - d;
    *b2 = 3.0f * d;
    *c2 = 3.0f * a;
    *d2 = a1;
}

void InitCubicBezierPoly2D(CubicBezierPoly2D* pCurve, float x[4], float y[4]) {
    InitTolerance();
    if (!pCurve) {
        return;
    }

    float flSpanX = x[3] - x[0];
    if (flSpanX == 0.0f) {
        return;
    }

    float flT2 = (x[2] - x[0]) / flSpanX;
    float flT1 = (x[1] - x[0]) / flSpanX;

    pCurve->m_bIsLinear = (flT1 == 1.0 / 3.0 && flT2 == 2.0 / 3.0);

    float flNewT1 = (flT1 < 0.0f) ? 0.0f : flT1;
    float flNewT2 = (flT2 > 1.0f) ? 1.0f : flT2;

    if (flNewT1 > 1.0f || flNewT2 < -1.0f) {
        CheckMonotonic(flNewT1, flNewT2);
    }

    if (flNewT1 != flT1) {
        x[1] = x[0] + flNewT1 * flSpanX;
        if (flT1 != 0.0f) {
            y[1] = y[0] + (y[1] - y[0]) * flNewT1 / flT1;
        }
    }

    if (flNewT2 != flT2) {
        x[2] = x[0] + flNewT2 * flSpanX;
        if (flT2 != 1.0f) {
            y[2] = y[3] - (y[3] - y[2]) * (1.0f - flNewT2) / (1.0f - flT2);
        }
    }

    pCurve->m_flStartX = x[0];
    pCurve->m_flEndX = x[3];
    BezToPower(0.0f, flNewT1, flNewT2, 1.0f, &pCurve->m_flPolyX[3], &pCurve->m_flPolyX[2], &pCurve->m_flPolyX[1], &pCurve->m_flPolyX[0]);
    BezToPower(y[0], y[1], y[2], y[3], &pCurve->m_flPolyY[3], &pCurve->m_flPolyY[2], &pCurve->m_flPolyY[1], &pCurve->m_flPolyY[0]);
}
