// src: str "DoesGameMeetEndCriteria: true (...)" (log channel "DACGameRules", server.dll:0x12701ec)
#include "../../include/source2/server_dac_gamerules_w20.h"

extern int g_nDACGameRulesLogChannel; // src: server.dll:0x12701ec, registered as "DACGameRules" by 0x0151e0

const int MAX_ROUND_NUMBER = 100;           // guess: name
const int CONNECTION_STATUS_DISCONNECTED = 2; // guess: name

// guess: name
#define LOG_DAC_GAME_RULES(message)                                            \
    do {                                                                       \
        if (LoggingSystem_IsChannelEnabled(g_nDACGameRulesLogChannel, LS_WARNING)) \
            LoggingSystem_Log(g_nDACGameRulesLogChannel, LS_WARNING, message); \
    } while (0)

// guess: name
inline bool HasEveryPlayerFinished(const CUtlVector<CDACPlayerState*>& vecPlayerStates)
{
    for (const CDACPlayerState* pPlayer : vecPlayerStates) {
        if (pPlayer->m_nFinalPlace == 0)
            return false;
    }
    return true;
}

// server.dll:0x1ab520 (505 B)
bool CDACGameRules::DoesGameMeetEndCriteria()
{
    bool bEnd = false;
    if (HasEveryPlayerFinished(m_vecPlayerStates)) {
        LOG_DAC_GAME_RULES("DoesGameMeetEndCriteria: true (all players signed out)\n");
        bEnd = true;
    } else if (m_pGameMode->DoesGameMeetModeEndCriteria()) {
        LOG_DAC_GAME_RULES("DoesGameMeetEndCriteria: true (game mode criteria)\n");
        bEnd = true;
    }

    if (!m_bIsTestMode && m_nRoundNumber >= MAX_ROUND_NUMBER) {
        LOG_DAC_GAME_RULES("DoesGameMeetEndCriteria: true (maximum round number)\n");
        bEnd = true;
    }

    if (m_bEndWhenHumanPlayerDies) {
        bool bDisconnected = false;
        for (const CDACPlayerState* pPlayer : m_vecPlayerStates) {
            if (pPlayer->m_bHumanPlayer) {
                bDisconnected = pPlayer->m_eConnectionStatus == CONNECTION_STATUS_DISCONNECTED;
                if (pPlayer->m_pHealth->m_nHealth <= 0) {
                    LOG_DAC_GAME_RULES("DoesGameMeetEndCriteria: true (single human player dead)\n");
                    bEnd = true;
                }
                break;
            }
        }
        if (m_bIsTestMode && bDisconnected) {
            LOG_DAC_GAME_RULES("DoesGameMeetEndCriteria: true (local human player disconnected)\n");
            bEnd = true;
        }
    }
    return bEnd;
}
