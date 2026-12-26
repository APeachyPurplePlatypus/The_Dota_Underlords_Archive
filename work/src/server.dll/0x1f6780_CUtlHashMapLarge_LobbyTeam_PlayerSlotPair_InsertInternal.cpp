// src: public tier1 utlhashmaplarge.h CUtlHashMapLarge<EDACLobbyTeam, PlayerSlotPair_t>::InsertInternal
//      (CDAC_GM_Duos::m_mapLobbyTeamToPlayerSlotPair at +0xf0; called from server.dll:0x1d7f50)
#include "source2/server_gamemodes.h"

extern template void CVarBitVecBase<int>::Resize(int, bool);
extern template void CUtlHashMapLarge<EDACLobbyTeam, PlayerSlotPair_t>::EnsureCapacity(int);
extern template void CUtlHashMapLarge<EDACLobbyTeam, PlayerSlotPair_t>::RehashNodesInBucket(int);

template int CUtlHashMapLarge<EDACLobbyTeam, PlayerSlotPair_t>::InsertInternal(
    const EDACLobbyTeam&, const PlayerSlotPair_t&, EUtlHashMapInsertMode);
