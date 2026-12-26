// src: RTTI (.?AVCBasePlayer@@ in server.dll);
//      server_entities.h (CBasePlayer::m_TonemapControllers @ +0xca8, TonemapControllerEntry_t).
//      server.dll:0x8e71b0 (397 B, 3 CHAININFO chunks): adds or bumps a CTonemapController2 entry on CBasePlayer.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"

// src: guess - CBasePlayer::OnEnterTonemapTrigger / AddTonemapController (server.dll:0x8e71b0, 397 B)
void Server_PlayerAddTonemapController(CBasePlayer* pPlayer, CTonemapController2* pController) {
    CBasePlayer::TonemapControllerEntry_t entry;
    entry.m_pController = pController;
    entry.m_nCount = 0;
    for (int i = 0; i < pPlayer->m_TonemapControllers.Count(); ++i) {
        if (pPlayer->m_TonemapControllers[i].m_pController == pController) {
            entry.m_nCount = pPlayer->m_TonemapControllers[i].m_nCount;
            pPlayer->m_TonemapControllers.Remove(i);
            break;
        }
    }
    entry.m_nCount++;
    pPlayer->m_TonemapControllers.AddToTail(entry);
}
