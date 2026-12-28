// src: RTTI CDAC_Modifier_WildRumpus; str "keywordBuff" (OnCreated server.dll:0x34fc70); schema CDAC_NPC::m_nUnitState64
#include "include/dac_modifier_events.h"
#include "source2/server_dac_modifier_wild_rumpus.h"

// server.dll:0x34fce0 (394 B)
bool CDAC_Modifier_WildRumpus::FUN_34fce0()
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return false;
    CDAC_NPC* pParent = GetModifierParent(this);
    const bool bHasKeyword = pParent->GetKeywords().HasElement(static_cast<EUnitKeyword>(m_nKeywordBuff));
    if (bHasKeyword && GetStackCount() != 0)
        return true;
    return false;
}
