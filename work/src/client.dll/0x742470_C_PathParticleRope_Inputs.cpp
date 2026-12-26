// src: RTTI C_PathParticleRope; str "InputStart", "InputStop", "InputStopEndCap", "InputDestroy", "InputDisablePin" (datadesc input
//      table, client.dll:0x73ff60)
#include "include/c_path_particle_rope.h"

extern char g_szInputVariantScratch[512]; // src: client.dll:0x1130a70 (shared by the variant-to-string conversions)

// Text of an input value: string payloads directly, anything else formatted into the shared scratch buffer.
inline const char* InputValueText(const CVariant& value) {
    if (value.m_type == FIELD_CSTRING)
        return value.m_pszString;
    if (value.m_type == FIELD_STRING)
        return value.m_pszString ? value.m_pszString : "";
    value.ToString(g_szInputVariantScratch, sizeof(g_szInputVariantScratch));
    return g_szInputVariantScratch;
}

// client.dll:0x742470
void C_PathParticleRope::InputStart(inputdata_t& inputdata) {
    if (IsEntityInterpolating() && m_nEffectState != ROPE_EFFECT_SIMULATING) {
        m_nEffectState = ROPE_EFFECT_SIMULATING;
        if (m_flMaxSimulationTime > 0.0f) {
            m_flStopTime = m_flMaxSimulationTime + ReadClientCurTime();
            ClientSetNextThink(this, m_flStopTime, nullptr);
        }
        UpdateEffect();
    }
}

// client.dll:0x742520
void C_PathParticleRope::InputStop(inputdata_t& inputdata) {
    if (IsEntityInterpolating() && m_nEffectState != ROPE_EFFECT_STOPPED) {
        m_nEffectState = ROPE_EFFECT_STOPPED;
        UpdateEffect();
    }
}

// client.dll:0x742560
void C_PathParticleRope::InputStopEndCap(inputdata_t& inputdata) {
    if (IsEntityInterpolating() && m_nEffectState != ROPE_EFFECT_ENDCAP) {
        m_nEffectState = ROPE_EFFECT_ENDCAP;
        UpdateEffect();
    }
}

// client.dll:0x7425a0
void C_PathParticleRope::InputDestroy(inputdata_t& inputdata) {
    if (IsEntityInterpolating() && m_nEffectState != ROPE_EFFECT_DESTROYED) {
        m_nEffectState = ROPE_EFFECT_DESTROYED;
        UpdateEffect();
    }
}

// client.dll:0x7425e0
void C_PathParticleRope::InputDisablePin(inputdata_t& inputdata) {
    DisablePin(InputValueText(inputdata.value));
}

// client.dll:0x7428d0. Control point 1 carries the radius and the slack.
void C_PathParticleRope::UpdateRadiusAndSlack() {
    if (m_hEffect)
        static_cast<CNewParticleEffectSetCP*>(m_hEffect.GetObject())->SetControlPoint(1, Vector(m_flRadius, m_flSlack, 0.0f));
}
