// src: public tier1 utlhashmaplarge.h CUtlHashMapLarge<PlayerSlot_t, EDACLobbyTeam>::InsertInternal
//      (CDAC_GM_Duos::m_mapPlayerSlotToLobbyTeam at +0x148)
#include "source2/server_gamemodes.h"

extern template void CVarBitVecBase<int>::Resize(int, bool);
extern template void CUtlHashMapLarge<PlayerSlot_t, EDACLobbyTeam>::EnsureCapacity(int);
extern template void CUtlHashMapLarge<PlayerSlot_t, EDACLobbyTeam>::RehashNodesInBucket(int);

template int CUtlHashMapLarge<PlayerSlot_t, EDACLobbyTeam>::InsertInternal(
    const PlayerSlot_t&, const EDACLobbyTeam&, EUtlHashMapInsertMode);
