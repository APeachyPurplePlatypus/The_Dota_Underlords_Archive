// src: RTTI .?AVCDAC_UI_Main@@ (handler registered by the constructor client.dll:0x178ed0 for "DACSteamReconnect" and "DACSteamLogout")
#include "include/p10_dac_party_manager.h"
#include "source2/client_ui_main.h"
#include "source2/interfaces/ivengineclient2.h"

// client.dll:0x17c900
bool CDAC_UI_Main::OnSteamReconnect() {
    CDACPartyManager* pPartyManager = GetDACPartyManager();
    if (!pPartyManager->m_bReconnecting && g_pEngineClient->IsClientDisconnecting()) {
        IVEngineClient2* pEngineClient = g_pEngineClient;
        pPartyManager->m_bReconnecting = true;
        pEngineClient->SteamLogOn(nullptr, nullptr, nullptr, nullptr, true);
    }
    return true;
}

// client.dll:0x17c960
bool CDAC_UI_Main::OnSteamLogout() {
    g_pEngineClient->SteamLogOff();
    return true;
}
