// src: RTTI of each class (vtable slot given at the class; slot names: dac_modifier.h); keys, member offsets and types from the code of
//      each address. Members are named after their keys.
// Unproven references: half of them in each function, the KeyValues methods (GetInt 0xbe0a50, GetFloat 0xbe0910, SetInt 0xbe8010, SetFloat
//      0xbe7f40). They match, but the records of these names are only masked.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/dac_modifier.h"
#include "source2/tier1/keyvalues.h"

// ---- OnCreated (slot 68) and OnRefresh (slot 69) copy the values of the creating ability or item into the modifier

class CDAC_Modifier_Wisp_Tether : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV) override;

    int32_t m_nUnknown840; // +0x840 not set here
    int32_t m_nUnknown844; // +0x844 not set here
    int32_t m_nTetherBreakDistance; // +0x848
};

// server.dll:0x152660 (46 B)
void CDAC_Modifier_Wisp_Tether::OnRefresh(KeyValues* pKV)
{
    if (pKV)
        m_nTetherBreakDistance = pKV->GetInt("tether_break_distance", 0);
}

class CDAC_Modifier_Snapfire_Magma_Burn_Slow : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nAttackSlow; // +0x840
};

// server.dll:0x16ba10 (46 B)
void CDAC_Modifier_Snapfire_Magma_Burn_Slow::OnCreated(KeyValues* pKV)
{
    m_nAttackSlow = pKV->GetFloat("attack_slow", 0.0f);
}

class CDAC_Modifier_Armlet : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV) override;

    int32_t m_nAttackDamage; // +0x840
    int32_t m_nUnknown844; // +0x844 not set here
    int32_t m_nHealthLossPerSecond; // +0x848
};

// server.dll:0x225730 (80 B)
void CDAC_Modifier_Armlet::OnRefresh(KeyValues* pKV)
{
    if (pKV) {
        m_nAttackDamage = pKV->GetInt("attack_damage", 0);
        m_nHealthLossPerSecond = pKV->GetInt("health_loss_per_second", 0);
    }
}

class CDAC_Modifier_Satanic : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;
    void OnRefresh(KeyValues* pKV) override;

    int32_t m_nUnknown840; // +0x840 not set here
    int32_t m_nBonusHealth; // +0x844
};

// server.dll:0x2865e0 (42 B)
void CDAC_Modifier_Satanic::OnCreated(KeyValues* pKV)
{
    m_nBonusHealth = pKV->GetInt("bonus_health", 0);
}

// server.dll:0x286610 (46 B)
void CDAC_Modifier_Satanic::OnRefresh(KeyValues* pKV)
{
    if (pKV)
        m_nBonusHealth = pKV->GetInt("bonus_health", 0);
}

class CDAC_Modifier_VladmirsOffering : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nDefensiveArmor; // +0x840
    int32_t m_nOffensiveDamage; // +0x844
    int32_t m_nSupportLifesteal; // +0x848
    int32_t m_nDamage; // +0x84c
    int32_t m_nArmor; // +0x850
    int32_t m_nLifesteal; // +0x854
};

// server.dll:0x29b4c0 (171 B)
void CDAC_Modifier_VladmirsOffering::OnCreated(KeyValues* pKV)
{
    m_nDefensiveArmor = pKV->GetInt("defensive_armor", 0);
    m_nOffensiveDamage = pKV->GetInt("offensive_damage", 0);
    m_nSupportLifesteal = pKV->GetInt("support_lifesteal", 0);
    m_nDamage = pKV->GetInt("damage", 0);
    m_nArmor = pKV->GetInt("armor", 0);
    m_nLifesteal = pKV->GetInt("lifesteal", 0);
}

class CDAC_Modifier_Tutorial_Buff : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nIncomingDamagePercentage; // +0x840
};

// server.dll:0x29c910 (46 B)
void CDAC_Modifier_Tutorial_Buff::OnCreated(KeyValues* pKV)
{
    m_nIncomingDamagePercentage = pKV->GetFloat("incomming_damage_percentage", 0.0f); // the key is spelled so in the module
}

class CDAC_Modifier_PrestigeDamage : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nUnknown840; // +0x840 not set here
    int32_t m_nIncomingDamage; // +0x844
};

// server.dll:0x2c1c50 (42 B)
void CDAC_Modifier_PrestigeDamage::OnCreated(KeyValues* pKV)
{
    m_nIncomingDamage = pKV->GetInt("incoming_damage", 0);
}

