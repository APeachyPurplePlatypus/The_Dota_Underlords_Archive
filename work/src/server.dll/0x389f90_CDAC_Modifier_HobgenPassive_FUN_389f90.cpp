// src: RTTI CDAC_Modifier_HobgenPassive (base CDAC_Modifier; vtable server.dll:0xe08578);
//      str "tick_amount", "hype_per_unit_burning", "power_increment" (OnCreated FUN_38a7c0)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// src: FUN_298c50 (modifier manager lookup by modifier name, optional caster filter; as declared in the shared
//      server headers, e.g. Server_DACFindModifierByName)
CDAC_Modifier* FUN_298c50(CDAC_ModifierManager* pManager, const char* pszName, CDAC_NPC* pCaster);

class CDAC_Modifier_HobgenPassive : public CDAC_Modifier {
public:
    CModifierFunctionResult FUN_389f90(const CModifierParams& params);
};

// src: schema enum modifierfunction MODIFIER_PROPERTY_BEST_TARGET (+0x7c0); registered by FUN_389f50 (vtable slot 75);
//      str "modifier_hobgen_letsgocrazy"
CModifierFunctionResult CDAC_Modifier_HobgenPassive::FUN_389f90(const CModifierParams& params)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    if (!FUN_298c50(pParent->m_pModifierManager, "modifier_hobgen_letsgocrazy", nullptr))
        return 0.0f;
    return 10.0f;
}
