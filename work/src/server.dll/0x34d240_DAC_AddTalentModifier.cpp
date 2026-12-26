// FUN_34d240 (server.dll:0x34d240, 414 B in 3 chunks; caller 0x355980 x3): adds the modifier a talent names in its
// KeyValues ("modifier_name") to pTarget, with the talent's KeyValues merged into the modifier's creation keys.
// src: str "modifier_name"; CDAC_Talent::m_pTalentKV (+0x58); CDAC_NPC::AddNewModifier inline wrapper (0x2b3190)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_talent.h"
#include "../../include/source2/tier1/utlstring.h"
#include "../../include/source2/dac_npc_modifiers.h"

// guess: name. FUN_34d240
CDAC_Modifier* DAC_AddTalentModifier(const char* pszTalentName, CDAC_NPC* pCaster, CDAC_NPC* pTarget, CDAC_Ability* pAbility)
{
    CDAC_Talent* pTalent = FUN_2bfec0(pCaster, pszTalentName);
    if (!pTalent)
        return nullptr;
    CUtlString strModifierName(pTalent->m_pTalentKV->GetString("modifier_name", ""));
    if (strModifierName.IsEmpty())
        return nullptr;
    KeyValues kv(strModifierName);
    kv.MergeFrom(pTalent->m_pTalentKV, KeyValues::MERGE_KV_OP_4);
    return pTarget->AddNewModifier(pCaster, pAbility, strModifierName, &kv, false);
}
