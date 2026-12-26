// src: RTTI CDAC_Modifier_* named below; key names, particle names, str "attach_hitloc", "attach_attack1", "attach_weapon", "attach_eyes"
// Second group of modifiers that call CGameParticleManager::SetParticleControlEnt (0x725f60) and AddParticle (0x2a3a20).
#include "server_particle_control_ent_body_ltcg.cpp"
#include "source2/dac_unit_runtime.h"
#include <math.h>

// guess: member names, taken from the keys
class CDAC_Modifier_Pipe_BarrierOLD : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nBarrierRemaining; // +0x840
    int32_t m_nBarrierAmount;    // +0x844
};

// server.dll:0x24db20 (429 B, slot 68)
void CDAC_Modifier_Pipe_BarrierOLD::OnCreated(KeyValues* pKV)
{
    m_nBarrierRemaining = m_nBarrierAmount = pKV->GetInt("barrier_amount");
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/items2_fx/pipe_of_insight.vpcf", 1, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 1, nullptr, vec3_invalid);
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_OctarineEssence_Shield : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nBarrierAmount;    // +0x840
    int32_t m_nBarrierRemaining; // +0x844
};

// server.dll:0x27d4a0 (429 B, slot 68)
void CDAC_Modifier_OctarineEssence_Shield::OnCreated(KeyValues* pKV)
{
    m_nBarrierRemaining = m_nBarrierAmount = pKV->GetInt("barrier_amount");
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/items2_fx/pipe_of_insight.vpcf", 1, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 1, nullptr, vec3_invalid);
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_Pipe_Barrier : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nBarrierAmount;      // +0x840
    int32_t m_nBarrierRemaining;   // +0x844
    int32_t m_nOffensiveAoeDamage; // +0x848
    int32_t m_nOffensiveAoeRadius; // +0x84c
};

// server.dll:0x282d20 (483 B, slot 68)
void CDAC_Modifier_Pipe_Barrier::OnCreated(KeyValues* pKV)
{
    m_nBarrierAmount = pKV->GetInt("barrier_amount");
    m_nOffensiveAoeDamage = pKV->GetInt("offensive_aoe_damage");
    m_nOffensiveAoeRadius = pKV->GetInt("offensive_aoe_radius");
    m_nBarrierRemaining = m_nBarrierAmount;
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/items2_fx/pipe_of_insight.vpcf", 1, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 1, nullptr, vec3_invalid);
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_StormSpirit_Overload : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nDamage;          // +0x840
    int32_t m_nCharges;         // +0x844
    int32_t m_nAttackSpeedLoss; // +0x848
    float m_flSlowDuration;     // +0x84c
};

// server.dll:0x17d1e0 (501 B, slot 68)
void CDAC_Modifier_StormSpirit_Overload::OnCreated(KeyValues* pKV)
{
    m_nDamage = pKV->GetInt("damage");
    m_nCharges = pKV->GetInt("charges");
    m_nAttackSpeedLoss = pKV->GetInt("attack_speed_loss");
    m_flSlowDuration = pKV->GetFloat("slow_duration");
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_stormspirit/stormspirit_overload_ambient.vpcf", 2, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierParent(this), 5, "attach_attack1", vec3_invalid);
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_Hobgen_MoltenArmor : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nArmor; // +0x840
};

// server.dll:0x390b80 (521 B, slot 68)
void CDAC_Modifier_Hobgen_MoltenArmor::OnCreated(KeyValues* pKV)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    m_nArmor = pKV->GetInt("armor_per_level") * pParent->m_nRank;
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/underlords/hobgen/hobgen_molten_armor.vpcf", 7, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 1, nullptr, vec3_invalid);
    AddParticle(nFXIndex.m_Data, false, false, -1, false, true);
}

class CDAC_Modifier_Armlet : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nAttackDamage;        // +0x840
    int32_t m_nArmor;               // +0x844
    int32_t m_nHealthLossPerSecond; // +0x848
    float m_flTickInterval;         // +0x84c
};

// server.dll:0x2254c0 (609 B, slot 68)
void CDAC_Modifier_Armlet::OnCreated(KeyValues* pKV)
{
    m_nAttackDamage = pKV->GetInt("attack_damage");
    m_nArmor = pKV->GetInt("armor");
    m_nHealthLossPerSecond = pKV->GetInt("health_loss_per_second");
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/items_fx/armlet.vpcf", 1, GetModifierCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    AddParticle(nFXIndex.m_Data);
    m_flThinkInterval = m_flTickInterval;
    m_flThinkTimeAccumulator = 0.0f;
}

class CDAC_Modifier_BloodSeeker_Movement : public CDAC_Modifier {
public:
    void OnIntervalThink() override;

    ParticleIndex_t m_nFXIndex; // +0x840
};

// server.dll:0x2c9430 (614 B, slot 67). The blood trail shows while the unit moves.
void CDAC_Modifier_BloodSeeker_Movement::OnIntervalThink()
{
    if (GetModifierParent(this)->m_pUnitData->m_eActivity == k_EDACUnitActivity_Move) {
        if (m_nFXIndex.m_Data == 0xffffffff) {
            CDAC_NPC* pParent = GetModifierParent(this);
            m_nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_bloodseeker/bloodseeker_rupture.vpcf", 2, pParent, nullptr, GetModifierCaster(this));
            GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 0, GetModifierParent(this), 5, "attach_hitloc", vec3_invalid);
        }
    } else if (m_nFXIndex.m_Data != 0xffffffff) {
        GameParticleManager()->DestroyParticle(m_nFXIndex, false);
        m_nFXIndex = ParticleIndex_t();
    }
}

