// src: mac552 __PRETTY_FUNCTION__ "PlayerSlotPair_t CDAC_GM_Duos::GetPlayerSlotsForLobbyTeam(EDACLobbyTeam) const";
//      str "CDAC_GM_Duos::GetPlayerSlotsForLobbyTeam", "iMap != m_mapLobbyTeamToPlayerSlotPair.InvalidIndex()"
//      (assert site server.dll:0xccb6e0: dac_gm_duos.cpp line 234).
// server.dll:0x1d8960 (327 B). Area game.
#include "../../include/source2/server_gamemodes.h"

#define DAC_GM_DUOS_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\dac\\gamemodes\\dac_gm_duos.cpp" // src: assert site record server.dll:0xccb6e0

PlayerSlotPair_t CDAC_GM_Duos::GetPlayerSlotsForLobbyTeam(EDACLobbyTeam eLobbyTeam) const
{
    int iMap = m_mapLobbyTeamToPlayerSlotPair.Find(eLobbyTeam);
    AssertAt(iMap != m_mapLobbyTeamToPlayerSlotPair.InvalidIndex(), DAC_GM_DUOS_FILE, 234);
    return m_mapLobbyTeamToPlayerSlotPair[iMap];
}
