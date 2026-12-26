// src: RTTI CDAC_Modifier_SkadiOLD (base CDAC_Modifier; vtable server.dll:0xd52400);
//      str "bonus_health", "cold_duration_melee", "cold_duration_ranged", "cold_movement_speed", "cold_attack_speed"
//      (OnCreated server.dll:0x2403c0); str "Missing attack record is from CDAC_Modifier_SkadiOLD!"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x240500, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_attack_records.h"

class CDAC_Modifier_SkadiOLD : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttack(const CModifierParams& params);

    int32_t m_nBonusHealth;                 // +0x840 str "bonus_health"
    float m_flColdDurationMelee;            // +0x844 str "cold_duration_melee"
    float m_flColdDurationRanged;           // +0x848 str "cold_duration_ranged"
    int32_t m_nColdMovementSpeed;           // +0x84c str "cold_movement_speed"
    int32_t m_nColdAttackSpeed;             // +0x850 str "cold_attack_speed"
    CUtlVector<int16_t> m_vecAttackRecords; // +0x858 guess: indices (CDAC_AttackRecord::m_iRecord) of the parent's attacks in flight;
                                            //        the ON_ATTACK_RECORD_DESTROY handler FUN_240c90 removes them
};
static_assert(offsetof(CDAC_Modifier_SkadiOLD, m_vecAttackRecords) == 0x858, "m_vecAttackRecords");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK (+0x560); registered by FUN_240500
// server.dll:0x240540 (814 B, 5 chunks)
CModifierFunctionResult CDAC_Modifier_SkadiOLD::OnAttack(const CModifierParams& params)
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
        Warning("Missing attack record is from CDAC_Modifier_SkadiOLD!\n");
    return 0.0f;
}
