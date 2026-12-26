// src: RTTI CDOTA_Modifier_SandKing_CausticFinaleOrb (base CDAC_Modifier; vtable server.dll:0xcb0e00);
//      str "ability_level", "ability_name", "radius_cell", "damage_aoe", "damage_expired" (OnCreated FUN_136d20)
#include "include/dac_modifier_events.h"
#include "source2/server_dac_modifier_caustic_finale_orb.h"

// src: schema enum modifierfunction MODIFIER_EVENT_ON_DEATH (+0x5a0); registered by FUN_136ff0
//      (vtable slot 75)
CModifierFunctionResult CDOTA_Modifier_SandKing_CausticFinaleOrb::OnDeath(const CModifierParams& params)
{
    CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(params.hunit));
    if (ToDACNPC(EntityFromHandle(params.hattacker)) != nullptr && pUnit == GetModifierParent(this))
        OnIntervalThink();
    return 0.0f;
}
