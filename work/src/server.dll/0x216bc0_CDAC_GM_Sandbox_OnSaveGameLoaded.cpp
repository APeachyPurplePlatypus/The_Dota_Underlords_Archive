// server.dll 0x216bc0 (243 B)
// src: str "CDAC_GM_Sandbox::OnSaveGameLoaded", "m_pHumanPlayer", "m_pEnemyPlayer"; RTTI .?AVCDAC_GM_Sandbox@@ (slot 30).
#include "../../include/source2/server_dac_gamerules_w20.h"

void CDAC_GM_Sandbox::OnSaveGameLoaded()
{
    m_pHumanPlayer = g_pDACGameRules->GetPlayerState(PlayerSlot_t{m_unHumanPlayerSlot});
    DAC_GM_ASSERT(m_pHumanPlayer, "CDAC_GM_Sandbox::OnSaveGameLoaded");
    m_pEnemyPlayer = g_pDACGameRules->GetPlayerState(PlayerSlot_t{m_unEnemyPlayerSlot});
    DAC_GM_ASSERT(m_pEnemyPlayer, "CDAC_GM_Sandbox::OnSaveGameLoaded");
}
