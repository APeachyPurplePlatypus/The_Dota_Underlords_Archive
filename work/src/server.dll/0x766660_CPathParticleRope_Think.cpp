// src: RTTI CPathParticleRope (vtable server.dll:0xef0d90); schema CPathParticleRope; str "InputDisablePin" (datadesc input table,
//      server.dll:0x763eeb)
#include "include/CPathParticleRope.h"

extern char g_szInputVariantScratch[512]; // src: server.dll:0x125e370 (same name as source2/entity_io.h)

// Text of an input value: string payloads directly, anything else formatted into the shared scratch buffer.
inline const char* InputValueText(const CVariant& value) {
    if (value.m_type == FIELD_CSTRING)
        return value.m_pszString;
    if (value.m_type == FIELD_STRING)
        return value.m_pszString ? value.m_pszString : "";
    value.ToString(g_szInputVariantScratch, sizeof(g_szInputVariantScratch));
    return g_szInputVariantScratch;
}

// server.dll:0x766660 (158 B)
void CPathParticleRope::Think() {
    if (m_flStopTime > 0.0f && gpGlobals && m_flStopTime <= gpGlobals->GetCurTime()) {
        if (FUN_00b19590(this))
            m_nEffectState = 2;
    }
}

// server.dll:0x7668b0 (99 B)
void CPathParticleRope::InputDisablePin(inputdata_t& inputdata) {
    DisablePin(InputValueText(inputdata.value));
}
