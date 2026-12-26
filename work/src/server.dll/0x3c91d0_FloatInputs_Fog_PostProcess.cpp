// src: RTTI CEnvVolumetricFogController, CPostProcessController; str "InputSetFadeSpeed", "InputSetVignetteEnd"
// Float inputs that notify the network state only on change.
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#include "include/w142_float_inputs.h"

// server.dll:0x3c91d0 (also referenced by CPostProcessController's "InputSetVignetteStart", same code folded)
void CEnvVolumetricFogController::InputSetFadeSpeed(const CEntityInputData& in) {
    float v = (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64) ? (float)in.m_Value.m_dValue : in.m_Value.m_flValue;
    if (m_flFadeSpeed != v) {
        NetworkStateChanged(offsetof(CEnvVolumetricFogController, m_flFadeSpeed), -1, ChangeAccessorFieldPathIndex_t());
        m_flFadeSpeed = v;
    }
}

// server.dll:0x915570
void CPostProcessController::InputSetVignetteEnd(const CEntityInputData& in) {
    float v = (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64) ? (float)in.m_Value.m_dValue : in.m_Value.m_flValue;
    if (m_fVignetteEnd != v) {
        NetworkStateChanged(offsetof(CPostProcessController, m_fVignetteEnd), -1, ChangeAccessorFieldPathIndex_t());
        m_fVignetteEnd = v;
    }
}
