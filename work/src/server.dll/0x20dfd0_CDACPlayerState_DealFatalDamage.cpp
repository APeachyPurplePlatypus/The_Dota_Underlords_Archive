// src: str "CDACPlayerState::TakeDamage", "nDamageAmount >= 0";
//      guess - deals the player's current health as damage (called from CDACGameRules::SignoutPlayer at 0x1aa313)
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/server_gamemodes.h"

void DACPlayerState_DealFatalDamage(CDACPlayerState* pPlayer)
{
    pPlayer->TakeDamage(pPlayer->m_pHealth->m_nHealth, 0);
}
