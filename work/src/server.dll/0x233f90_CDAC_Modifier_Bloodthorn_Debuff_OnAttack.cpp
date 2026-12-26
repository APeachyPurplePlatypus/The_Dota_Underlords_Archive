// src: RTTI CDAC_Modifier_Bloodthorn_Debuff (base CDAC_Modifier; vtable server.dll:0xd4c5f0);
//      str "target_crit_multiplier" (OnCreated server.dll:0x233db0)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x233f40, vtable slot 75). The same
// code serves CDAC_Modifier_BloodthornOld_Debuff (folded; vtable server.dll:0xd5a260, registered by FUN_24cd50).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_attack_records.h"

class CDAC_Modifier_Bloodthorn_Debuff : public CDAC_Modifier {
public:
    float m_flTargetCritMultiplier;        // +0x840 str "target_crit_multiplier"
    CUtlVector<int16_t> m_vecAttackRecords; // +0x848 guess: indices (CDAC_AttackRecord::m_iRecord) of the attacks made unmissable against the parent;
                                            //        the ON_ATTACK_RECORD_DESTROY handler FUN_234270 removes them again
    CModifierFunctionResult OnAttack(const CModifierParams& params);
    CModifierFunctionResult OnAttackRecordDestroy(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Bloodthorn_Debuff, m_vecAttackRecords) == 0x848, "m_vecAttackRecords");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK (+0x560); registered by FUN_233f40
// server.dll:0x233f90 (734 B, 7 chunks)
CModifierFunctionResult CDAC_Modifier_Bloodthorn_Debuff::OnAttack(const CModifierParams& params)
{
    if (GetModifierParent(this) != ToDACNPC(EntityFromHandle(params.htarget)))
        return 0.0f;
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pAttacker || !pTarget)
        return 0.0f;
    int iRecord = params.iRecord;
    if (iRecord == 0)
        return 0.0f;
    CDAC_AttackRecord* pRecord = g_DACAttackRecordManager.GetRecordByIndex(iRecord);
    if (pRecord) {
        pRecord->m_iFailType = DAC_ATTACK_RECORD_CANNOT_FAIL;
        m_vecAttackRecords.AddToTail(pRecord->m_iRecord);
    }
    return 0.0f;
}

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_RECORD_DESTROY (+0x760); registered by FUN_233f40
// server.dll:0x234270 (314 B)
CModifierFunctionResult CDAC_Modifier_Bloodthorn_Debuff::OnAttackRecordDestroy(const CModifierParams& params)
{
    if (GetModifierParent(this) == ToDACNPC(EntityFromHandle(params.htarget)))
        m_vecAttackRecords.FindAndFastRemove(params.iRecord);
    return 0.0f;
}
