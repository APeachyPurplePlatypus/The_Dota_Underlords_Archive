// src: RTTI CDAC_Modifier_SandKing_CausticFinale_Self (base CDAC_Modifier; vtable server.dll:0xcb0530);
//      str "apply_duration" (OnCreated server.dll:0x1364e0);
//      str "Missing attack record is from CDAC_Modifier_SandKing_CausticFinale_Self!"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x1364c0, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_underlord_thinker.h"
#include "../../include/source2/server_dac_attack_records.h"

class CDAC_Modifier_SandKing_CausticFinale_Self : public CDAC_Modifier {
public:
    float m_flApplyDuration;                // +0x840 str "apply_duration"
    CUtlVector<int16_t> m_vecAttackRecords; // +0x848 guess: indices (CDAC_AttackRecord::m_iRecord) of the attacks that carry the orb
    CModifierFunctionResult OnAttack(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_SandKing_CausticFinale_Self, m_vecAttackRecords) == 0x848, "m_vecAttackRecords");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK (+0x560); registered by FUN_1364c0
// server.dll:0x136510 (820 B, 6 chunks)
CModifierFunctionResult CDAC_Modifier_SandKing_CausticFinale_Self::OnAttack(const CModifierParams& params)
{
    if (GetModifierParent(this) != EntityFromHandle(params.hattacker))
        return 0.0f;
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (!pAttacker || !pTarget)
        return 0.0f;
    if (pTarget->m_nUnitState64 & ((1LL << MODIFIER_STATE_INVULNERABLE) | (1LL << MODIFIER_STATE_MAGIC_IMMUNE)))
        return 0.0f;
    if (pAttacker->InSameTeam(pTarget))
        return 0.0f;
    if (FUN_2b1cd0(pAttacker))
        return 0.0f;
    if (HasModifierState(pAttacker, MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (pTarget->m_pModifierManager->FindModifierByName("modifier_sand_king_caustic_finale_orb", nullptr))
        return 0.0f;
    CDAC_AttackRecord* pRecord = nullptr;
    int iRecord = params.iRecord;
    if (iRecord != 0)
        pRecord = g_DACAttackRecordManager.GetRecordByIndex(iRecord);
    if (pRecord)
        m_vecAttackRecords.AddToTail(pRecord->m_iRecord);
    else
        Warning("Missing attack record is from CDAC_Modifier_SandKing_CausticFinale_Self!\n");
    return 0.0f;
}
