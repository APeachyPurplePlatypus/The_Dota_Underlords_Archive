// src: strs "OnReturnToMainMenu", "CDAC_UI_Hud::OnReturnToMainMenu::Lobby"
#define SOURCE2_NO_GLOBAL_DELETE // the destructor of the job calls the sized operator delete (client.dll:0xacbeb0)
#include "../../include/source2/client_panorama_social_hud_handlers.h"
#include "../../include/source2/client_dac_gcsystem.h"
#include "../../include/source2/client_dac_network_client.h"
#include "../../include/source2/client_dac_play_controller.h"
#include "../../include/source2/gcsdk_job_lambda.h"

const int k_nDisconnectReasonUser = 1001; // guess: name

// client.dll:0x1557d0
bool CDAC_UI_Hud::OnReturnToMainMenu() {
    DACNetworkClient()->DisconnectFromServer(k_nDisconnectReasonUser, "OnReturnToMainMenu");
    DACLobbyID_t lobbyID = g_DACClientGCSystem.GetLobbyID();
    GCSDK::StartLambdaJobDelayed("CDAC_UI_Hud::OnReturnToMainMenu::Lobby", [lobbyID] {
        DACPlayController()->YieldingAbandonLobby(lobbyID);
    });
    DACPlayController()->m_nUnk44 = 1;
    return true;
}
