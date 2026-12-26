// src: str "CDAC_UI_Hud::OnSwitchToDashboard() (hiding hud)\n" (handler of "DACSwitchToDashboard", registered by the constructor 0x14e700)
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_dac_network_client.h"
#include "source2/client_dac_db_page_world_map.h"
#include "source2/client_ui_main.h"
#include "source2/panorama/iuiwindow.h"
#include "source2/interfaces/ivengineclient2.h"

extern int g_nClientLogChannel; // src: client.dll:0x115ac8c

const int k_nDisconnectReasonUser = 1001;    // guess: name
const float k_flIntroSoundFadeTime = 4.0f; // guess: name

// client.dll:0x157de0
bool CDAC_UI_Hud::OnSwitchToDashboard() {
    if (LoggingSystem_IsChannelEnabled(g_nClientLogChannel, static_cast<LoggingSeverity_t>(1)))
        LoggingSystem_Log(g_nClientLogChannel, static_cast<LoggingSeverity_t>(1), "CDAC_UI_Hud::OnSwitchToDashboard() (hiding hud)\n");
    m_pPanel->GetParentWindow()->Unk_58(false);
    DACNetworkClient()->DisconnectFromServer(k_nDisconnectReasonUser, "CDAC_UI_Hud::OnSwitchToDashboard");
    g_pEngineClient->ClientCmd("disconnect");
    if (m_hIntroSound.m_nGuid != 0) {
        g_pWorldMapSoundSystem->StopSoundEvent(m_hIntroSound, k_flIntroSoundFadeTime);
        m_hIntroSound.m_nGuid = 0;
    }
    g_pDACUIMain->UpdateMusic();
    return true;
}
