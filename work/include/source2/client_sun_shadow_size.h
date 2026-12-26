#pragma once
// src: str "-tools_sun_shadow_size"; ConVar cl_globallight_shadow_mode (client.dll:0x1151e70). guess: names, except the ConVar and the
//      two mathlib functions. The module holds no copy of the two size functions; it expands them at every use:
//      width: client.dll:0x5cfe51, 0x5d0027, 0x6d29c4, 0x6d2cde, 0x746f45, 0x7481ef, 0x749fac, 0x753ec0, 0x75920b
//      height: client.dll:0x5cff42, 0x5d010c, 0x6d2aa7, 0x6d2dc1, 0x746e61, 0x74810f, 0x749eca, 0x753ddc, 0x7580c5
//      Our build calls them instead (work/notes/inline-limit-ab2.md).
#include "interfaces/iapplication.h"
#include "tier0_commandline.h"
#include "tier1/convar.h"

extern ConVar cl_globallight_shadow_mode; // src: client.dll:0x1151e70

// src: public/mathlib/mathlib.h
inline unsigned int SmallestPowerOfTwoGreaterOrEqual(unsigned int x) {
    x -= 1;
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    return x + 1;
}

// src: public/mathlib/mathlib.h
inline unsigned int LargestPowerOfTwoLessThanOrEqual(unsigned int x) {
    if (x >= 0x80000000) {
        return 0x80000000;
    }
    return SmallestPowerOfTwoGreaterOrEqual(x + 1) >> 1;
}

static const unsigned int k_nMinSunShadowSize = 1024;
static const unsigned int k_nMaxSunShadowSize = 8192;

inline unsigned int ClampSunShadowSize(unsigned int nSize) {
    return nSize < k_nMinSunShadowSize ? k_nMinSunShadowSize : (nSize > k_nMaxSunShadowSize ? k_nMaxSunShadowSize : nSize);
}

inline int GetSunShadowWidth() {
    if (g_pApplication->IsInToolsMode()) {
        static int s_nToolsSize = CommandLine()->ParmValue("-tools_sun_shadow_size", 0); // src: client.dll:0x119a2ec
        if (s_nToolsSize) {
            return ClampSunShadowSize(LargestPowerOfTwoLessThanOrEqual(s_nToolsSize));
        }
    }
    return cl_globallight_shadow_mode.GetInt() == 3 ? 2048 : 1024;
}

inline int GetSunShadowHeight() {
    if (g_pApplication->IsInToolsMode()) {
        static int s_nToolsSize = CommandLine()->ParmValue("-tools_sun_shadow_size", 0); // src: client.dll:0x119a2f4
        if (s_nToolsSize) {
            return ClampSunShadowSize(LargestPowerOfTwoLessThanOrEqual(s_nToolsSize));
        }
    }
    return cl_globallight_shadow_mode.GetInt() == 3 ? 2048 : 1024;
}
