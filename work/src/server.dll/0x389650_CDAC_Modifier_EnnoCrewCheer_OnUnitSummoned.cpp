// src: RTTI CDAC_Modifier_EnnoCrewCheer (base CDAC_Modifier; vtable server.dll:0xe02770); str "modifier_enno_crew_cheer"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x389640, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"

class CDAC_Modifier_EnnoCrewCheer : public CDAC_Modifier {
public:
    CModifierFunctionResult OnUnitSummoned(const CModifierParams& params);
};

// src: schema enum modifierfunction MODIFIER_EVENT_ON_UNIT_SUMMONED (+0x7a0); registered by FUN_389640
// server.dll:0x389650 (708 B, 3 chunks)
CModifierFunctionResult CDAC_Modifier_EnnoCrewCheer::OnUnitSummoned(const CModifierParams& params)
{
    CDAC_NPC* pSummoned = ToDACNPC(EntityFromHandle(params.htarget));
    CDAC_NPC* pSummoner = ToDACNPC(EntityFromHandle(params.hunit));
    if (pSummoned && pSummoner == GetModifierParent(this)) {
        KeyValues kv("modifier_enno_crew_cheer");
        pSummoned->AddNewModifier(GetModifierCaster(this), GetModifierAbility(this), "modifier_enno_crew_cheer", &kv, false);
    }
    return 0.0f;
}
