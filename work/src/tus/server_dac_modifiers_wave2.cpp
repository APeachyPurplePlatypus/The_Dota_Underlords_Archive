// src: server.dll DAC Modifiers Wave 2 (7 non-LTCG funcs = 4,261 B):
//      0x161f00 CDAC_Modifier_EmberSpirit_SleightOfFist_Caster::OnCreated (748 B)
//      0x304250 CDAC_Modifier_Rubick_FadeBolt::ApplyBoltToTarget (743 B, vtable slot 93)
//      0x30fe70 CDAC_Modifier_Alchemist_3star::TriggerChemicalRage (693 B, vtable slot 95)
//      0x27e360 CDAC_Modifier_OrbOfVenom_Dot::OnIntervalThink (622 B)
//      0x3479f0 CDAC_Modifier_Synergy_Summoner::OnUnitSummoned (540 B, vtable slot 93)
//      0x393cf0 CDAC_Modifier_Hobgen_AirStrike_DoT::OnIntervalThink (471 B)
//      0x2f6eb0 CDAC_Modifier_DeathProphet_Exorcism::OnCreated (444 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/src/server.dll/include
#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"

static int32_t s_nUpdateTransmitStateDepth; // src: server.dll:0x1298bdc

// ---- 1. server.dll:0x161f00 (748 B) ----
class CDAC_Modifier_EmberSpirit_SleightOfFist_Caster : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // src: server.dll:0x161f00 (748 B)

    int32_t m_nBonusDamage;     // +0x840 str "bonus_damage"
    float m_flAttackInterval;   // +0x844 str "attack_interval"
};
static_assert(offsetof(CDAC_Modifier_EmberSpirit_SleightOfFist_Caster, m_nBonusDamage) == 0x840, "m_nBonusDamage");
static_assert(offsetof(CDAC_Modifier_EmberSpirit_SleightOfFist_Caster, m_flAttackInterval) == 0x844, "m_flAttackInterval");

void CDAC_Modifier_EmberSpirit_SleightOfFist_Caster::OnCreated(KeyValues* pKV)
{
    m_nBonusDamage = pKV->GetInt("bonus_damage", 0);
    m_flAttackInterval = pKV->GetFloat("attack_interval", 0.0f);
    KeyValues kv("modifier_ember_spirit_sleight_of_fist_caster_invulnerability");
    GetModifierParent(this)->AddNewModifier(
        GetModifierCaster(this), GetModifierAbility(this),
        "modifier_ember_spirit_sleight_of_fist_caster_invulnerability", &kv, false);

    CDAC_NPC* pCaster = GetModifierCaster(this);
    pCaster->SetEffects(static_cast<int>(pCaster->m_fEffects | 0x20u));
    if (pCaster->m_pEntity && !pCaster->m_NetworkTransmitComponent.m_bTransmitStateCached) {
        ++s_nUpdateTransmitStateDepth;
        pCaster->UpdateTransmitState();
        --s_nUpdateTransmitStateDepth;
    }

    OnIntervalThink();
    m_flThinkInterval = m_flAttackInterval;
    m_flThinkTimeAccumulator = 0.0f;
}

// ---- 2. server.dll:0x304250 (743 B) ----
class CDAC_Modifier_Rubick_FadeBolt : public CDAC_Modifier {
public:
    virtual void ApplyBoltToTarget(CDAC_NPC* pTarget); // src: server.dll:0x304250 (743 B, slot 93); guess: name

    int32_t m_nUnk840;            // +0x840 guess: name
    int32_t m_nUnk844;            // +0x844 guess: name
    int32_t m_nDamage;            // +0x848 guess: name
    int32_t m_nDamageReductionPct; // +0x84c str "damage_reduction_pct"
    float m_flDebuffDuration;     // +0x850 str "duration"
};
static_assert(offsetof(CDAC_Modifier_Rubick_FadeBolt, m_nDamage) == 0x848, "m_nDamage");
static_assert(offsetof(CDAC_Modifier_Rubick_FadeBolt, m_flDebuffDuration) == 0x850, "m_flDebuffDuration");

void CDAC_Modifier_Rubick_FadeBolt::ApplyBoltToTarget(CDAC_NPC* pTarget)
{
    int32_t nDamage = m_nDamage;
    FUN_2b65f0(GetModifierCaster(this), pTarget, GetModifierAbility(this),
               static_cast<float>(nDamage), DAMAGE_TYPE_MAGICAL, 0, 0);
    DACGameRules()->EmitSoundOnUnit(pTarget, true, "Hero_Rubick.FadeBolt.Target", nullptr, false);
    KeyValues kv("modifier_rubick_fade_bolt_debuff");
    kv.SetFloat("duration", m_flDebuffDuration);
    kv.SetInt("damage_reduction_pct", m_nDamageReductionPct);
    pTarget->AddNewModifier(GetModifierCaster(this), GetModifierAbility(this),
                            "modifier_rubick_fade_bolt_debuff", &kv, false);
}

