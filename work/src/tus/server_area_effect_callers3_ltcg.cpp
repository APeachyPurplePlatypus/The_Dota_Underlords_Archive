// src: RTTI CDAC_Ability_Omniknight_Purification; particle, sound and attachment names
// Third group of functions that act on every unit found by FindUnitsInCellRange and call the small getters whose bodies the shipped link knew.
#include "server_area_effect_callers_ltcg.cpp"

// Members as in dac_ability_lists.h
class CDAC_Ability_Omniknight_Purification : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecRadius; // +0x538
    CUtlVector<int32_t> m_vecHeal;   // +0x550
};

// server.dll:0x118e30 (2098 B, slot 245). Heals the target and damages the enemies around it by the same amount.
void CDAC_Ability_Omniknight_Purification::OnSpellStart()
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    if (!pTarget || HasModifierState(pTarget, MODIFIER_STATE_INVULNERABLE) || DAC_TriggerSpellReflect(pTarget, this))
        return;
    int32_t nHeal = GetLevelSpecialValue(m_vecHeal, m_iLevel);
    int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    FUN_2b6880(pTarget, (float)nHeal, this, false, true, GetAbilityCaster(this));

    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_omniknight/omniknight_purification.vpcf", 2, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, pTarget, 1, nullptr, vec3_invalid);
    SetParticleControlValue(nFXIndex, 1, Vector((float)nRadius, (float)nRadius, (float)nRadius));
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);

    ParticleIndex_t nCastFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_omniknight/omniknight_purification_cast.vpcf", 2, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nCastFXIndex, 0, GetAbilityCaster(this), 5, "attach_attack2", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nCastFXIndex, 1, pTarget, 1, nullptr, vec3_invalid);
    GameParticleManager()->ReleaseParticleIndex(nCastFXIndex);

    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Omniknight.Purification", nullptr, false);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(GetAbilityCaster(this)->m_iTeamNum, UnitOrigin(pTarget), nRadius, 2, 0x37, 0x4000000, FIND_ANY_ORDER);
    for (CDAC_NPC* pUnit : vecUnits) {
        if (HasModifierState(pUnit, MODIFIER_STATE_INVULNERABLE))
            continue;
        FUN_2b65f0(GetAbilityCaster(this), pUnit, this, (float)nHeal, 4, 0, 0);
        ParticleIndex_t nHitFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_omniknight/omniknight_purification_hit.vpcf", 1, pTarget);
        GameParticleManager()->SetParticleControlEnt(nHitFXIndex, 1, pUnit, 5, "attach_hitloc", vec3_invalid);
        GameParticleManager()->ReleaseParticleIndex(nHitFXIndex);
    }
}
