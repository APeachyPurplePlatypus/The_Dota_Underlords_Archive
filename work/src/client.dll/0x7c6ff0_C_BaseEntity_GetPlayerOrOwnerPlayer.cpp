// src: RTTI C_BaseEntity (vtable slot 109, +0x368, inherited unchanged by C_PointHintUi, C_PointClientUIWorldPanel,
//      C_BaseClientUIEntity and others; declared GetPlayerOrOwnerPlayer in client_entities.h),
//      schema C_BaseEntity m_hOwnerEntity (+0x3a8).
// The entity itself when it is a player, otherwise its owner entity when that is a player.
// Inline entity-handle lookup, client form (b): work/src/client.dll/include/w193_entity_lookup.h.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w193_entity_lookup.h"

C_BaseEntity* C_BaseEntity::GetPlayerOrOwnerPlayer()
{
    C_BasePlayer* pPlayer = ToBasePlayer(this);
    if (!pPlayer)
        pPlayer = ToBasePlayer(GameEntityFromHandle(m_hOwnerEntity));
    return pPlayer;
}
