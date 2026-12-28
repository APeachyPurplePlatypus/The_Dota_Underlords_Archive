// src: public Source SDK game/server/logicentities.cpp CMathColorBlend::InputValue.
#include "include/w167_math_color_blend.h"

#define clamp(val, min, max) (((val) > (max)) ? (max) : (((val) < (min)) ? (min) : (val))) // public Source SDK basetypes.h

// server.dll:0x881170 (440 B)
void CMathColorBlend::InputValue(inputdata_t& inputdata) {
    float flValue = InputValueFloat(inputdata.value);

    // Disallow input range
    float flClampValue = clamp(flValue, m_flInMin, m_flInMax);
    if (flClampValue == flValue || !(m_spawnflags & SF_COLOR_BLEND_IGNORE_OUT_OF_RANGE)) {
        Color blended;
        blended.r = static_cast<uint8_t>(m_OutColor1.r + (m_OutColor2.r - m_OutColor1.r) * (flClampValue - m_flInMin) / (m_flInMax - m_flInMin));
        blended.g = static_cast<uint8_t>(m_OutColor1.g + (m_OutColor2.g - m_OutColor1.g) * (flClampValue - m_flInMin) / (m_flInMax - m_flInMin));
        blended.b = static_cast<uint8_t>(m_OutColor1.b + (m_OutColor2.b - m_OutColor1.b) * (flClampValue - m_flInMin) / (m_flInMax - m_flInMin));
        blended.a = static_cast<uint8_t>(m_OutColor1.a + (m_OutColor2.a - m_OutColor1.a) * (flClampValue - m_flInMin) / (m_flInMax - m_flInMin));
        m_OutValue.Set(blended, inputdata.pActivator, this);
    }
}
