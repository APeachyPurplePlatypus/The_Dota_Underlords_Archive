// src: RTTI .?AVCDAC_UI_Hud@@ (constructor client.dll:0x14e700 registers the handler); str "DACUpdateLocalPlayerTeamMemberData"
#define CLIENT_DLL
#include "source2/dac_client_player_lookup.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_ui_underlord_status.h"
#include "source2/client_dac_partner_state.h"

class CGameRules;
extern CGameRules* g_pGameRules;       // src: client.dll:0x118eac0
extern PlayerSlot_t g_LocalPlayerSlot; // src: client.dll:0x115a7d9

// client.dll:0x159a40; event "DACUpdateLocalPlayerTeamMemberData"
bool CDAC_UI_Hud::OnUpdateLocalPlayerTeamMemberData() {
    if (!m_pPlayerStateContainer || !g_pGameRules)
        return true;

    PlayerSlot_t selected = g_LocalPlayerSlot;
    if (!selected.m_nSlot) {
        selected = GetLocalPlayerSlot();
        if (!selected.m_nSlot)
            selected.m_nSlot = 1;
    }
    const CMsgPublicPlayerState* pPlayerState = FindPublicPlayerState(selected);
    if (!pPlayerState)
        return true;

    if (g_DACClientSimulation.m_nGameMode == k_EDACGameMode_Duos) {
        const CMsgPublicPlayerState* pPartnerState = g_DACClientSimulation.FindPartnerState(pPlayerState);
        m_pDuosBuddyPlayerProfile->Update(pPartnerState);
    }
    return true;
}
