// src: RTTI CDAC_Modifier_MonkeyKingBar (base CDAC_Modifier; vtable server.dll:0xd8bef8)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x279d90, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_attack_records.h"

class CDAC_Modifier_MonkeyKingBar : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttack(const CModifierParams& params);
};

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK (+0x560); registered by FUN_279d90
// server.dll:0x279db0 (564 B)
CModifierFunctionResult CDAC_Modifier_MonkeyKingBar::OnAttack(const CModifierParams& params)
{
    if (GetModifierParent(this) != ToDACNPC(EntityFromHandle(params.hattacker)))
        return 0.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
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
