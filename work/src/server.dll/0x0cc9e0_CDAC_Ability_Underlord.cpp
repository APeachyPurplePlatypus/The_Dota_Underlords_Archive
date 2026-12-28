// src: RTTI (.?AVCDAC_Ability_Underlord@@, .?AUDAC_AbilityData_t@@) in server.dll (0x0b4e20..0x0ce510)

#include "../../include/source2/server_abilities.h"

static inline DAC_AbilityData_t* EnsureAbilityData(CDAC_Ability_Underlord* pAbility) {
    DAC_AbilityData_t* pData = pAbility->GetAbilityDataPtr();
    if (!pData) {
        pAbility->LoadAbilityData(false);
        pData = pAbility->GetAbilityDataPtr();
    }
    return pData;
}

// server.dll:0x0b4e20 (61 B)
DACAbilityID_t CDAC_Ability_Underlord::GetAbilityID() {
    DAC_AbilityData_t* pData = EnsureAbilityData(this);
    DACAbilityID_t id;
    id.m_Value = pData->m_nAbilityID;
    return id;
}

// server.dll:0x0ccab0 (116 B)
int32_t CDAC_Ability_Underlord::GetAbilityDamage() {
    DAC_AbilityData_t* pData = EnsureAbilityData(this);
    return pData->GetDamageForLevel(m_iLevel);
}

// server.dll:0x0cca30 (120 B)
int32_t CDAC_Ability_Underlord::GetAbilityManaCost(int /*nLevel: unused, the body reads m_iLevel*/) {
    int32_t nOverride = GetOverrideManaCostValue();
    if (nOverride >= 0) {
        return nOverride;
    }
    DAC_AbilityData_t* pData = EnsureAbilityData(this);
    return pData->GetManaCostForLevel(m_iLevel);
}

// server.dll:0x0cd8d0 (121 B)
float CDAC_Ability_Underlord::GetAbilityCooldown(int /*nLevel: unused, the body reads m_iLevel*/) {
    DAC_AbilityData_t* pData = EnsureAbilityData(this);
    return pData->GetCooldownForLevel(m_iLevel);
}

// server.dll:0x0c9ed0 (123 B)
int32_t CDAC_Ability_Underlord::GetAbilityCastRange(const Vector& /*vecLocation*/, CBaseEntity* /*pTarget*/) {
    if (static_cast<int32_t>(static_cast<uint32_t>(m_iLevel) - 1u) < 0) {
        return 0;
    }
    DAC_AbilityData_t* pData = EnsureAbilityData(this);
    return pData->GetCastRangeForLevel(m_iLevel);
}

// server.dll:0x0cd840 (134 B)
float CDAC_Ability_Underlord::GetAbilityDuration() {
    if (static_cast<int32_t>(static_cast<uint32_t>(m_iLevel) - 1u) < 0) {
        return 0.0f;
    }
    DAC_AbilityData_t* pData = EnsureAbilityData(this);
    return pData->GetChannelTimeForLevel(m_iLevel);
}

// server.dll:0x0c9830 (143 B)
void CDAC_Ability_Underlord::UpdateOnRemove() {
    if (GetIntrinsicModifier()) {
        DAC_Ability_DestroyModifier(GetIntrinsicModifier(), false);
        m_IntrinsicBuff.Unlink();
    }
    DAC_BaseEntity_UpdateOnRemove(this);
}

// server.dll:0x0ce510 (155 B)
void CDAC_Ability_Underlord::ActivateAbility() {
    void (*pfnReset)() = DAC_Ability_GetResetCallback(this);
    if (pfnReset) {
        pfnReset();
    }
    float flCurTime;
    if (!gpGlobals) {
        flCurTime = 0.0f;
    } else {
        flCurTime = gpGlobals->GetCurTime();
    }
    DAC_BaseEntity_SetThink(this, DAC_Ability_ThinkCallback, flCurTime, 0xa8d44694u, nullptr);
    if (gpGlobals->m_nTickCount >= g_pDACGameRulesAbilities->m_nCombatStartTick) {
        OnCombatThink();
    }
}

// server.dll:0x0c9f50 (168 B)
float CDAC_Ability_Underlord::GetAbilityCastPoint() {
    if (m_flOverrideCastPoint >= 0.0f) {
        return m_flOverrideCastPoint;
    }
    if (static_cast<int32_t>(static_cast<uint32_t>(m_iLevel) - 1u) < 0) {
        return 0.0f;
    }
    DAC_AbilityData_t* pData = EnsureAbilityData(this);
    return pData->GetCastPointForLevel(m_iLevel);
}
