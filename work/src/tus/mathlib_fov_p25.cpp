// src: imp:tier0.dll!V_tanf, imp:tier0.dll!V_atanf;
//      verified against client.dll:0xae5e40 (58 B, exact-refs).
// Canonical recipe: 14.29.30037 --profile valve -- /fp:fast /Iwork/include.

#include "source2/mathlib_fov_p25.h"

float ScaleFOVByAspect(float flFovDeg, float flAspect) {
    constexpr float kHalfDegToRad = 0.00872664619f;
    constexpr float kRadToDeg = 57.2957802f;
    float flHalfRad = V_atanf(V_tanf(flFovDeg * kHalfDegToRad) * flAspect);
    return (flHalfRad * kRadToDeg) * 2.0f;
}
