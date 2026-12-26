// src: RTTI CMathCounter; str "Math Counter %s ignoring ADD because it is disabled\n",
//      "Math Counter %s ignoring MULTIPLY because it is disabled\n",
//      "Math Counter %s ignoring SETVALUENOFIRE because it is disabled\n" (datadesc server.dll:0x882e10:
//      "InputAdd", "InputMultiply", "SetValueNoFire"); Source SDK logicentities.cpp (math_counter)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/w176_math_counter.h"

// src: Source basetypes.h clamp: (((val) > (max)) ? (max) : (((val) < (min)) ? (min) : (val)))
inline float clamp(float val, float minVal, float maxVal) {
    return val > maxVal ? maxVal : (val < minVal ? minVal : val);
}

// server.dll:0x883ea0
void CMathCounter::InputAdd(inputdata_t& inputdata) {
    if (m_bDisabled) {
        DevMsg("Math Counter %s ignoring ADD because it is disabled\n", GetDebugName());
        return;
    }

    float fOldValue = m_OutValue.Get();
    float fAmount = InputValueFloat(inputdata.value);
    float fNewValue = fOldValue + fAmount;
    UpdateOutValue(static_cast<CBaseEntity*>(inputdata.pActivator), fNewValue);
}

// server.dll:0x884030
void CMathCounter::InputMultiply(inputdata_t& inputdata) {
    if (m_bDisabled) {
        DevMsg("Math Counter %s ignoring MULTIPLY because it is disabled\n", GetDebugName());
        return;
    }

    float fOldValue = m_OutValue.Get();
    float fFactor = InputValueFloat(inputdata.value);
    float fNewValue = fOldValue * fFactor;
    UpdateOutValue(static_cast<CBaseEntity*>(inputdata.pActivator), fNewValue);
}

// server.dll:0x884120
void CMathCounter::InputSetValueNoFire(inputdata_t& inputdata) {
    if (m_bDisabled) {
        DevMsg("Math Counter %s ignoring SETVALUENOFIRE because it is disabled\n", GetDebugName());
        return;
    }

    float flNewValue = InputValueFloat(inputdata.value);
    if ((m_flMin != 0) || (m_flMax != 0)) {
        flNewValue = clamp(flNewValue, m_flMin, m_flMax);
    }

    m_OutValue.Init(flNewValue);
}
