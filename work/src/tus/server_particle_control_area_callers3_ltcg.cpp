// src: RTTI CDAC_Ability_Alchemist_AcidSpray, CDAC_Ability_Batrider_StickyNapalm; particle, sound, modifier and key names
// More users of SetParticleControlEnt and SetParticleControl. The bodies of the getters come from the included source.
#include "server_area_effect_callers_ltcg.cpp"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_gamemodes.h"
#include "source2/shared_exact_utils_g16.h"
#include "source2/dac_ability_lists.h"

extern bool g_bTrackParticleUpdates; // src: server.dll:0x114dde0

static inline void SetParticleControlUntrackedArea(int32_t nParticle, int32_t nControlPoint, const Vector& vecValue)
{
    g_bTrackParticleUpdates = false;
    GameParticleManager()->SetParticleControl(nParticle, nControlPoint, vecValue);
    g_bTrackParticleUpdates = true;
}

// The position is a copy in the shipped code. guess: name
static inline int EmitSoundAtUnitPosition(CDAC_NPC* pUnit, const char* pszSoundName, Vector vecPosition)
{
    return DACGameRules()->EmitSoundOnUnit(pUnit, true, pszSoundName, &vecPosition, false);
}

// Members as in dac_ability_lists.h

// server.dll:0xef2e0 (2262 B, vtable slot 245): the acid lies where the target stands
void CDAC_Ability_Alchemist_AcidSpray::OnSpellStart()
{
    KeyValues kv("modifier_alchemist_acid_spray");
    kv.SetInt("radius", GetLevelSpecialValue(m_vecRadius, m_iLevel));
    kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
    kv.SetInt("damage", GetLevelSpecialValue(m_vecDamage, m_iLevel));
    kv.SetInt("armor_reduction", GetLevelSpecialValue(m_vecArmorReduction, m_iLevel));
    kv.SetFloat("tick_rate", GetLevelSpecialValue(m_vecTickRate, m_iLevel));
    kv.SetString("position", SharedVarArgs("%f %f %f", UnitOrigin(ToDACNPC(EntityFromHandle(m_hCastTarget))).x, UnitOrigin(ToDACNPC(EntityFromHandle(m_hCastTarget))).y,
        UnitOrigin(ToDACNPC(EntityFromHandle(m_hCastTarget))).z));

    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_alchemist/alchemist_acid_spray_cast.vpcf", 2, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetAbilityCaster(this), 5, "attach_attack1", UnitOrigin(GetAbilityCaster(this)));
    SetParticleControlUntrackedArea(nFXIndex.m_Data, 1, UnitOrigin(ToDACNPC(EntityFromHandle(m_hCastTarget))));
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);

    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_alchemist_acid_spray_thinker", &kv, false);
    EmitSoundAtUnitPosition(GetAbilityCaster(this), "Hero_Alchemist.AcidSpray", UnitOrigin(ToDACNPC(EntityFromHandle(m_hCastTarget))));
}

// Members as in 0x0d2670_CDAC_Ability_Spawn.cpp
class CDAC_Ability_Batrider_StickyNapalm : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecDamage;           // +0x538
    CUtlVector<int32_t> m_vecRadius;           // +0x550
    CUtlVector<float> m_vecDuration;           // +0x568
    CUtlVector<float> m_vecFireDuration;       // +0x580
    CUtlVector<int32_t> m_vecMovementSpeedPct; // +0x598
    CUtlVector<int32_t> m_vecTurnRatePct;      // +0x5b0
    CUtlVector<int32_t> m_vecMaxStacks;        // +0x5c8
};
static_assert(offsetof(CDAC_Ability_Batrider_StickyNapalm, m_vecMaxStacks) == 0x5c8, "m_vecMaxStacks");

// server.dll:0xd8df0 (2451 B, vtable slot 245): each cast adds a stack; a three star caster sets the units on fire as well, where the game mode allows it
void CDAC_Ability_Batrider_StickyNapalm::OnSpellStart()
{
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Batrider.StickyNapalm.Cast", nullptr, false);

    float flDuration = GetLevelSpecialValue(m_vecDuration, m_iLevel);
    int nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    int nMaxStacks = GetLevelSpecialValue(m_vecMaxStacks, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(GetAbilityCaster(this)->m_iTeamNum, UnitOrigin(ToDACNPC(EntityFromHandle(m_hCastTarget))), nRadius, 2, 0x37, 0, FIND_ANY_ORDER);

    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_batrider/batrider_stickynapalm_impact.vpcf", 2, ToDACNPC(EntityFromHandle(m_hCastTarget)));
    SetParticleControlUntrackedArea(nFXIndex.m_Data, 0, UnitOrigin(ToDACNPC(EntityFromHandle(m_hCastTarget))));
    GameParticleManager()->SetParticleControl(nFXIndex.m_Data, 1, Vector((float)nRadius, (float)nRadius, (float)nRadius));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 2, GetAbilityCaster(this), 5, "lasso_attack", UnitOrigin(GetAbilityCaster(this)));
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);

    for (CDAC_NPC* pUnit : vecUnits) {
        CDAC_Modifier* pModifier = pUnit->m_pModifierManager->FindModifierByName("modifier_batrider_sticky_napalm", nullptr);
        if (pModifier) {
            if (pModifier->GetStackCount() < nMaxStacks)
                pModifier->IncrementStackCount();
            pModifier->SetDuration(pUnit->GetStatusResistedDuration(flDuration, CasterOfAbility(this)), true);
            pModifier->OnRefresh(nullptr);
        } else {
            KeyValues kv("modifier_batrider_sticky_napalm");
            kv.SetFloat("duration", flDuration);
            kv.SetInt("movement_speed_pct", GetLevelSpecialValue(m_vecMovementSpeedPct, m_iLevel));
            kv.SetInt("turn_rate_pct", GetLevelSpecialValue(m_vecTurnRatePct, m_iLevel));
            kv.SetInt("damage", GetLevelSpecialValue(m_vecDamage, m_iLevel));
            kv.SetInt("stack_count", 1);
            pUnit->AddNewModifier(CasterOfAbility(this), this, "modifier_batrider_sticky_napalm", &kv, false);
        }

        if (DACGameRules()->m_pGameMode->AreThreeStarAbilitiesEnabled() && CasterOfAbility(this)->m_nRank == 3) {
            KeyValues kvFire("modifier_on_fire");
            kvFire.SetFloat("duration", GetLevelSpecialValue(m_vecFireDuration, m_iLevel));
            pUnit->AddNewModifier(CasterOfAbility(this), this, "modifier_on_fire", &kvFire, false);
        }
    }
}
