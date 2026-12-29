// src: RTTI .?AVCDAC_GM_TechPrototypeA@@ (CDACGameMode slot 27);
//      assert site records server.dll:0xd47f48..0xd47e30 ("dac_gm_tech_prototype_a.cpp",
//      "CDAC_GM_TechPrototypeA::StartNewGame"); ConVars "dac_tpa_initial_xp" (0x12736e8),
//      "dac_tpa_initial_gold" (0x1273778); RTTI .?AVCDAC_PB_Empty@@ (vtable 0xdf64f8).

#include "../../include/source2/server_gm_techprototypea.h"
#include "../../include/source2/server_dac_gamerules_w20.h"

#define DAC_GM_TECH_PROTOTYPE_A_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\dac\\gamemodes\\dac_gm_tech_prototype_a.cpp"

extern ConVar* g_pConVar_TPAInitialXP;   // src: server.dll:0x12736e8 ("dac_tpa_initial_xp")
extern ConVar* g_pConVar_TPAInitialGold; // src: server.dll:0x1273778 ("dac_tpa_initial_gold")

template <typename T>
static inline T ClampValue(T val, T minVal, T maxVal)
{
    if (val < minVal)
        return minVal;
    if (val > maxVal)
        return maxVal;
    return val;
}

// server.dll:0x21a5d0 (768 B)
bool CDAC_GM_TechPrototypeA::StartNewGame(const CUtlVector<CDACPlayerState*>& vecPlayerStates)
{
    AssertAt(vecPlayerStates.Count() == 1, DAC_GM_TECH_PROTOTYPE_A_FILE, 117);
    if (vecPlayerStates.Count() != 1)
        return false;

    m_pHumanPlayer = vecPlayerStates[0];
    AssertAt(m_pHumanPlayer && m_pHumanPlayer->IsHumanPlayer(), DAC_GM_TECH_PROTOTYPE_A_FILE, 123);
    if (!m_pHumanPlayer || !m_pHumanPlayer->IsHumanPlayer())
        return false;

    m_unHumanPlayerSlot = m_pHumanPlayer->m_unPlayerSlot.m_Data;
    AssertAt(m_unHumanPlayerSlot != INVALID_PLAYER_SLOT, DAC_GM_TECH_PROTOTYPE_A_FILE, 129);
    if (m_unHumanPlayerSlot == INVALID_PLAYER_SLOT.m_Data)
        return false;

    m_unEnemyPlayerSlot = g_pDACGameRules->GetNextAvailablePlayerSlot().m_Data;
    AssertAt(m_unEnemyPlayerSlot != INVALID_PLAYER_SLOT, DAC_GM_TECH_PROTOTYPE_A_FILE, 135);
    if (m_unEnemyPlayerSlot == INVALID_PLAYER_SLOT.m_Data)
        return false;

    m_pEnemyBot = new CDAC_PB_Empty();
    AssertAt(m_pEnemyBot, DAC_GM_TECH_PROTOTYPE_A_FILE, 141);
    if (!m_pEnemyBot)
        return false;

    m_pEnemyPlayer = g_pDACGameRules->CreatePlayerState(
        PlayerSlot_t{ m_unEnemyPlayerSlot }, static_cast<EDACLobbyTeam>(1), false, m_pEnemyBot);
    AssertAt(m_pEnemyPlayer, DAC_GM_TECH_PROTOTYPE_A_FILE, 147);
    if (!m_pEnemyPlayer)
        return false;

    CDACPlayerState* pHuman = m_pHumanPlayer;
    ++pHuman->m_nChangeNumber;
    pHuman->m_pLevel->AddExperience(g_pConVar_TPAInitialXP->m_nValue);

    int nGoldDelta = g_pConVar_TPAInitialGold->m_nValue;
    pHuman->m_nRoundGoldCounter += ClampValue(nGoldDelta, 0, 99 - pHuman->m_nGold);
    pHuman->m_nGold = ClampValue(pHuman->m_nGold + nGoldDelta, 0, 99);

    return true;
}
