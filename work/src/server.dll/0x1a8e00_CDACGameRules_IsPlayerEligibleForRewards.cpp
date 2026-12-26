// src: CDACGameMode::GetGameModeForceRewards (slot 25); CSODACLobby::match_mode, CSODACServerStaticLobby::bot_difficulty;
//      CDACPlayerState schema members m_bHumanPlayer, m_bPlayerAbandoned, m_nPartyIndex
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "include/dac_server_lobby.h"

// guess: name; the method is a member of CDACGameRules
class CDACGameRulesRewards : public CDACGameRules {
public:
    bool IsPlayerEligibleForRewards(const CDACPlayerState* pPlayer);
};

const int FULL_LOBBY_PLAYERS = 8; // guess: name

// server.dll:0x1a8e00 (289 B). guess: name. No rewards once two members of the player's party
// have abandoned; private lobbies need eight humans or the hardest bots.
bool CDACGameRulesRewards::IsPlayerEligibleForRewards(const CDACPlayerState* pPlayer)
{
    if (m_pGameMode->GetGameModeForceRewards())
        return true;

    if (pPlayer->m_bHumanPlayer && g_pServerLobby) {
        const CDACLobby* pLobby = g_pServerLobby->m_pLobby;
        const CDACStaticLobby* pStaticLobby = g_pServerLobby->m_pStaticLobby;
        if (pLobby && pStaticLobby && !pPlayer->m_bPlayerAbandoned) {
            int nHumanPlayers = 0;
            int nAbandonedPartyMembers = 0;
            for (const CDACPlayerState* pOther : m_vecPlayerStates) {
                if (pOther->m_bHumanPlayer)
                    nHumanPlayers++;
                if (pOther->m_bPlayerAbandoned && pOther->m_nPartyIndex == pPlayer->m_nPartyIndex && pPlayer->m_nPartyIndex != 0)
                    nAbandonedPartyMembers++;
            }
            if (nAbandonedPartyMembers <= 1) {
                if (pLobby->Obj().match_mode() == k_EDACMatchMode_PrivateLobby) {
                    EDACBotDifficulty eDifficulty = pStaticLobby->Obj().bot_difficulty();
                    bool bHardestBots = eDifficulty == k_EDACBotDifficulty_Nightmare || eDifficulty == k_EDACBotDifficulty_MommaEeb;
                    if (nHumanPlayers >= FULL_LOBBY_PLAYERS || bHardestBots)
                        return true;
                } else if (pLobby->Obj().match_mode() == k_EDACMatchMode_Casual || pLobby->Obj().match_mode() == k_EDACMatchMode_Ranked) {
                    return true;
                }
            }
        }
    }
    return false;
}
