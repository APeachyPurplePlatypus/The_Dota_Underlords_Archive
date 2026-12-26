// src: RTTI CDAC_Modifier_EmberSpirit_SleightOfFist_Caster (server.dll:0x162450, 302 B);
//      RTTI CDAC_Ability / CDAC_Ability_EmberSpirit_SleightOfFist (dynamic_cast targets).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w185_dac_entity_lookup_read.h"

class CDAC_Ability_EmberSpirit_SleightOfFist : public CDAC_Ability {
public:
    void FUN_160910(); // server.dll:0x160910 (non-virtual)
};

class CDAC_Modifier_EmberSpirit_SleightOfFist_Caster : public CDAC_Modifier {
public:
    void FUN_162450(); // tail-calls the ability when its modifier hook fires
};

// Forwards to the Sleight of Fist ability that owns this caster modifier.
void CDAC_Modifier_EmberSpirit_SleightOfFist_Caster::FUN_162450()
{
    if (LookupModifierAbility(this))
    {
        CDAC_Ability_EmberSpirit_SleightOfFist* pAbility = dynamic_cast<CDAC_Ability_EmberSpirit_SleightOfFist*>(LookupModifierAbility(this));
        if (pAbility)
            pAbility->FUN_160910();
    }
}
