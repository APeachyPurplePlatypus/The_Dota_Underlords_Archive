// src: RTTI CEnvProjectedTexture; str "InputSetLightIntensity", "flAtten"
// Float setters that notify the network state only on change.
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#include "include/w142_float_inputs.h"

// server.dll:0x825830 (VScript-bound setter, float argument)
void CEnvProjectedTexture::SetLinearAttenuation(float flAtten) {
    if (m_flLinearAttenuation != flAtten) {
        NetworkStateChanged(offsetof(CEnvProjectedTexture, m_flLinearAttenuation), -1, ChangeAccessorFieldPathIndex_t());
        m_flLinearAttenuation = flAtten;
    }
}

// server.dll:0x825df0
void CEnvProjectedTexture::InputSetLightIntensity(const CEntityInputData& in) {
    float v = (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64) ? (float)in.m_Value.m_dValue : in.m_Value.m_flValue;
    if (m_flIntensity != v) {
        NetworkStateChanged(offsetof(CEnvProjectedTexture, m_flIntensity), -1, ChangeAccessorFieldPathIndex_t());
        m_flIntensity = v;
    }
}
