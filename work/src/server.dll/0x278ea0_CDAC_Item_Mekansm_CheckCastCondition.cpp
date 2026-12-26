// src: RTTI CDAC_Item_Mekansm (base CDAC_Item; vtable server.dll:0xd915e0 slot 236); item key "health_trigger_percentage";
//      mac552 server 0x5241c0 (same body)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/h1_dac_modifier_helpers.h"
#include "../../include/source2/server_dac_ability_cast.h"
#include "../../include/source2/server_dac_item_mekansm.h"

// server.dll:0x278ea0 (243 B): castable once the holder's health percentage is below the trigger value.
bool CDAC_Item_Mekansm::CheckCastCondition()
{
    int nTriggerPct = GetLevelSpecialValue(m_vecHealthTriggerPercentage, m_iLevel);
    return GetHealthPercent(GetAbilityCaster(this)) < nTriggerPct;
}
