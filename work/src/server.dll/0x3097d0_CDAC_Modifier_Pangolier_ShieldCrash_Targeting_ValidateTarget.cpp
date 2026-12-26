// src: RTTI CDAC_Modifier_Pangolier_ShieldCrash_Targeting (base CDAC_Modifier; vtable server.dll:0xdc3460)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x3097b0, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_modifier_pangolier_targeting.h"

// src: schema enum modifierfunction MODIFIER_EVENT_ON_VALIDATE_TARGET_REPORT_INVALID (+0x7d0); registered by FUN_3097b0
CModifierFunctionResult CDAC_Modifier_Pangolier_ShieldCrash_Targeting::FUN_3097d0(const CModifierParams& params)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hTarget));
    if (!GetModifierParent(this)->CanAttackTarget(pTarget, false))
        return 0.0f;
    // The candidate is converted with a conditional expression here (shipped keeps the entity in one register and
    // clears it on the m_bIsDACNPC test; the two-return ToDACNPC helper selects with cmov instead).
    CBaseEntity* pCandidate = EntityFromHandle(params.htarget);
    CDAC_NPC* pCandidateUnit = (pCandidate && pCandidate->m_bIsDACNPC) ? static_cast<CDAC_NPC*>(pCandidate) : nullptr;
    if (pTarget != pCandidateUnit)
        return 1.0f;
    return 0.0f;
}
