#pragma once
// src: public Source SDK shake.h (ScreenFade_t, FFADE_*), game/server/util.cpp (UTIL_ScreenFade, UTIL_ScreenFadeBuild, FixedUnsigned16);
//      expanded in server.dll:0x82e0c0, 0x82e240 and 0x989db0
#include "../../../include/source2/server_entities.h"

// src: public Source SDK shake.h FFADE_*
enum { FFADE_IN = 0x0001, FFADE_OUT = 0x0002, FFADE_MODULATE = 0x0004, FFADE_STAYOUT = 0x0008, FFADE_PURGE = 0x0010 };

// src: public Source SDK shake.h ScreenFade_t (duration and hold time as 7.9 fixed point)
struct ScreenFade_t {
    uint16_t duration;
    uint16_t holdTime;
    int16_t fadeFlags;
    Color color;
};
static_assert(sizeof(ScreenFade_t) == 10, "ScreenFade_t size");
const int SCREENFADE_FRACBITS = 9;

void UTIL_ScreenFadeWrite(const ScreenFade_t& fade, CBaseEntity* pEntity); // src: server.dll:0x989b20 (public SDK name)

void UTIL_ScreenFadeAll(const Color& color, float fadeTime, float fadeHold, int flags); // server.dll:0x989db0

inline unsigned short FixedUnsigned16(float value, float scale) {
    int output = static_cast<int>(value * scale);
    if (output < 0)
        output = 0;
    if (output > 0xFFFF)
        output = 0xFFFF;
    return static_cast<unsigned short>(output);
}

inline void UTIL_ScreenFadeBuild(ScreenFade_t& fade, const Color& color, float fadeTime, float fadeHold, int flags) {
    fade.duration = FixedUnsigned16(fadeTime, 1 << SCREENFADE_FRACBITS);
    fade.holdTime = FixedUnsigned16(fadeHold, 1 << SCREENFADE_FRACBITS);
    fade.color = color;
    fade.fadeFlags = static_cast<int16_t>(flags);
}

inline void UTIL_ScreenFade(CBaseEntity* pEntity, const Color& color, float fadeTime, float fadeHold, int flags) {
    ScreenFade_t fade;
    UTIL_ScreenFadeBuild(fade, color, fadeTime, fadeHold, flags);
    UTIL_ScreenFadeWrite(fade, pEntity);
}
