// src: RTTI CDAC_Modifier_Synergy_DemonHunter (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdcc808);
//      str "Missing attack record is from CDAC_Modifier_Synergy_DemonHunter!"; class declared in
// work/include/source2/server_dac_modifier_dtors.h.
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x339700, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_modifier_dtors.h"
#include "../../include/source2/server_dac_attack_records.h"

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_RECORD (+0x550); registered by FUN_339700
// server.dll:0x339d60 (761 B, 3 chunks)
CModifierFunctionResult CDAC_Modifier_Synergy_DemonHunter::OnAttackRecord(const CModifierParams& params)
{
    CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(params.hattacker));
    if (pUnit && pUnit == GetModifierParent(this)) {
        m_bCritAttack = false;
        CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
        CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
        if (!pAttacker || !pTarget)
            return 0.0f;
        if (pTarget->GetKeywords().HasElement(EUnitKeyword_Demon)) {
            CDAC_AttackRecord* pRecord = nullptr;
            int iRecord = params.iRecord;
            if (iRecord != 0)
                pRecord = g_DACAttackRecordManager.GetRecordByIndex(iRecord);
            if (pRecord)
                pRecord->m_bNeverMiss = true;
            else
                Warning("Missing attack record is from CDAC_Modifier_Synergy_DemonHunter!\n");
            m_bCritAttack = true;
        }
    }
    return 1.0f;
}
