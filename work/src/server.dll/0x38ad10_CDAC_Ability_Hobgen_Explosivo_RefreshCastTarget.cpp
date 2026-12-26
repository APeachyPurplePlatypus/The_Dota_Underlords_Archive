// src: called by CDAC_Ability_Hobgen_Explosivo::ActivateAbility (server.dll:0x38ae8e); schema CDAC_Ability::m_hCastTarget
//      (+0x508); CDAC_Ability vtable slots 218 FindBestTarget and 219 CanCastOnTarget
#include "include/dac_modifier_events.h"
#include "../../include/source2/entity_handle_parts.h"
#include "../../include/source2/server_abilities.h"

// server.dll:0x38ad10 (217 B)
void CDAC_Ability_Hobgen_Explosivo::RefreshCastTarget()
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    if (!pTarget)
        return;
    if (CanCastOnTarget(pTarget))
        return;
    CBaseEntity* pBestTarget = static_cast<CBaseEntity*>(FindBestTarget());
    SetHandlePartsFromEntity(m_hCastTarget, pBestTarget);
}
