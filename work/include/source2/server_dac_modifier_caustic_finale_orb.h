#pragma once
#include "dac_modifier.h"
#include "tier1/utlvector.h"

// src: RTTI CDOTA_Modifier_SandKing_CausticFinaleOrb (base CDAC_Modifier; vtable server.dll:0xcb0e00). The members carry the names of
//      the keys that OnCreated reads from the definition of the ability.
class CDOTA_Modifier_SandKing_CausticFinaleOrb : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;                       // slot 68, server.dll:0x136d20
    void OnIntervalThink() override;                               // slot 67, server.dll:0x137140
    CModifierFunctionResult OnDeath(const CModifierParams& params); // server.dll:0x137000

    CUtlVector<int32_t> m_vecRadiusCell;    // +0x840
    CUtlVector<int32_t> m_vecDamageAoe;     // +0x858
    CUtlVector<int32_t> m_vecDamageExpired; // +0x870
    CUtlVector<int32_t> m_vecAttackSlow;    // +0x888
    CUtlVector<float> m_vecSlowDuration;    // +0x8a0
    CUtlVector<float> m_vecApplyDuration;   // +0x8b8
    int32_t m_nAbilityLevel;                // +0x8d0 "ability_level"
};
static_assert(offsetof(CDOTA_Modifier_SandKing_CausticFinaleOrb, m_nAbilityLevel) == 0x8d0, "m_nAbilityLevel");
