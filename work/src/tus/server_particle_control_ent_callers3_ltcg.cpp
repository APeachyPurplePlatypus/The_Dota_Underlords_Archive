// src: RTTI CDAC_Modifier_* named below; key names, particle names, attachment names, str "Ability.PlasmaField"
// Third group of modifiers that call CGameParticleManager::SetParticleControlEnt (0x725f60) and AddParticle (0x2a3a20).
#include "server_particle_control_ent_body_ltcg.cpp"
#include "source2/server_dac_ability_cast.h"

class CDAC_Modifier_TemplarAssassin_RefractionDamage : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nBonusDamage; // +0x840
};

// server.dll:0xd2ef0 (1030 B, slot 68)
void CDAC_Modifier_TemplarAssassin_RefractionDamage::OnCreated(KeyValues* pKV)
{
    m_nBonusDamage = pKV->GetInt("bonus_damage");
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_templar_assassin/templar_assassin_refraction_dmg.vpcf", 2, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 2, GetModifierParent(this), 5, "attach_attack1", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 3, GetModifierParent(this), 5, "attach_attack2", vec3_invalid);
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_TemplarAssassin_RefractionAbsorb : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nDamageThreshold; // +0x840
};

// server.dll:0xd3570 (1030 B, slot 68)
void CDAC_Modifier_TemplarAssassin_RefractionAbsorb::OnCreated(KeyValues* pKV)
{
    m_nDamageThreshold = pKV->GetInt("damage_threshold");
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_templar_assassin/templar_assassin_refraction.vpcf", 2, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 2, GetModifierParent(this), 5, "attach_attack1", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 3, GetModifierParent(this), 5, "attach_attack2", vec3_invalid);
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_Razor_PlasmaField : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    float m_flRadius;           // +0x840 guess: name; the next four are written here only
    float m_flLastRadius;       // +0x844 guess: name
    float m_flStartTime;        // +0x848 guess: name
    bool m_bReturning;          // +0x84c guess: name
    ParticleIndex_t m_nFXIndex; // +0x850
    uint8_t m_Unread854[0x1c];  // +0x854
    int32_t m_nSpeed;           // +0x870
    int32_t m_nRadius;          // +0x874 in board cells
    int32_t m_nDamageMin;       // +0x878
    int32_t m_nDamageMax;       // +0x87c
};

// server.dll:0xf6710 (1011 B, slot 68)
void CDAC_Modifier_Razor_PlasmaField::OnCreated(KeyValues* pKV)
{
    const int k_nCellSize = 128;
    m_nSpeed = pKV->GetInt("speed");
    m_nRadius = pKV->GetInt("radius");
    m_nDamageMin = pKV->GetInt("damage_min");
    m_nDamageMax = pKV->GetInt("damage_max");
    m_flRadius = 0.0f;
    m_flLastRadius = 0.0f;
    m_flStartTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
    m_bReturning = false;
    m_flThinkInterval = 0.0f;
    m_flThinkTimeAccumulator = 0.0f;
    Vector vecSpeedRadius((float)m_nSpeed, (float)(m_nRadius * k_nCellSize), 1.0f);
    Vector vecOrigin = UnitOrigin(GetModifierParent(this));
    m_nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_razor/razor_plasmafield.vpcf", 2, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 0, GetModifierCaster(this), 1, nullptr, UnitOrigin(GetModifierCaster(this)));
    GameParticleManager()->SetParticleControl(m_nFXIndex.m_Data, 1, vecSpeedRadius);
    AddParticle(m_nFXIndex.m_Data);
    DACGameRules()->EmitSoundOnUnit(GetModifierCaster(this), true, "Ability.PlasmaField", nullptr, false);
}

class CDAC_Modifier_Bristleback_QuillSpray : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    ParticleIndex_t m_nFXIndex; // +0x840
};

// server.dll:0x15a0f0 (1218 B, slot 68)
void CDAC_Modifier_Bristleback_QuillSpray::OnCreated(KeyValues* pKV)
{
    float flStrength = GetStackCount() * 0.2f;
    m_nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_bristleback/bristleback_quill_spray_hit.vpcf", 2, GetModifierParent(this), nullptr, GetModifierCaster(this));
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 0, GetModifierParent(this), 1, nullptr, UnitOrigin(GetModifierParent(this)));
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 1, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 2, GetModifierCaster(this), 1, nullptr, UnitOrigin(GetModifierCaster(this)));
    GameParticleManager()->SetParticleControl(m_nFXIndex.m_Data, 3, Vector(flStrength, flStrength, flStrength));
    AddParticle(m_nFXIndex.m_Data);
}
