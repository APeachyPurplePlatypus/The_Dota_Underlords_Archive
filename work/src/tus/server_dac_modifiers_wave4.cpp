// src: server.dll DAC Modifiers Wave 4 (7 non-LTCG funcs = 1,932 B):
//      0x35d840 CDAC_Modifier_AnessixMartyrsBoon::DeclareFunctions (387 B, slot 75)
//      0x2706d0 CDAC_Modifier_HornOfTheAlpha::OnCreated (338 B, slot 68)
//      0x351ca0 CDAC_Modifier_LightningRound::OnCreated (325 B, slot 68)
//      0x11b200 CDAC_Modifier_DoomBringer_Doom::OnCreated (245 B, slot 68)
//      0x14f2d0 CDAC_Modifier_Spiderling_Passive::OnEvent (236 B)
//      0x114820 CDAC_Modifier_Treant_LeechSeed::OnCreated (210 B, slot 68)
//      0x313d90 CDAC_Modifier_WildAlliance_SpiritLink::OnDeath (191 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/src/server.dll/include
#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_gamemodes.h"

// ---- 1. server.dll:0x35d840 (387 B) ----
class CDAC_Modifier_AnessixMartyrsBoon : public CDAC_Modifier {
public:
    void DeclareFunctions() override; // src: server.dll:0x35d840 (387 B, slot 75)

    virtual CModifierFunctionResult OnEndOfMedicine(const CModifierParams& params); // slot 93 (+0x2e8); guess: name
    virtual CModifierFunctionResult OnSweetTalk(const CModifierParams& params);     // slot 94 (+0x2f0); guess: name
    virtual CModifierFunctionResult OnInstantRegret(const CModifierParams& params); // slot 95 (+0x2f8); guess: name

    int32_t m_nHealthCost;      // +0x840 guess: name
    float m_flHealAmount;       // +0x844 guess: name
    float m_flDuration;         // +0x848 guess: name
    int32_t m_nDamageAmount;    // +0x84c guess: name
    float m_flBonusValue;       // +0x850 guess: name
    bool m_bEndOfMedicineReady; // +0x854 guess: name
};
static_assert(offsetof(CDAC_Modifier_AnessixMartyrsBoon, m_bEndOfMedicineReady) == 0x854, "m_bEndOfMedicineReady");

void CDAC_Modifier_AnessixMartyrsBoon::DeclareFunctions()
{
    if (FUN_2bfec0(GetModifierCaster(this), "end_of_medicine_talent")) {
        m_bEndOfMedicineReady = false;
        m_ModifierFunctions[45] = static_cast<CModifierFunctionResult (CDAC_Modifier::*)(const CModifierParams&)>(
            &CDAC_Modifier_AnessixMartyrsBoon::OnEndOfMedicine);
    }
    if (FUN_2bfec0(GetModifierCaster(this), "instant_regret_talent")) {
        m_ModifierFunctions[167] = static_cast<CModifierFunctionResult (CDAC_Modifier::*)(const CModifierParams&)>(
            &CDAC_Modifier_AnessixMartyrsBoon::OnInstantRegret);
    }
    if (FUN_2bfec0(GetModifierCaster(this), "sweet_talk_talent")) {
        m_ModifierFunctions[143] = static_cast<CModifierFunctionResult (CDAC_Modifier::*)(const CModifierParams&)>(
            &CDAC_Modifier_AnessixMartyrsBoon::OnSweetTalk);
    }
}

// ---- 2. server.dll:0x2706d0 (338 B) ----
class CDAC_Modifier_HornOfTheAlpha : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // src: server.dll:0x2706d0 (338 B, slot 68)

    int32_t m_nSummonUnitID;     // +0x840 str "summon_unit_id"
    int32_t m_nSummonRange;      // +0x844 str "summon_range"
    float m_flSummonCooldown;    // +0x848 str "summon_cooldown"
    float m_flSummonDuration;    // +0x84c str "summon_duration"
    int32_t m_nBonusAttackCount; // +0x850 str "bonus_attack_count"
    int32_t m_nBonusMaxHP;       // +0x854 str "bonus_max_hp"
    CBaseHandle m_hSummon;       // +0x858
};
static_assert(offsetof(CDAC_Modifier_HornOfTheAlpha, m_hSummon) == 0x858, "m_hSummon");

void CDAC_Modifier_HornOfTheAlpha::OnCreated(KeyValues* pKV)
{
    m_nSummonUnitID = pKV->GetInt("summon_unit_id", 0);
    m_nSummonRange = pKV->GetInt("summon_range", 0);
    m_flSummonCooldown = pKV->GetFloat("summon_cooldown", 0.0f);
    m_flSummonDuration = pKV->GetFloat("summon_duration", 0.0f);
    m_nBonusAttackCount = pKV->GetInt("bonus_attack_count", 0);
    m_nBonusMaxHP = pKV->GetInt("bonus_max_hp", 0);
    m_hSummon.m_Index = 0xFFFFFFFFu;

    CDAC_NPC* pParent = GetModifierParent(this);
    if (g_pGameRules) {
        const DACUnitDef* pDef = g_pDACGameManager->FindUnitDefinition(pParent->m_nUnitID);
        if (pDef && pDef->m_bIsUnderlord) {
            m_flThinkInterval = m_flSummonCooldown;
            m_flThinkTimeAccumulator = 0.0f;
        }
    }
}