// ---- 3. server.dll:0x30fe70 (693 B) ----
class CDAC_Modifier_Alchemist_3star : public CDAC_Modifier {
public:
    virtual void Slot93(); // guess: placeholder
    virtual void Slot94(); // guess: placeholder
    virtual void TriggerChemicalRage(); // src: server.dll:0x30fe70 (693 B, slot 95); guess: name

    int32_t m_nAttackSpeed;     // +0x840 str "attack_speed"
    float m_flRageDuration;     // +0x844 str "rage_duration"
    float m_flDuration;         // +0x848 str "duration"
};
static_assert(offsetof(CDAC_Modifier_Alchemist_3star, m_flDuration) == 0x848, "m_flDuration");

void CDAC_Modifier_Alchemist_3star::TriggerChemicalRage()
{
    KeyValues kv("modifier_alchemist_chemical_rage_transform");
    kv.SetInt("attack_speed", m_nAttackSpeed);
    kv.SetFloat("rage_duration", m_flRageDuration);
    kv.SetFloat("duration", m_flDuration);
    GetModifierParent(this)->AddNewModifier(
        GetModifierCaster(this), GetModifierAbility(this),
        "modifier_alchemist_chemical_rage_transform", &kv, false);
    DACGameRules()->EmitSoundOnUnit(GetModifierCaster(this), true, "Hero_Alchemist.ChemicalRage.Cast", nullptr, false);
}

// ---- 4. server.dll:0x27e360 (622 B) ----
class CDAC_Modifier_OrbOfVenom_Dot : public CDAC_Modifier {
public:
    void OnIntervalThink() override; // src: server.dll:0x27e360 (622 B)

    int32_t m_nDamage; // +0x840 guess: name
};
static_assert(offsetof(CDAC_Modifier_OrbOfVenom_Dot, m_nDamage) == 0x840, "m_nDamage");

// Folded EntityListInstance (w184/w204 form: no EntityListIdentity split, two-compare validity):
// - keeps r9d/r8 register assignment in 0x3479f0 (Synergy_Summoner)
// - folds EntitySystemEntryIndex's IsValid check after hoisted m_hAbility in 0x27e360 (OrbOfVenom_Dot)
// forceinline: expanded at every call site in shipped code
__forceinline CBaseEntity* EntityFromHandleFolded(const CBaseHandle& hEnt)
{
    if (!hEnt.IsValid() || hEnt.m_Index == 0xFFFFFFFEu)
        return nullptr;
    int i = EntitySystemEntryIndex(hEnt);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index)
        return nullptr;
    return pIdentity->m_pInstance;
}

// forceinline: expanded at every call site in shipped code
__forceinline CDAC_Ability* GetModifierAbilityFolded(const CDAC_Modifier* pModifier)
{
    CBaseEntity* pEntity = EntityFromHandleFolded(pModifier->m_hAbility);
    if (!pEntity)
        return nullptr;
    return dynamic_cast<CDAC_Ability*>(pEntity);
}

void CDAC_Modifier_OrbOfVenom_Dot::OnIntervalThink()
{
    if (HasSupportGem()) {
        FUN_2b65f0(GetModifierCaster(this), GetModifierParent(this), GetModifierAbilityFolded(this),
                   static_cast<float>(m_nDamage / 10), DAMAGE_TYPE_MAGICAL, 0, 0);
    } else {
        FUN_2b65f0(GetModifierCaster(this), GetModifierParent(this), GetModifierAbilityFolded(this),
                   static_cast<float>(m_nDamage), DAMAGE_TYPE_MAGICAL, 0, 0);
    }
}

// ---- 5. server.dll:0x3479f0 (540 B) ----
class CDAC_Modifier_Synergy_Summoner : public CDAC_Modifier {
public:
    virtual CModifierFunctionResult OnUnitSummoned(const CModifierParams& params); // src: server.dll:0x3479f0 (540 B, slot 93)

