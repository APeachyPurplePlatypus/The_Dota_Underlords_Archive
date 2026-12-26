// src: imp:vstdlib.dll!RandomFloat;
//      verified against server.dll:0xbffe80 & client.dll:0xc23690.
// Canonical recipe: 14.29.30037 --profile valve -- /fp:fast /Iwork/include.

#include "source2/tier1_math_fp_p24.h"

// 1. CRandomFloatRange::Sample (server:0xbffe80 / client:0xc23690, 49 B x2, exact-refs)
float CRandomFloatRange::Sample() const {
    float flVal = m_flBase;
    if (m_flRange != 0.0f) {
        flVal += RandomFloat(0.0f, m_flRange);
    }
    return flVal;
}
