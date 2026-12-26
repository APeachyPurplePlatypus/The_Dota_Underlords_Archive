// src: RTTI CDAC_TargetDummyTauntOld, CDAC_Axe_BerserkersCall, CDAC_Item_Pipe; modifier, key and particle names
// Second group of functions that act on every unit found by FindUnitsInCellRange and call the small getters whose bodies the shipped link knew.
#include "server_area_effect_callers_ltcg.cpp"
#include "source2/dac_item_dtors.h"

class CDAC_TargetDummyTauntOld : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<float> m_vecDuration; // +0x538
    CUtlVector<int32_t> m_vecRadius; // +0x550
};

// server.dll:0x251420 (1346 B, slot 245). Taunts the enemies in range.
void CDAC_TargetDummyTauntOld::OnSpellStart()
{
    int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(GetAbilityCaster(this)->m_iTeamNum, UnitOrigin(GetAbilityCaster(this)), nRadius, 2, 0x37, 0x10, FIND_ANY_ORDER);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_axe/axe_beserkers_call_owner.vpcf", 1, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetAbilityCaster(this), 5, "attach_mouth", vec3_invalid);
    SetParticleControlValue(nFXIndex, 2, Vector((float)nRadius, (float)nRadius, (float)nRadius));
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    for (CDAC_NPC* pUnit : vecUnits) {
        KeyValues kv("modifier_target_dummy_taunt");
        kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
        pUnit->AddNewModifier(CasterOfAbility(this), this, "modifier_target_dummy_taunt", &kv, false);
    }
}

class CDAC_Axe_BerserkersCall : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecBonusArmor; // +0x538
    CUtlVector<float> m_vecDuration;     // +0x550
    CUtlVector<int32_t> m_vecRadius;     // +0x568
};

// server.dll:0xf1d90 (1968 B, slot 245). Taunts the enemies in range and gives the caster armor.
void CDAC_Axe_BerserkersCall::OnSpellStart()
{
    int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(GetAbilityCaster(this)->m_iTeamNum, UnitOrigin(GetAbilityCaster(this)), nRadius, 2, 0x37, 0x4000010, FIND_ANY_ORDER);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_axe/axe_beserkers_call_owner.vpcf", 1, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetAbilityCaster(this), 5, "attach_mouth", vec3_invalid);
    SetParticleControlValue(nFXIndex, 2, Vector((float)nRadius, (float)nRadius, (float)nRadius));
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    for (CDAC_NPC* pUnit : vecUnits) {
        KeyValues kv("modifier_axe_berserkers_call");
        kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
        pUnit->AddNewModifier(CasterOfAbility(this), this, "modifier_axe_berserkers_call", &kv, false);
    }
    KeyValues kvArmor("modifier_axe_berserkers_call_armor");
    kvArmor.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
    kvArmor.SetInt("bonus_armor", GetLevelSpecialValue(m_vecBonusArmor, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_axe_berserkers_call_armor", &kvArmor, false);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Axe.Berserkers_Call", nullptr, false);
}

// Members as in 0x0d2670 (keys of Spawn)
class CDAC_Item_Pipe : public CDAC_Item {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecBarrierRadius;          // +0x578
    CUtlVector<int32_t> m_vecBarrierAmount;          // +0x590
    CUtlVector<float> m_vecBarrierDuration;          // +0x5a8
    CUtlVector<int32_t> m_vecManaTriggerPercentage;  // +0x5c0
    CUtlVector<int32_t> m_vecBonusMagicalResistance; // +0x5d8
    CUtlVector<int32_t> m_vecOffensiveAoeDamage;     // +0x5f0
    CUtlVector<int32_t> m_vecOffensiveAoeRadius;     // +0x608
    CUtlVector<int32_t> m_vecDefensiveBarrierAmount; // +0x620
};
static_assert(offsetof(CDAC_Item_Pipe, m_vecDefensiveBarrierAmount) == 0x620, "m_vecDefensiveBarrierAmount");

// server.dll:0x2825a0 (1907 B, slot 245). As CDAC_Item_PipeOLD::OnSpellStart, with the three gems.
void CDAC_Item_Pipe::OnSpellStart()
{
    int32_t nRadius = GetLevelSpecialValue(m_vecBarrierRadius, m_iLevel);
    int32_t nAmount;
    if (HasDefensiveGem())
        nAmount = GetLevelSpecialValue(m_vecBarrierAmount, m_iLevel) + GetLevelSpecialValue(m_vecDefensiveBarrierAmount, m_iLevel);
    else
        nAmount = GetLevelSpecialValue(m_vecBarrierAmount, m_iLevel);
    int32_t nDuration = (int32_t)GetLevelSpecialValue(m_vecBarrierDuration, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(GetAbilityCaster(this)->m_iTeamNum, UnitOrigin(GetAbilityCaster(this)), nRadius, 1, 0x37, 0, FIND_ANY_ORDER);
    for (CDAC_NPC* pUnit : vecUnits) {
        if (pUnit == CasterOfAbility(this) && HasSupportGem())
            nAmount *= 2;
        KeyValues kv("modifier_item_pipe_barrier");
        kv.SetFloat("duration", (float)nDuration);
        kv.SetInt("barrier_amount", nAmount);
        kv.SetInt("offensive_aoe_damage", GetLevelSpecialValue(m_vecOffensiveAoeDamage, m_iLevel));
        kv.SetInt("offensive_aoe_radius", GetLevelSpecialValue(m_vecOffensiveAoeRadius, m_iLevel));
        pUnit->AddNewModifier(CasterOfAbility(this), this, "modifier_pipe_barrier", &kv, false);
    }
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/items2_fx/pipe_of_insight_launch.vpcf", 1, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetAbilityCaster(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    CDAC_Ability* pAbility = static_cast<CDAC_Ability*>(EntityFromHandle(GetAbilityCaster(this)->m_hAbility));
    if (pAbility && pAbility->m_bChanneling[0])
        pAbility->InterruptChannel();
}
