// src: RTTI CDAC_Ability_* named below; modifier, sound, particle and key names; members as in dac_ability_lists.h
// Third group of abilities that call CGameParticleManager::SetParticleControlEnt (0x725f60).
#include "server_particle_control_ent_body_ltcg.cpp"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "../server.dll/include/dac_ability_owner_handles.h"

class CDAC_Ability_Sven_GodsStrength : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecBonusDamageFromCast; // +0x538
};

// server.dll:0x12d510 (1554 B, slot 245)
void CDAC_Ability_Sven_GodsStrength::OnSpellStart()
{
    KeyValues kvMarker("modifier_knight_bonus_marker");
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_knight_bonus_marker", &kvMarker, false);
    KeyValues kvStrength("modifier_sven_gods_strength");
    kvStrength.SetInt("bonus_damage_from_cast", GetLevelSpecialValue(m_vecBonusDamageFromCast, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_sven_gods_strength", &kvStrength, false);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_sven/sven_spell_gods_strength.vpcf", 1, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetAbilityCaster(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Sven.GodsStrength", nullptr, false);
}

class CDAC_Ability_Lina_LagunaBlade : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecDamage;     // +0x538
    CUtlVector<float> m_vecDamageDelay;  // +0x550
    CUtlVector<float> m_vecFireDuration; // +0x568
};

inline Vector RaisedPosition(const Vector& vecPosition, float flHeight)
{
    return Vector(vecPosition.x, vecPosition.y, vecPosition.z + flHeight);
}

// server.dll:0x125c50 (1644 B, slot 245). The position of the target is computed and not used.
void CDAC_Ability_Lina_LagunaBlade::OnSpellStart()
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    if (!pTarget)
        return;
    Vector vecTarget = UnitOrigin(pTarget);
    if (!DAC_TriggerSpellReflect(pTarget, this)) {
        KeyValues kv("modifier_lina_laguna_blade");
        kv.SetFloat("duration", GetLevelSpecialValue(m_vecDamageDelay, m_iLevel));
        kv.SetFloat("damage", (float)GetLevelSpecialValue(m_vecDamage, m_iLevel));
        kv.SetFloat("fire_duration", GetLevelSpecialValue(m_vecFireDuration, m_iLevel));
        pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_lina_laguna_blade", &kv, true);
        DACGameRules()->EmitSoundOnUnit(pTarget, true, "Ability.LagunaBladeImpact", nullptr, false);
    }
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_lina/lina_spell_laguna_blade.vpcf", 2, GetOwnerUnit(this), nullptr, GetOwnerUnit(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetAbilityCaster(this), 5, "attach_attack1", RaisedPosition(UnitOrigin(GetAbilityCaster(this)), 96.0f));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, pTarget, 5, "attach_hitloc", vec3_invalid);
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Ability.LagunaBlade", nullptr, false);
}
