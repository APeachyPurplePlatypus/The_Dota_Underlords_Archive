// Rotation of a 2-band real spherical-harmonics vector about the z axis, used by the sky light set-up next to the
// Hosek-Wilkie code (called three times, once per colour channel, by server.dll:0xb7d050 / client.dll:0xac9e70).
// server.dll:0xb7cd20 / client.dll:0xac9b40 (808 B). Function and local names are guesses.
// src: V_sincosf import of tier0.dll (server.dll IAT 0xc4c700).
// Recipe: static library, 14.29.30148, /fp:fast.

#include "source2/mathlib_vecmat.h"

static const int SH_ORDER = 2;
static const int SH_TRIG_COUNT = 4;

void SHRotateZ(const float* pIn, float flAngle, float* pOut)
{
    float flCos[SH_TRIG_COUNT], flSin[SH_TRIG_COUNT];
    flSin[0] = 0.0f;
    flCos[0] = 1.0f;
    for (int m = 1; m < SH_ORDER; ++m)
        V_sincosf(m * flAngle, &flSin[m], &flCos[m]);

    int nBandStart = 0;
    for (int l = 0; l < SH_ORDER; ++l) {
        int nCenter = nBandStart + l;
        pOut[nCenter] = pIn[nCenter];
        for (int m = 1; m <= l; ++m) {
            float flPositive = pIn[nBandStart + l + m];
            float flNegative = pIn[nBandStart + l - m];
            pOut[nBandStart + l - m] = flCos[m] * flNegative - flSin[m] * flPositive;
            pOut[nBandStart + l + m] = flSin[m] * flNegative + flCos[m] * flPositive;
        }
        nBandStart += 2 * l + 1;
    }
}
