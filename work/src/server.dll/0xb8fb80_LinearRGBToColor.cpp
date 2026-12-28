// src: disasm server.dll:0xb8fb80 / client.dll:0xadff50 (352 B); called from FillFogFromTimeOfDay (server.dll:0x3b8aa0 / client.dll:0x277f40).
//      Implements public Source SDK mathlib SrgbLinearToGamma + RoundFloatToByte (Clamp + _mm_cvt_ss2si(_mm_load_ss(&f))) into Color.
// guess: function name (`LinearRGBToColor`); helper names are public Source SDK mathlib.h (`Clamp`, `SrgbLinearToGamma`, `RoundFloatToByte`).

#include <xmmintrin.h>

#include "source2/color.h"
#include "source2/mathlib/vector.h"
#include "source2/tier0/basetypes.h"

extern "C" __declspec(dllimport) float V_powf(float x, float y); // src: imp:tier0.dll!V_powf

// src: public Source SDK tier0/basetypes.h Clamp
template <class T>
inline T Clamp(T const& val, T const& minVal, T const& maxVal) {
    if (val < minVal)
        return minVal;
    if (val > maxVal)
        return maxVal;
    return val;
}

// src: public Source SDK mathlib/mathlib.h SrgbLinearToGamma
inline float SrgbLinearToGamma(float flLinearValue) {
    float x = Min(Max(flLinearValue, 0.0f), 1.0f);
    return (x <= 0.0031308f) ? (x * 12.92f) : (1.055f * V_powf(x, 1.0f / 2.4f) - 0.055f);
}

// src: public Source SDK mathlib/mathlib.h RoundFloatToByte (clamped SSE round-to-nearest)
inline unsigned char RoundFloatToByte(float f) {
    float c = Clamp(f, 0.0f, 255.0f);
    return static_cast<unsigned char>(_mm_cvt_ss2si(_mm_load_ss(&c)));
}

Color LinearRGBToColor(const Vector& vLinear) {
    Color result;
    result[0] = RoundFloatToByte(SrgbLinearToGamma(vLinear.x) * 255.0f);
    result[1] = RoundFloatToByte(SrgbLinearToGamma(vLinear.y) * 255.0f);
    result[2] = RoundFloatToByte(SrgbLinearToGamma(vLinear.z) * 255.0f);
    result[3] = 255;
    return result;
}
