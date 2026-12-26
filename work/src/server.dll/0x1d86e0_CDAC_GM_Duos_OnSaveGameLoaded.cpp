// server.dll 0x1d86e0 (528 B, including chained ranges)
// src: str "CDAC_GM_Duos::OnSaveGameLoaded", assert records 0xccb750 and 0xccb788
#include "../../include/source2/server_dac_gamerules_w20.h"

#define DAC_GM_DUOS_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\dac\\gamemodes\\dac_gm_duos.cpp"

// src: guess - the partner map's two-argument Insert is out of line at server.dll:0x1f6cd0.
template<> int CUtlHashMapLarge<const CDACPlayerState*, const CDACPlayerState*>::Insert(
    const CDACPlayerState* const& key, const CDACPlayerState* const& insert);

class CGameMsgMgr {
public:
    // src: guess - server.dll:0x2a8d60 adds a slot to a group keyed by type and ID.
    void AddPlayerToGroup(PlayerSlot_t playerSlot, int type, int id);
};
CGameMsgMgr* GetGameMsgMgr(); // src: guess - message handler registry singleton at server.dll:0x2a88d0

void CDAC_GM_Duos::OnSaveGameLoaded()
{
    AssertAt(!m_mapLobbyTeamToPlayerStatePair.Count(), DAC_GM_DUOS_FILE, 186);
    for (int i = 0; i < m_mapLobbyTeamToPlayerSlotPair.MaxElement(); ++i) {
        if (!m_mapLobbyTeamToPlayerSlotPair.IsValidIndex(i))
            continue;

        const EDACLobbyTeam team = m_mapLobbyTeamToPlayerSlotPair.Key(i);
        const auto slots = m_mapLobbyTeamToPlayerSlotPair[i];
        PlayerStatePair_t playerStatePair(g_pDACGameRules->GetPlayerState(PlayerSlot_t{slots.m_unPlayerSlot1.m_Data}),
                                          g_pDACGameRules->GetPlayerState(PlayerSlot_t{slots.m_unPlayerSlot2.m_Data}));
        AssertAt(playerStatePair.first && playerStatePair.second, DAC_GM_DUOS_FILE, 197);

        m_mapLobbyTeamToPlayerStatePair.Insert(team, playerStatePair);
        m_mapPlayerStateToPartnerPlayerState.Insert(playerStatePair.first, playerStatePair.second);
        m_mapPlayerStateToPartnerPlayerState.Insert(playerStatePair.second, playerStatePair.first);
        GetGameMsgMgr()->AddPlayerToGroup(playerStatePair.first->m_unPlayerSlot, 1, playerStatePair.second->m_unPlayerSlot.m_Data);
        GetGameMsgMgr()->AddPlayerToGroup(playerStatePair.second->m_unPlayerSlot, 1, playerStatePair.first->m_unPlayerSlot.m_Data);
    }
}