    const void* m_pSynergyDef;          // +0x840 guess: name (synergy definition pointer from OnCreated 0x347960)
    int32_t m_nSynergyID;               // +0x848 guess: name (synergy id from OnCreated 0x347960)
    CUtlVector<int32_t> m_vecDamagePct; // +0x850 str "damage_percent"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Summoner, m_vecDamagePct) == 0x850, "m_vecDamagePct");

CModifierFunctionResult CDAC_Modifier_Synergy_Summoner::OnUnitSummoned(const CModifierParams& params)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandleFolded(params.htarget));
    if (!pTarget || !pTarget->InSameTeam(ToDACNPC(EntityFromHandleFolded(m_hParent))))
        return 0.0f;
    KeyValues kv("modifier_summoner_buff");
    kv.SetInt("damage_percent", GetSynergyLevelValue(m_vecDamagePct, GetSynergyLevel()));
    pTarget->AddNewModifier(pTarget, nullptr, "modifier_summoner_buff", &kv, false);
    return 0.0f;
}

// ---- 6. server.dll:0x393cf0 (471 B) ----
class CDAC_Modifier_Hobgen_AirStrike_DoT : public CDAC_Modifier {
public:
    void OnIntervalThink() override; // src: server.dll:0x393cf0 (471 B)

    int32_t m_nMaxHealthPct; // +0x840 guess: name
};
static_assert(offsetof(CDAC_Modifier_Hobgen_AirStrike_DoT, m_nMaxHealthPct) == 0x840, "m_nMaxHealthPct");

void CDAC_Modifier_Hobgen_AirStrike_DoT::OnIntervalThink()
{
    float flDamage = static_cast<float>(m_nMaxHealthPct) *
                     static_cast<float>(GetModifierParent(this)->GetMaxHealth()) *
                     (gpGlobals->m_flTickInterval * 0.01f);
    FUN_2b65f0(GetModifierCaster(this), GetModifierParent(this), GetModifierAbility(this),
               flDamage, DAMAGE_TYPE_MAGICAL, 0, 0);
}

// ---- 7. server.dll:0x2f6eb0 (444 B) ----
class CDAC_Modifier_DeathProphet_Exorcism : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // src: server.dll:0x2f6eb0 (444 B)

    CUtlVector<CHandle<CBaseEntity>> m_vecSpirits; // +0x840 guess: name (freed in dtor 0x377a60)
    int32_t m_nSpiritsSpawned;                     // +0x858 guess: name
    float m_flNextSpawnTime;                       // +0x85c guess: name
    int32_t m_nTotalDamageDealt;                   // +0x860 guess: name
    int32_t m_nHealingAccumulated;                 // +0x864 guess: name
    int32_t m_nRadius;         // +0x868 str "radius"
    int32_t m_nMaxRadius;      // +0x86c str "max_radius"
    int32_t m_nNumber;         // +0x870 str "number"
    int32_t m_nHealPercent;    // +0x874 str "heal_percent"
    int32_t m_nSpeed;          // +0x878 str "speed"
    int32_t m_nDamage;         // +0x87c str "damage"
    int32_t m_nHitTargetRadius; // +0x880 str "hit_target_radius"
    float m_flPullAmount;      // +0x884 str "pull_amount"
    float m_flSpiritDuration;  // +0x888 str "spirit_duration"
    float m_flSpawnRate;       // +0x88c str "spawn_rate"
    int32_t m_nSpiritUnitID;   // +0x890 str "spirit_unit_id"
};
static_assert(offsetof(CDAC_Modifier_DeathProphet_Exorcism, m_nRadius) == 0x868, "m_nRadius");
static_assert(offsetof(CDAC_Modifier_DeathProphet_Exorcism, m_nSpiritUnitID) == 0x890, "m_nSpiritUnitID");

void CDAC_Modifier_DeathProphet_Exorcism::OnCreated(KeyValues* pKV)
{
    m_nRadius = pKV->GetInt("radius", 0);
    m_nMaxRadius = pKV->GetInt("max_radius", 0);
    m_nNumber = pKV->GetInt("number", 0);
    m_nHealPercent = pKV->GetInt("heal_percent", 0);
    m_nSpeed = pKV->GetInt("speed", 0);
    m_nDamage = pKV->GetInt("damage", 0);
    m_nHitTargetRadius = pKV->GetInt("hit_target_radius", 0);
    m_flSpiritDuration = pKV->GetFloat("spirit_duration", 0.0f);
    m_flSpawnRate = pKV->GetFloat("spawn_rate", 0.0f);
    m_flPullAmount = pKV->GetFloat("pull_amount", 0.0f);
    m_nSpiritUnitID = pKV->GetInt("spirit_unit_id", 0);
    DACGameRules()->EmitSoundOnUnit(GetModifierCaster(this), true, "Hero_DeathProphet.Exorcism.Cast", nullptr, false);
    m_flThinkInterval = 0.0f;
    m_flThinkTimeAccumulator = 0.0f;
    OnIntervalThink();
}