class CDAC_Modifier_Sven_GodsStrength : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nBonusDamageFromCast; // +0x840
    int32_t m_nBonusDamageFromAce;  // +0x844
};

// server.dll:0x12db70 (616 B, slot 68)
void CDAC_Modifier_Sven_GodsStrength::OnCreated(KeyValues* pKV)
{
    m_nBonusDamageFromCast = pKV->GetInt("bonus_damage_from_cast");
    m_nBonusDamageFromAce = pKV->GetInt("bonus_damage_from_ace");
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_sven/sven_spell_gods_strength_ambient.vpcf", 1, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierParent(this), 5, "attach_weapon", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 2, GetModifierParent(this), 5, "attach_eyes", vec3_invalid);
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_Radiance_Debuff : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nAuraRadius;  // +0x840
    int32_t m_nAuraHealing; // +0x844
    int32_t m_nAuraDamage;  // +0x848
    int32_t m_nMissPercent; // +0x84c
};

// server.dll:0x284260 (637 B, slot 68). An invisible caster does not show where the effect comes from.
void CDAC_Modifier_Radiance_Debuff::OnCreated(KeyValues* pKV)
{
    m_nAuraRadius = pKV->GetInt("aura_radius");
    m_nAuraHealing = pKV->GetInt("aura_healing");
    m_nAuraDamage = pKV->GetInt("aura_damage");
    m_nMissPercent = pKV->GetInt("miss_percent");
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/items2_fx/radiance.vpcf", 1, GetModifierParent(this));
    if (HasModifierState(GetModifierCaster(this), MODIFIER_STATE_INVISIBLE))
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 1, nullptr, vec3_invalid);
    else
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierCaster(this), 1, nullptr, vec3_invalid);
    AddParticle(nFXIndex.m_Data);
    m_flThinkInterval = 1.0f;
    m_flThinkTimeAccumulator = 0.0f;
}

class CDAC_Modifier_Kunkka_Tidebringer : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nDamageBonus; // +0x840
    int32_t m_nCleavePct;   // +0x844
};

// server.dll:0x30f0e0 (781 B, slot 68)
void CDAC_Modifier_Kunkka_Tidebringer::OnCreated(KeyValues* pKV)
{
    m_nDamageBonus = pKV->GetInt("damage_bonus");
    m_nCleavePct = pKV->GetInt("cleave_pct");
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_kunkka/kunkka_weapon_tidebringer.vpcf", 1, GetModifierCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierCaster(this), 5, "attach_tidebringer", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierCaster(this), 5, "attach_tidebringer_2", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 2, GetModifierCaster(this), 5, "attach_sword", vec3_invalid);
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_Juggernaut_BladeFury : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    float m_flDamageTick; // +0x840
    int32_t m_nDamage;    // +0x844
    int32_t m_nRadius;    // +0x848 in board cells
};

// server.dll:0x106840 (787 B, slot 68)
void CDAC_Modifier_Juggernaut_BladeFury::OnCreated(KeyValues* pKV)
{
    const int k_nCellSize = 128;
    m_flDamageTick = pKV->GetFloat("damage_tick");
    m_nDamage = pKV->GetInt("damage");
    m_nRadius = pKV->GetInt("radius");
    m_flThinkInterval = m_flDamageTick;
    m_flThinkTimeAccumulator = 0.0f;
    int32_t nRadius = m_nRadius * k_nCellSize;
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_juggernaut/juggernaut_blade_fury.vpcf", 1, GetModifierParent(this));
    GameParticleManager()->SetParticleControl(nFXIndex.m_Data, 5, Vector((float)nRadius, (float)nRadius, (float)nRadius));
    AddParticle(nFXIndex.m_Data);
    ParticleIndex_t nNullFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_juggernaut/juggernaut_blade_fury_null.vpcf", 2, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nNullFXIndex, 0, GetModifierParent(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->SetParticleControl(nNullFXIndex.m_Data, 5, Vector((float)nRadius, (float)nRadius, (float)nRadius));
    AddParticle(nNullFXIndex.m_Data);
}

// The class of 0x29d820 (SetStackCount), which ends with a jump to this function
class CDAC_Modifier_Poison : public CDAC_Modifier {
public:
    void UpdateStackParticle(); // guess: name

    int32_t m_nUnread840;       // +0x840
    ParticleIndex_t m_nFXIndex; // +0x844
};

// server.dll:0x29d880 (617 B). Shows the number of stacks above the unit.
void CDAC_Modifier_Poison::UpdateStackParticle()
{
    if (m_nFXIndex.m_Data == 0xffffffff) {
        m_nFXIndex = GameParticleManager()->CreateParticle("particles/underlords/enno/enno_poison_stack.vpcf", GetEffectAttachType(), GetModifierParent(this), nullptr, GetModifierCaster(this));
        AddParticle(m_nFXIndex.m_Data, false, false, -1, false, ShouldUseOverheadOffset());
    }
    {
        Vector vecStacks;
        vecStacks.x = 1.0f;
        vecStacks.y = GetStackCount() * 0.1f;
        vecStacks.z = -1.0f;
        GameParticleManager()->SetParticleControl(m_nFXIndex.m_Data, 1, vecStacks);
        float flStacks = (float)GetStackCount();
        vecStacks.x = (float)(GetStackCount() > 9);
        vecStacks.y = fmodf(flStacks, 10.0f);
        vecStacks.z = 0.0f;
        GameParticleManager()->SetParticleControl(m_nFXIndex.m_Data, 1, vecStacks);
    }
    GameParticleManager()->SetParticleShouldDraw(m_nFXIndex.m_Data, true);
}
