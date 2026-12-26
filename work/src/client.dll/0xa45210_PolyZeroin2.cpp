// src: disasm client.dll:0xa45210 (1032 B), server.dll:0xb10a40 (1032 B twin);
//      Maya animEngine zeroin2 (Brent/Forsythe polynomial root finder with inline Horner evaluation).
// src: guess - PolyZeroin2 (finds a polynomial root in [a, b] via Brent's method).

#include <math.h>
#include <stddef.h>
#include <stdint.h>

struct Polynomial {
    float* m_pCoeffs; // +0x00 guess: name
    int m_nDegree;    // +0x08 guess: name
};
static_assert(offsetof(Polynomial, m_pCoeffs) == 0x00, "Polynomial::m_pCoeffs");
static_assert(offsetof(Polynomial, m_nDegree) == 0x08, "Polynomial::m_nDegree");

extern float g_flTolerance;

static inline float EvalPoly(const Polynomial* pPoly, float x) {
    int i = pPoly->m_nDegree;
    const float* p = pPoly->m_pCoeffs;
    float flVal = p[i];
    while (--i >= 0) {
        flVal = flVal * x + p[i];
    }
    return flVal;
}

float PolyZeroin2(float a, float b, float fa, float fb, float tol, const Polynomial* pPoly) {
    float eps2 = 2.0f * g_flTolerance;
    tol *= 0.5f;

    while (true) {
        float c = a;
        float fc = fa;
        float d = b - a;
        float e = d;

        do {
            if (fabsf(fc) < fabsf(fb)) {
                a = b;
                b = c;
                c = a;
                fa = fb;
                fb = fc;
                fc = fa;
            }

            float tol1 = eps2 * fabsf(b) + tol;
            float xm = 0.5f * (c - b);

            if (fabs((double)xm) <= (double)tol1 || fb == 0.0f) {
                return b;
            }

            if (fabs((double)e) >= (double)tol1 && fabsf(fa) > fabsf(fb)) {
                float p, q;
                float s = fb / fa;
                if (a == c) {
                    p = 2.0f * xm * s;
                    q = 1.0f - s;
                } else {
                    q = fa / fc;
                    float r = fb / fc;
                    p = s * (2.0f * xm * q * (q - r) - (b - a) * (r - 1.0f));
                    q = (q - 1.0f) * (r - 1.0f) * (s - 1.0f);
                }

                if (p > 0.0f) {
                    q = -q;
                } else {
                    p = -p;
                }

                float oldE = e;
                e = d;
                if (2.0 * p < 3.0 * xm * q - fabsf(tol1 * q) && p < fabs(0.5 * oldE * q)) {
                    d = p / q;
                } else {
                    d = xm;
                    e = d;
                }
            } else {
                d = xm;
                e = d;
            }

            a = b;
            fa = fb;
            if (fabs((double)d) > tol1) {
                b += d;
            } else if (xm > 0.0f) {
                b += tol1;
            } else {
                b -= tol1;
            }

            fb = EvalPoly(pPoly, b);
        } while ((fc / fabs((double)fc)) * fb <= 0.0);
    }
}
