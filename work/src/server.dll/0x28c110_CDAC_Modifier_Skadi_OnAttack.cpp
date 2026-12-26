// src: RTTI CDAC_Modifier_Skadi (base CDAC_Modifier; vtable server.dll:0xd9ece8);
//      str "bonus_health", "cold_duration_melee", "cold_duration_ranged", "cold_movement_speed", "cold_attack_speed",
//      "offensive_attack_speed_steal", "defensive_cold_attack_speed_bonus", "support_attacks_to_disarm",
//      "support_disarm_duration" (OnCreated server.dll:0x28be00); str "Missing attack record is from CDAC_Modifier_Skadi!"
// Modifier-function handlers of the class (registered by DeclareFunctions server.dll:0x28c000, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_attack_records.h"

class CDAC_Modifier_Skadi : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttack(const CModifierParams& params);

    int32_t m_nBonusHealth;                    // +0x840 str "bonus_health"
    float m_flColdDurationMelee;               // +0x844 str "cold_duration_melee"
    float m_flColdDurationRanged;              // +0x848 str "cold_duration_ranged"
    int32_t m_nColdMovementSpeed;              // +0x84c str "cold_movement_speed"
    int32_t m_nColdAttackSpeed;                // +0x850 str "cold_attack_speed"
    int32_t m_nOffensiveAttackSpeedSteal;      // +0x854 str "offensive_attack_speed_steal"
    int32_t m_nDefensiveColdAttackSpeedBonus;  // +0x858 str "defensive_cold_attack_speed_bonus"
    int32_t m_nSupportAttacksToDisarm;         // +0x85c str "support_attacks_to_disarm"
    int32_t m_nSupportDisarmDuration;          // +0x860 str "support_disarm_duration"
    int32_t m_nLastTargetEntIndex;             // +0x864 guess: compared with the target's m_nEntIndex by ON_ATTACK_LANDED (server.dll:0x28c879)
    int32_t m_nAttacksOnTarget;                // +0x868 guess: consecutive attacks on that target, compared with support_attacks_to_disarm
    CUtlVector<int16_t> m_vecAttackRecords;    // +0x870 guess: indices (CDAC_AttackRecord::m_iRecord) of the parent's attacks in flight
};
static_assert(offsetof(CDAC_Modifier_Skadi, m_nSupportDisarmDuration) == 0x860, "m_nSupportDisarmDuration");
static_assert(offsetof(CDAC_Modifier_Skadi, m_vecAttackRecords) == 0x870, "m_vecAttackRecords");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK (+0x560); registered by FUN_28c000
// server.dll:0x28c110 (814 B, 5 chunks)
CModifierFunctionResult CDAC_Modifier_Skadi::OnAttack(const CModifierParams& params)
{
    if (GetModifierParent(this) != EntityFromHandle(params.hattacker))
        return 0.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (!pAttacker || !pTarget)
        return 0.0f;
    if (pTarget->m_iTeamNum == pAttacker->m_iTeamNum)
        return 0.0f;
    CDAC_AttackRecord* pRecord = nullptr;
    int iRecord = params.iRecord;
    if (iRecord != 0)
        pRecord = g_DACAttackRecordManager.GetRecordByIndex(iRecord);
    if (pRecord)
        m_vecAttackRecords.AddToTail(pRecord->m_iRecord);
    else
        Warning("Missing attack record is from CDAC_Modifier_Skadi!\n");
    return 0.0f;
}
