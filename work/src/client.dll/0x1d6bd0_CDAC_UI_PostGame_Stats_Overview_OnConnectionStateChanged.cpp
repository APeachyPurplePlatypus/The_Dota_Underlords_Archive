// src: str "ConnectedToGame" (client.dll:0x1d6bd0); RTTI .?AVCDAC_UI_PostGame_Stats_Overview@@ (registered in ctor 0x1d57a0)
// Reconstructed CDAC_UI_PostGame_Stats_Overview::OnConnectionStateChanged (client.dll:0x1d6bd0, 54 B).

#include "source2/client_net_stats.h"
#include "source2/panorama_panel2d.h"

bool CDAC_UI_PostGame_Stats_Overview_OnConnectionStateChanged(panorama::CPanel2D* pSelf) {
    CDACClientNetStats* pNet = GetDACClientNetStats();
    pSelf->m_pPanel->SetHasClass("ConnectedToGame", pNet->m_nConnectionState == k_nConnectionStateInGame);
    return true;
}
