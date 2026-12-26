// src: RTTI CPathParticleRope, CPostProcessController, CEnvProjectedTexture;
//      str "InputSetRadius", "InputSetVignetteBlurStrength", "InputSetAmbient" (datadesc input tables)
// Float inputs that notify the network state only on change.
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#include "include/w143_float_inputs.h"

static float InputToFloat(const CEntityInputData& in) {
    if (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64)
        return (float)in.m_Value.m_dValue;
    return in.m_Value.m_flValue;
}

// server.dll:0x766920
void CPathParticleRope::InputSetRadius(const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v != m_flRadius) {
        NetworkStateChanged(offsetof(CPathParticleRope, m_flRadius), -1, ChangeAccessorFieldPathIndex_t());
        m_flRadius = v;
    }
}

// server.dll:0x825880
void CEnvProjectedTexture::SetQuadraticAttenuation(float flAtten) {
    if (m_flQuadraticAttenuation != flAtten) {
        NetworkStateChanged(offsetof(CEnvProjectedTexture, m_flQuadraticAttenuation), -1, ChangeAccessorFieldPathIndex_t());
        m_flQuadraticAttenuation = flAtten;
    }
}

// server.dll:0x825e50
void CEnvProjectedTexture::InputSetAmbient(const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v != m_flAmbient) {
        NetworkStateChanged(offsetof(CEnvProjectedTexture, m_flAmbient), -1, ChangeAccessorFieldPathIndex_t());
        m_flAmbient = v;
    }
}

// server.dll:0x9155d0
void CPostProcessController::InputSetVignetteBlurStrength(const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v != m_fVignetteBlurStrength) {
        NetworkStateChanged(offsetof(CPostProcessController, m_fVignetteBlurStrength), -1, ChangeAccessorFieldPathIndex_t());
        m_fVignetteBlurStrength = v;
    }
}
