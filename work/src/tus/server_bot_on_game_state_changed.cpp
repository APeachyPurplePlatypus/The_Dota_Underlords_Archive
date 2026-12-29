// src: RTTI (.?AVCDAC_PB_Bot2@@ vtable slot 7, server.dll:0x2e0ea0, 646 B)
//      str ("GoodRNG", "BadRNG", "LoseStreak", "WinStreak", "BadRound", "GoodGameMad")
//      imp (vstdlib.dll!RandomFloat)
// src: guess - handle game state / round phase transitions and bot chat reactions
// One-member /GL link: the object build stores m_bSentGG before loading g_pDACGameRules, shipped after it.
// Area: game | Canonical recipe: 14.29.30148 --profile valve /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast

#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_dac_pb_bot2.h"

extern "C" {
__declspec(dllimport) float RandomFloat(float flMinVal, float flMaxVal); // src: imp:vstdlib.dll!RandomFloat
}

// server.dll:0x2e0ea0 (646 B)
void CDAC_PB_Bot2::OnGameStateChanged(int eGameState, int eRoundPhase, int nRoundNumber) {
    CDACPlayerState* pPlayerState = g_pDACGameRules->GetPlayerState(PlayerSlot_t{ m_unPlayerSlot });
    bool bAllowChat = RandomFloat(0.0f, 1.0f) < 0.125f;

    if (eGameState == 1) {
        if (eRoundPhase == 0) {
            if (m_nRoundNumber != nRoundNumber) {
                m_nRoundNumber = nRoundNumber;
                m_nUnitsBoughtThisRound = 0;
                m_nUnitsCombinedThisRound = 0;
                m_bSentDuosRequest = false;
            }
            m_bNeedsReposition = false;
            do {
                m_bNeedsUnitRemap = true;
            } while (DoRoundActions());

            if (pPlayerState->m_pHealth->m_nHealth > 0) {
                bool bSentGoodRNG = false;
                if (m_nUnitsBoughtThisRound > 0) {
                    m_nRoundsSinceBoughtUnit = 0;
                    if (m_nUnitsBoughtThisRound > 1) {
                        bSentGoodRNG = true;
                        if (bAllowChat) {
                            g_pDACGameRules->SendBotChatLine(m_unPlayerSlot, "GoodRNG");
                        }
                    }
                } else {
                    ++m_nRoundsSinceBoughtUnit;
                    if (m_nRoundsSinceBoughtUnit > 2 && bAllowChat) {
                        g_pDACGameRules->SendBotChatLine(m_unPlayerSlot, "BadRNG");
                    }
                }

                if (m_nUnitsCombinedThisRound > 0 && !bSentGoodRNG && bAllowChat) {
                    g_pDACGameRules->SendBotChatLine(m_unPlayerSlot, "GoodRNG");
                }
            }
        } else if (eRoundPhase == 3) {
            if (pPlayerState->m_pHealth->m_nHealth > 0) {
                if (pPlayerState->m_pWinsLosses->m_nLossStreak > 3) {
                    if (bAllowChat) {
                        g_pDACGameRules->SendBotChatLine(m_unPlayerSlot, "LoseStreak");
                    }
                } else if (pPlayerState->m_pWinsLosses->m_nWinStreak > 3) {
                    if (bAllowChat) {
                        g_pDACGameRules->SendBotChatLine(m_unPlayerSlot, "WinStreak");
                    }
                }

                int nHealthLost = m_nLastHealth - pPlayerState->m_pHealth->m_nHealth;
                if (nHealthLost > pPlayerState->m_pLevel->m_nLevel * 2
                    && g_pDACGameRules->m_pGameMode->GetGameMode() != 2
                    && g_pDACGameRules->m_pGameMode->GetGameMode() != 8
                    && bAllowChat) {
                    g_pDACGameRules->SendBotChatLine(m_unPlayerSlot, "BadRound");
                }
            }
            m_nLastHealth = pPlayerState->m_pHealth->m_nHealth;
        }
    }

    if (!m_bSentGG && pPlayerState->m_pHealth->m_nHealth <= 0) {
        m_bSentGG = true;
        g_pDACGameRules->SendBotChatLine(m_unPlayerSlot, "GoodGameMad");
    }
}
