// src: RTTI CMathCounter; str "Math Counter %s ignoring ADD because it is disabled\n", ...,
//      "LEVEL DESIGN ERROR: Divide by zero in math_value\n" (Source SDK logicentities.cpp, math_counter)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/w176_math_counter.h"

extern "C" __declspec(dllimport) void DevMsg(int level, const char* pMsgFormat, ...); // src: imp:tier0.dll!DevMsg

// server.dll:0x883da0
void CMathCounter::InputSetHitMax(inputdata_t& inputdata) {
    m_flMax = InputValueFloat(inputdata.value);
    if (m_flMax < m_flMin) {
        m_flMin = m_flMax;
    }
    float fValue = m_OutValue.Get();
    UpdateOutValue(static_cast<CBaseEntity*>(inputdata.pActivator), fValue);
}

// server.dll:0x883e20
void CMathCounter::InputSetHitMin(inputdata_t& inputdata) {
    m_flMin = InputValueFloat(inputdata.value);
    if (m_flMax < m_flMin) {
        m_flMax = m_flMin;
    }
    float fValue = m_OutValue.Get();
    UpdateOutValue(static_cast<CBaseEntity*>(inputdata.pActivator), fValue);
}

// server.dll:0x883f30
void CMathCounter::InputDivide(inputdata_t& inputdata) {
    if (m_bDisabled) {
        DevMsg("Math Counter %s ignoring DIVIDE because it is disabled\n", GetDebugName());
        return;
    }

    if (InputValueFloat(inputdata.value) != 0) {
        float fNewValue = m_OutValue.Get() / InputValueFloat(inputdata.value);
        UpdateOutValue(static_cast<CBaseEntity*>(inputdata.pActivator), fNewValue);
    } else {
        DevMsg(1, "LEVEL DESIGN ERROR: Divide by zero in math_value\n");
        float fValue = m_OutValue.Get();
        UpdateOutValue(static_cast<CBaseEntity*>(inputdata.pActivator), fValue);
    }
}

// server.dll:0x8840c0
void CMathCounter::InputSetValue(inputdata_t& inputdata) {
    if (m_bDisabled) {
        DevMsg("Math Counter %s ignoring SETVALUE because it is disabled\n", GetDebugName());
        return;
    }

    UpdateOutValue(static_cast<CBaseEntity*>(inputdata.pActivator), InputValueFloat(inputdata.value));
}

// server.dll:0x884200
void CMathCounter::InputSubtract(inputdata_t& inputdata) {
    if (m_bDisabled) {
        DevMsg("Math Counter %s ignoring SUBTRACT because it is disabled\n", GetDebugName());
        return;
    }

    float fNewValue = m_OutValue.Get() - InputValueFloat(inputdata.value);
    UpdateOutValue(static_cast<CBaseEntity*>(inputdata.pActivator), fNewValue);
}
