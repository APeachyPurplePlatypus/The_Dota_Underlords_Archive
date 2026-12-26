// src: RTTI CDAC_Timbersaw_WhirlingDeath, CDAC_Item_PipeOLD; key, modifier, sound and particle names; members of WhirlingDeath as in dac_ability_lists.h
// Abilities that act on every unit found by FindUnitsInCellRange and call SetParticleControlEnt (0x725f60).
// The shipped code keeps xmm3 over the call of the caster getter 0x0cc320, so its body stands here too.
#include "server_modifier_death_area_ltcg.cpp"
#include "server_particle_control_ent_body_ltcg.cpp"
#include "source2/dac_npc_modifiers.h"
#include "source2/dac_item_dtors.h"
#include "../server.dll/include/dac_ability_owner_handles.h"

// server.dll:0xcc320 (117 B, a leaf without .pdata, so it cannot have a row): the caster of an ability. guess: name
CDAC_NPC* CasterOfAbility(const CDAC_Ability* pAbility)
{
    return GetOwnerUnit(pAbility);
}

class CDAC_Timbersaw_WhirlingDeath : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<int32_t> m_vecRadius; // +0x550
};

// server.dll:0x10c480 (1586 B, slot 245)
void CDAC_Timbersaw_WhirlingDeath::OnSpellStart()
{
    int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_shredder/shredder_whirling_death.vpcf", 2, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetAbilityCaster(this), 5, "attach_hitloc", UnitOrigin(GetAbilityCaster(this)));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetAbilityCaster(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->SetParticleControl(nFXIndex.m_Data, 2, Vector((float)nRadius, (float)nRadius, (float)nRadius));
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Shredder.WhirlingDeath.Cast", nullptr, false);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(GetAbilityCaster(this)->m_iTeamNum, UnitOrigin(GetAbilityCaster(this)), nRadius, 2, 0x37, 0x4000000, FIND_ANY_ORDER);
    for (CDAC_NPC* pUnit : vecUnits) {
        FUN_2b65f0(CasterOfAbility(this), pUnit, this, (float)GetLevelSpecialValue(m_vecDamage, m_iLevel), 4, 0, 0);
        DACGameRules()->EmitSoundOnUnit(pUnit, true, "Hero_Shredder.WhirlingDeath.Damage", nullptr, false);
    }
}

// guess: member names, taken from the keys
class CDAC_Item_PipeOLD : public CDAC_Item {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecBarrierRadius; // +0x578
    CUtlVector<int32_t> m_vecBarrierAmount; // +0x590
    CUtlVector<float> m_vecBarrierDuration; // +0x5a8
};
static_assert(offsetof(CDAC_Item_PipeOLD, m_vecBarrierRadius) == 0x578, "m_vecBarrierRadius");

// server.dll:0x24d4d0 (1597 B, slot 245). The name in the key values and the name of the modifier differ in the shipped code too.
void CDAC_Item_PipeOLD::OnSpellStart()
{
    int32_t nRadius = GetLevelSpecialValue(m_vecBarrierRadius, m_iLevel);
    int32_t nAmount = GetLevelSpecialValue(m_vecBarrierAmount, m_iLevel);
    int32_t nDuration = (int32_t)GetLevelSpecialValue(m_vecBarrierDuration, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(GetAbilityCaster(this)->m_iTeamNum, UnitOrigin(GetAbilityCaster(this)), nRadius, 1, 0x37, 0, FIND_ANY_ORDER);
    for (CDAC_NPC* pUnit : vecUnits) {
        KeyValues kv("modifier_item_pipe_barrier_old");
        kv.SetFloat("duration", (float)nDuration);
        kv.SetInt("barrier_amount", nAmount);
        pUnit->AddNewModifier(CasterOfAbility(this), this, "modifier_pipe_barrier_old", &kv, false);
    }
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/items2_fx/pipe_of_insight_launch.vpcf", 1, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetAbilityCaster(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    CDAC_Ability* pAbility = static_cast<CDAC_Ability*>(EntityFromHandle(GetAbilityCaster(this)->m_hAbility));
    if (pAbility && pAbility->m_bChanneling[0])
        pAbility->InterruptChannel();
}