// ---- 3. server.dll:0x351ca0 (325 B) ----
class CDAC_Modifier_LightningRound : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // src: server.dll:0x351ca0 (325 B, slot 68)

    int32_t m_nBonusMagicResist; // +0x840 str "bonus_magic_resist"
    int32_t m_nBonusArmor;       // +0x844 str "bonus_armor"
    int32_t m_nBonusAspd;        // +0x848 str "bonus_aspd"
    int32_t m_nBonusMana;        // +0x84c str "bonus_mana"
    int32_t m_nLostHealthPct;    // +0x850 str "lost_health_pct"
};
static_assert(offsetof(CDAC_Modifier_LightningRound, m_nLostHealthPct) == 0x850, "m_nLostHealthPct");

void CDAC_Modifier_LightningRound::OnCreated(KeyValues* pKV)
{
    m_nBonusMagicResist = pKV->GetInt("bonus_magic_resist", 0);
    m_nBonusArmor = pKV->GetInt("bonus_armor", 0);
    m_nBonusAspd = pKV->GetInt("bonus_aspd", 0);
    m_nBonusMana = pKV->GetInt("bonus_mana", 0);
    m_nLostHealthPct = pKV->GetInt("lost_health_pct", 0);
    if (GetSynergyLevel() == 4) {
        CDAC_NPC* pParent = GetModifierParent(this);
        float flMana = static_cast<float>(m_nBonusMana);
        float flMaxMana = pParent->m_flMaxMana;
        if (flMana > flMaxMana) {
            flMana = flMaxMana;
        } else if (flMana < 0.0f) {
            flMana = 0.0f;
        }
        pParent->m_flMana = flMana;
    }
    Msg("Synergy level: %d\n", GetSynergyLevel());
}

// ---- 4. server.dll:0x11b200 (245 B) ----
class CDAC_Modifier_DoomBringer_Doom : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // src: server.dll:0x11b200 (245 B, slot 68)

    int32_t m_nDamage; // +0x840 str "damage"
};
static_assert(offsetof(CDAC_Modifier_DoomBringer_Doom, m_nDamage) == 0x840, "m_nDamage");

void CDAC_Modifier_DoomBringer_Doom::OnCreated(KeyValues* pKV)
{
    m_nDamage = pKV->GetInt("damage", 0);
    m_flThinkInterval = GetModifierParent(this)->GetStatusResistedDuration(1.0f, GetModifierCaster(this));
    m_flThinkTimeAccumulator = 0.0f;
    OnIntervalThink();
}

// ---- 5. server.dll:0x14f2d0 (236 B) ----
class CDAC_Modifier_Spiderling_Passive : public CDAC_Modifier {
public:
    CModifierFunctionResult OnEvent(const CModifierParams& params); // src: server.dll:0x14f2d0 (236 B); guess: name
};

CModifierFunctionResult CDAC_Modifier_Spiderling_Passive::OnEvent(const CModifierParams& params)
{
    (void)params;
    if (GetModifierParent(this)->IsAlive()) {
        FUN_2bce50(GetModifierParent(this));
    }
    return 0.0f;
}

// ---- 6. server.dll:0x114820 (210 B) ----
class CDAC_Modifier_Treant_LeechSeed : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // src: server.dll:0x114820 (210 B, slot 68)

    int32_t m_nLeechDamage;    // +0x840 str "leech_damage"
    float m_flDamageInterval;  // +0x844 str "damage_interval"
    int32_t m_nRadius;         // +0x848 str "radius"
    int32_t m_nProjectileSpeed; // +0x84c str "projectile_speed"
    int32_t m_nMovementSlow;   // +0x850 str "movement_slow"
};
static_assert(offsetof(CDAC_Modifier_Treant_LeechSeed, m_nMovementSlow) == 0x850, "m_nMovementSlow");

void CDAC_Modifier_Treant_LeechSeed::OnCreated(KeyValues* pKV)
{
    m_nLeechDamage = pKV->GetInt("leech_damage", 0);
    m_flDamageInterval = pKV->GetFloat("damage_interval", 0.0f);
    m_nRadius = static_cast<int32_t>(pKV->GetFloat("radius", 0.0f));
    m_nProjectileSpeed = static_cast<int32_t>(pKV->GetFloat("projectile_speed", 0.0f));
    m_nMovementSlow = pKV->GetInt("movement_slow", 0);
    OnIntervalThink();
    m_flThinkInterval = static_cast<float>(m_flDamageInterval + 0.01);
    m_flThinkTimeAccumulator = 0.0f;
}

// ---- 7. server.dll:0x313d90 (191 B) ----
class CDAC_Modifier_WildAlliance_SpiritLink : public CDAC_Modifier {
public:
    CModifierFunctionResult OnDeath(const CModifierParams& params); // src: server.dll:0x313d90 (191 B); guess: name

    int32_t m_nSharePct;                 // +0x840 guess: name
    int32_t m_nFlags844;                 // +0x844 guess: name
    CUtlVector<CDAC_NPC*> m_vecLinkedUnits; // +0x848 guess: name
};
static_assert(offsetof(CDAC_Modifier_WildAlliance_SpiritLink, m_vecLinkedUnits) == 0x848, "m_vecLinkedUnits");

CModifierFunctionResult CDAC_Modifier_WildAlliance_SpiritLink::OnDeath(const CModifierParams& params)
{
    CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(params.hunit));
    if (UtlVectorFind(m_vecLinkedUnits, pUnit) >= 0) {
        FUN_2a2d00(this, false);
    }
    return 0.0f;
}
