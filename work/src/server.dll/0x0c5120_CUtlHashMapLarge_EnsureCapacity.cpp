// src: public tier1 utlhashmap.h EnsureCapacity, body in tier1/utlhashmaplarge.h. One body per node size; each address is
// named by a map that provably uses it (chain: insert function <- caller with the map).
#include "source2/server_gamemodes.h"

// server.dll:0xc5120 <- 0x374520 <- 0x32eb60 (CDACPlayerState +0x2a0, m_mapPlayerSlotToWinLossRecord)
template void CUtlHashMapLarge<PlayerSlot_t, DACWinLossRecord>::EnsureCapacity(int);
// server.dll:0x1f9540 <- 0x1f6cd0 <- CDAC_GM_Duos::OnSaveGameLoaded (+0x1a0, m_mapPlayerStateToPartnerPlayerState)
template void CUtlHashMapLarge<const CDACPlayerState*, const CDACPlayerState*>::EnsureCapacity(int);
// server.dll:0x1fbf10 <- 0x1f6780 <- 0x1d7f50 (CDAC_GM_Duos +0xf0, m_mapLobbyTeamToPlayerSlotPair)
template void CUtlHashMapLarge<EDACLobbyTeam, PlayerSlotPair_t>::EnsureCapacity(int);
