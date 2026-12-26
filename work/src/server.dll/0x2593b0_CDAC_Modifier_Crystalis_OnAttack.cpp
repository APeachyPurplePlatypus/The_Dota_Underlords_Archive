// src: RTTI CDAC_Modifier_Crystalis (base CDAC_Modifier; vtable server.dll:0xd60978);
//      str "attack_damage", "bonus_damage_chance", "bonus_damage_multiplier", "offensive_bonus_damage_multiplier",
//      "support_bonus_damage" (OnCreated FUN_259090, OnRefresh FUN_259130)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x2591d0); class members as in
// work/src/server.dll/0x259220_CDAC_Modifier_Crystalis.cpp.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_attack_records.h"

class CDAC_Modifier_Crystalis : public CDAC_Modifier {
public:
    int32_t m_nAttackDamage;               // +0x840 str "attack_damage"
    int32_t m_nBonusDamageChance;          // +0x844 str "bonus_damage_chance"
    int32_t m_nBonusDamageMultiplier;      // +0x848 str "bonus_damage_multiplier"
    int32_t m_nOffensiveBonusDamageMultiplier; // +0x84c str "offensive_bonus_damage_multiplier"
    int32_t m_nSupportBonusDamage;         // +0x850 str "support_bonus_damage"
    bool m_bBonusDamageProcced;            // +0x854 guess: set by the attack handler (FUN_2593b0 chain) when the bonus-damage roll succeeds, consumed by the evasion handler
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);
    CModifierFunctionResult GetModifierEvasion_Constant(const CModifierParams& params);
    CModifierFunctionResult FUN_2592e0(const CModifierParams& params);
    CModifierFunctionResult OnAttack(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Crystalis, m_nAttackDamage) == 0x840, "m_nAttackDamage");
static_assert(offsetof(CDAC_Modifier_Crystalis, m_nSupportBonusDamage) == 0x850, "m_nSupportBonusDamage");
static_assert(offsetof(CDAC_Modifier_Crystalis, m_bBonusDamageProcced) == 0x854, "m_bBonusDamageProcced");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK (+0x560); registered by FUN_2591d0
// server.dll:0x2593b0 (617 B)
CModifierFunctionResult CDAC_Modifier_Crystalis::OnAttack(const CModifierParams& params)
{
    if (GetModifierParent(this) != ToDACNPC(EntityFromHandle(params.hattacker)))
        return 0.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (!HasSupportGem())
        return 0.0f;
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pAttacker || !pTarget)
        return 0.0f;
    int iRecord = params.iRecord;
    if (iRecord == 0)
        return 0.0f;
    CDAC_AttackRecord* pRecord = g_DACAttackRecordManager.GetRecordByIndex(iRecord);
    if (pRecord)
        pRecord->m_iFailType = DAC_ATTACK_RECORD_CANNOT_FAIL;
    return 0.0f;
}