class CDAC_Modifier_Synergy_Knight_Buff : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV) override;

    int32_t m_nUnknown840[4]; // +0x840 not set here
    int32_t m_nPhysicalReduction; // +0x850
    int32_t m_nMagicalReduction; // +0x854
};

// server.dll:0x2f4310 (80 B)
void CDAC_Modifier_Synergy_Knight_Buff::OnRefresh(KeyValues* pKV)
{
    if (pKV) {
        m_nPhysicalReduction = pKV->GetInt("physical_reduction", 0);
        m_nMagicalReduction = pKV->GetInt("magical_reduction", 0);
    }
}

class CDAC_Modifier_DontSufferAlone : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nUnknown840; // +0x840 not set here
    int32_t m_nRange; // +0x844
};

// server.dll:0x350b90 (42 B)
void CDAC_Modifier_DontSufferAlone::OnCreated(KeyValues* pKV)
{
    m_nRange = pKV->GetInt("range", 0);
}

class CDAC_Modifier_DemonWarriorProtect_Aura : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nRange; // +0x840
};

// server.dll:0x3566d0 (51 B)
void CDAC_Modifier_DemonWarriorProtect_Aura::OnCreated(KeyValues* pKV)
{
    m_nRange = pKV->GetInt("range", 0);
    m_flThinkInterval = 0.0f;
    m_flThinkTimeAccumulator = 0.0f;
}

// ---- GetAuraModifierKeyValues (slot 53) hands the values of an aura to the modifier that it applies

class CDAC_Modifier_Barricade_Aura_Rot1 : public CDAC_Modifier {
public:
    void GetAuraModifierKeyValues(KeyValues* pKV) override;

    int32_t m_nRange; // +0x840
    int32_t m_nBlockPct; // +0x844
};

// server.dll:0x2275a0 (70 B)
void CDAC_Modifier_Barricade_Aura_Rot1::GetAuraModifierKeyValues(KeyValues* pKV)
{
    pKV->SetInt("range", m_nRange);
    pKV->SetInt("block_pct", m_nBlockPct);
}

class CDAC_Modifier_AssaultCuirassBuffAura : public CDAC_Modifier {
public:
    void GetAuraModifierKeyValues(KeyValues* pKV) override;

    int32_t m_nAttackSpeedBuff; // +0x840
    int32_t m_nArmorBuff; // +0x844
};

// server.dll:0x23cf00 (70 B)
void CDAC_Modifier_AssaultCuirassBuffAura::GetAuraModifierKeyValues(KeyValues* pKV)
{
    pKV->SetInt("attack_speed_buff", m_nAttackSpeedBuff);
    pKV->SetInt("armor_buff", m_nArmorBuff);
}

class CDAC_Modifier_AssaultCuirassDebuffAura : public CDAC_Modifier {
public:
    void GetAuraModifierKeyValues(KeyValues* pKV) override;

    int32_t m_nAttackSpeedDebuff; // +0x840
    int32_t m_nArmorDebuff; // +0x844
};

// server.dll:0x23d100 (70 B)
void CDAC_Modifier_AssaultCuirassDebuffAura::GetAuraModifierKeyValues(KeyValues* pKV)
{
    pKV->SetInt("attack_speed_debuff", m_nAttackSpeedDebuff);
    pKV->SetInt("armor_debuff", m_nArmorDebuff);
}

class CDAC_Modifier_Cinderwall_Aura : public CDAC_Modifier {
public:
    void GetAuraModifierKeyValues(KeyValues* pKV) override;

    int32_t m_nRange; // +0x840
    float m_flDebuffDuration; // +0x844 key "duration"; guess: name, CDAC_Modifier has an m_flDuration
};

// server.dll:0x354600 (71 B)
void CDAC_Modifier_Cinderwall_Aura::GetAuraModifierKeyValues(KeyValues* pKV)
{
    pKV->SetInt("range", m_nRange);
    pKV->SetFloat("duration", m_flDebuffDuration);
}

class CDAC_Modifier_Hobgen_LetsGoCrazy_Aura : public CDAC_Modifier {
public:
    void GetAuraModifierKeyValues(KeyValues* pKV) override;

    int32_t m_nBonusAttackSpeed; // +0x840 key "bonus_aspd"
    int32_t m_nModelScale; // +0x844
};

// server.dll:0x390ae0 (70 B)
void CDAC_Modifier_Hobgen_LetsGoCrazy_Aura::GetAuraModifierKeyValues(KeyValues* pKV)
{
    pKV->SetInt("bonus_aspd", m_nBonusAttackSpeed);
    pKV->SetInt("model_scale", m_nModelScale);
}
