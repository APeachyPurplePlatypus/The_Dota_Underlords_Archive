#pragma once
// src: public Source 2 SDK public/mathlib/mathlib.h (Approach) and game/server/util.h (UTIL_Approach), hl2sdk, branch dota (2023 state).
// Keep both: a call of UTIL_Approach is expanded where a direct call of the same body can stay a call (client.dll:0x87a900).

inline float Approach(float target, float value, float speed) {
    float delta = target - value;
    if (delta > speed)
        value += speed;
    else if (delta < -speed)
        value -= speed;
    else
        value = target;
    return value;
}

// "These are inlined for backwards compatibility"
inline float UTIL_Approach(float target, float value, float speed) { return Approach(target, value, speed); }
