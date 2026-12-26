// src: public Source SDK (Alien Swarm) game/shared/baseplayer_shared.cpp CBasePlayer::RemoveSplitScreenPlayer.
#include "source2/server_entities.h"
#include "source2/server_entity_handle_list.h"
#include "source2/entity_handle_parts.h"

// server.dll:0x7eef90 (352 B)
void CBasePlayer::RemoveSplitScreenPlayer(CBasePlayer* pOther) {
    CHandle<CBasePlayer> hOther;
    SetHandlePartsFromEntity(hOther, pOther);
    m_hSplitScreenPlayers.FindAndRemove(hOther);
}
