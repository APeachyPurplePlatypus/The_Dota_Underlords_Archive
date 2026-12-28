// src: public Source SDK game/server/logicentities.cpp CMathRemap::InputValue.
#include "../server.dll/include/w142_math_remap.h"

// src: public Source SDK basetypes.h (a macro)
#define clamp(val, min, max) (((val) > (max)) ? (max) : (((val) < (min)) ? (min) : (val)))

// src: public Source SDK mathlib.h RemapVal, without its test for an empty input range
inline float RemapVal(float value, float inMin, float inMax, float outMin, float outMax) {
    return outMin + (outMax - outMin) * (value - inMin) / (inMax - inMin);
}

// server.dll:0x880b50 (551 B)
void CMathRemap::InputValue(inputdata_t& inputdata) {
    float flValue = InputValueFloat(inputdata.value);

    // Fire the outputs of a value that enters or leaves the input range
    if (flValue >= m_flInMin && flValue <= m_flInMax) {
        if (m_flOldInValue < m_flInMin)
            m_OnRoseAboveMin.FireOutput(this, inputdata.pCaller);
        else if (m_flOldInValue > m_flInMax)
            m_OnFellBelowMax.FireOutput(this, inputdata.pCaller);
    } else if (flValue < m_flInMin) {
        if (m_flOldInValue >= m_flInMin)
            m_OnFellBelowMin.FireOutput(this, inputdata.pCaller);
    } else {
        if (m_flOldInValue <= m_flInMax)
            m_OnRoseAboveMax.FireOutput(this, inputdata.pCaller);
    }
    m_flOldInValue = flValue;

    // Disallow input range
    float flClampValue = clamp(flValue, m_flInMin, m_flInMax);
    if (flClampValue == flValue || !(m_spawnflags & SF_MATH_REMAP_IGNORE_OUT_OF_RANGE)) {
        // Remap the input value to the desired output range and update the output
        float flRemappedValue = RemapVal(flValue, m_flInMin, m_flInMax, m_flOut1, m_flOut2);
        if (m_spawnflags & SF_MATH_REMAP_CLAMP_OUTPUT_TO_RANGE)
            flRemappedValue = clamp(flRemappedValue, m_flOut1, m_flOut2);
        if (m_bEnabled == true)
            m_OutValue.Set(flRemappedValue, inputdata.pActivator, this);
    }
}
