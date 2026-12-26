// src: public Source SDK (Alien Swarm) game/shared/baseplayer_shared.cpp C_BasePlayer::RemoveSplitScreenPlayer;
//      client.dll:0x7b5730 (352 B, 3ch), client twin of server.dll:0x7eef90.
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#include "source2/client_entities.h"
#include "source2/server_entity_handle_list.h"
#include "source2/entity_handle_parts.h"

class C_BasePlayer_SplitScreenOps : public C_BasePlayer {
public:
    void RemoveSplitScreenPlayer(C_BasePlayer* pOther);
};

// client.dll:0x7b5730 (352 B, 3ch)
void C_BasePlayer_SplitScreenOps::RemoveSplitScreenPlayer(C_BasePlayer* pOther) {
    CHandle<C_BasePlayer> hOther;
    SetHandlePartsFromEntity(hOther, pOther);
    reinterpret_cast<CUtlVector<CHandle<C_BasePlayer>>&>(m_hSplitScreenPlayers).FindAndRemove(hOther);
}
