// src: RTTI .?AVCDAC_UI_ChatWheel@@; called by the command "dac_chat_wheel_show" (client.dll:0x117d50)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p9_dac_ui_chatwheel.h"
#include "source2/interfaces/iinputservice.h"
#include "source2/interfaces/ivengineclient2.h"
#include "source2/tier1/convar.h"

extern ConVar dac_unitchatwheel_outer_radius;     // src: client.dll:0x1147ff0, registered by 0xb430 (default "0.05")
extern ConVar dac_unitchatwheel_dead_zone_radius; // src: client.dll:0x1148080, registered by 0xb470 (default "0.027")
extern ConVar dac_unitchatwheel_ui_center_radius; // src: client.dll:0x1148110, registered by 0xb4b0 (default "0.042")

// client.dll:0x116f50 (318 B). Opens the wheel and puts the cursor into the middle of the window.
void CDAC_UI_ChatWheel::Show() {
    m_bPhrasesDirty = false;
    if (!g_pEngineClient->IsInGame() || m_bActive)
        return;
    {
        int nWidth, nHeight;
        g_pEngineClient->GetWindowSize(nWidth, nHeight);
        m_flOuterRadius = nHeight * dac_unitchatwheel_outer_radius.GetFloat();
        m_flDeadZoneRadius = nHeight * dac_unitchatwheel_dead_zone_radius.GetFloat();
        m_flUICenterRadius = nHeight * dac_unitchatwheel_ui_center_radius.GetFloat();
    }
    m_pPanel->RemoveClass(g_symChatWheelHidden);
    g_pInputService->GetCursorPos(&m_nCursorX, &m_nCursorY);
    m_bActive = true;
    m_nSelectedPhrase = 0;
    {
        int nWidth, nHeight;
        g_pEngineClient->GetWindowSize(nWidth, nHeight);
        g_pInputService->SetCursorPos(nWidth * 0.5, nHeight * 0.5);
    }
    UpdatePhrases();
    BuildPhrases();
}
