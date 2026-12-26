// src: RTTI (.?AVCWeatherEffectModifier@@, .?AVCAdditionalWearableModifier@@, .?AVCPetModifier@@);
//      disasm server.dll:0x9d96c0 (42 B) / 0x9d9590 (42 B) / 0x99a2b0 (83 B),
//      client.dll:0x8da670 / 0x8db460 / 0x8e67c0.
// Canonical recipe: area=unattributed (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/econ_item_modifiers_g9.h"

void CWeatherEffectModifier::Parse() {
    m_bDynamicWeather = (m_pKV->GetInt("dynamic_weather", 0) != 0);
}

void CAdditionalWearableModifier::Parse() {
    m_bSpawnInLoadoutOnly = (m_pKV->GetInt("spawn_in_loadout_only", 0) != 0);
}

void CPetModifier::Precache(CPetPrecacheContext* pCtx) {
    if (!pCtx->m_bSkip) {
        PrecacheModifierResource(m_pszModel ? m_pszModel : "", pCtx->m_pTarget);
        if (m_pszExtra && m_pszExtra[0] != '\0') {
            PrecacheModifierResource(m_pszExtra, pCtx->m_pTarget);
        }
    }
}
