// src: RTTI of the classes below; str "modifier_sniper_assassinate", "modifier_broodmother_3star_buff", "modifier_spirit_breaker_charge_of_darkness"
// More callers of 0x2a2d00. The bodies of 0x2a2d00 (does not match) and 0x2a4660 and the caller that passes true come with the first source.
#include "server_remove_modifier_by_name_ltcg.cpp"
#include "source2/server_abilities.h"
#include "source2/mathlib/vector.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/dac_kv3_special_loaders.h"
#include "source2/server_dac_synergy_lookup.h"

void Server_UnitRemoveModifierByName(CDAC_NPC* pUnit, const char* pszName, CDAC_NPC* pCaster); // src: server.dll:0x2b3260

class CDAC_Modifier_Synergy_MegaDemon : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecDamageBonusPct; // +0x850 str "damage_bonus_pct" (per synergy level)
};
static_assert(offsetof(CDAC_Modifier_Synergy_MegaDemon, m_vecDamageBonusPct) == 0x850, "m_vecDamageBonusPct");

// server.dll:0x339250 (168 B, slot 68)
void CDAC_Modifier_Synergy_MegaDemon::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecDamageBonusPct, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xa5e8571bu, "damage_bonus_pct"));
    if (!g_pDACGameRules->m_pGameMode->AreThreeStarAbilitiesEnabled())
        Server_DACModifierDestroy(this, false, nullptr, nullptr);
}

class CDAC_Ability_Sniper_Assassinate : public CDAC_Ability { // members as in 0x0eada0
public:
    void OnChannelFinish(float flChannelTime) override;

    CUtlVector<int32_t> m_vecDamage;
    CUtlVector<int32_t> m_vecRadius;
    CUtlVector<int32_t> m_vecProjectileSpeed;
    CUtlVector<int32_t> m_vecTooltipRange;
    CUtlVector<float> m_vecTotalCastTimeTooltip;
    CUtlVector<int32_t> m_vecCritBonus;
    CHandle<CBaseEntity> m_hTarget;
    int32_t m_iIndex; // +0x5cc particle
};
static_assert(offsetof(CDAC_Ability_Sniper_Assassinate, m_iIndex) == 0x5cc, "m_iIndex");

// server.dll:0x0eaec0 (330 B, slot 244)
void CDAC_Ability_Sniper_Assassinate::OnChannelFinish(float flChannelTime)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    if (pTarget)
        RemoveModifierByName(pTarget->m_pModifierManager, "modifier_sniper_assassinate");
    g_pDACParticleManager->ReleaseParticleIndex(m_iIndex);
}

class CDAC_Modifier_Rubick_SpellSteal : public CDAC_Modifier {
public:
    virtual void RemoveQueuedSpell(DACAbilityID_t id);
};

// server.dll:0x3048e0 (444 B). guess: name
void CDAC_Modifier_Rubick_SpellSteal::RemoveQueuedSpell(DACAbilityID_t id)
{
    auto& abilities = GetModifierCaster(this)->m_vecAbilities;
    for (auto handle : abilities) {
        CBaseEntity* entity = EntityFromHandle(handle);
        if (!entity)
            continue;
        auto ability = dynamic_cast<CDAC_Ability*>(entity);
        if (!ability || id.m_Value != ability->GetAbilityID().m_Value)
            continue;

        if (!ability->m_bIsEnabled)
            return;
        ability->m_bIsEnabled = false;
        ability->OnCombatEnd();
        if (ability->GetIntrinsicModifier()) {
            auto modifier = reinterpret_cast<CDAC_Modifier*>(ability->GetIntrinsicModifier());
            Server_DACModifierDestroy(modifier, false, nullptr, nullptr);
            ability->m_IntrinsicBuff.Unlink();
        }
        return;
    }
}

class CDAC_Ability_SpiritBreaker_ChargeOfDarkness : public CDAC_Ability {
public:
    void FinishCharge(); // guess: name, slot 272 (vtable 0xdf4b68)

    Vector m_vProjectileLocation;
    CUtlVectorRaw m_vecSpecialValues[7]; // not read here
    CDAC_NPC* m_pTarget;                 // +0x5f0
    CUtlVector<CHandle<CBaseEntity>> m_vecTrackingProjectileHits;
    int m_iCurProjectileIndex;
    Vector m_vTargetLocation;
    Vector m_vChargeStartPos;
    bool m_bFinished;                    // +0x62c
};
static_assert(offsetof(CDAC_Ability_SpiritBreaker_ChargeOfDarkness, m_pTarget) == 0x5f0, "m_pTarget");
static_assert(offsetof(CDAC_Ability_SpiritBreaker_ChargeOfDarkness, m_bFinished) == 0x62c, "m_bFinished");

// server.dll:0x2fa860 (477 B)
void CDAC_Ability_SpiritBreaker_ChargeOfDarkness::FinishCharge()
{
    RemoveModifierByName(GetOwnerUnit(this)->m_pModifierManager, "modifier_spirit_breaker_charge_of_darkness");
    if (m_pTarget)
        Server_UnitRemoveModifierByName(m_pTarget, "modifier_will_be_motion_controlled", GetOwnerUnit(this));
    m_bFinished = true;
}

class CDAC_Modifier_Broodmother_3star : public CDAC_Modifier {
public:
    CModifierFunctionResult OnDeath(const CModifierParams& params);
};

// server.dll:0x176bf0 (664 B): every unit loses the buff when the parent dies
CModifierFunctionResult CDAC_Modifier_Broodmother_3star::OnDeath(const CModifierParams& params)
{
    if (ToDACNPC(EntityFromHandle(params.hunit)) == GetModifierParent(this)) {
        CUtlVector<CDAC_NPC*> units;
        units = g_DACActiveNPCs;
        for (CDAC_NPC* pUnit : units) {
            if (pUnit)
                RemoveModifierByName(pUnit->m_pModifierManager, "modifier_broodmother_3star_buff");
        }
    }
    return 0.0f;
}
