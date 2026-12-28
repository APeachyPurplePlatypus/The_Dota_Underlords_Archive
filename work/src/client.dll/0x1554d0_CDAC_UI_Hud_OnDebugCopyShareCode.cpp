// src: event "DACDebugCopyShareCode", registered by the constructor of CDAC_UI_Hud (client.dll:0x14e700)
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/dac_share_code.h"
#include "source2/tier1/utlstring.h"

extern "C" __declspec(dllimport) void Plat_SetClipboardText(const char* pszText); // src: imp:tier0.dll!Plat_SetClipboardText

const float k_flResultClassTime = 0.5f; // guess: name

// client.dll:0x1554d0 (187 B)
bool CDAC_UI_Hud::OnDebugCopyShareCode() {
    DACShareCode_t shareCode;
    shareCode.InitFromPlayers();
    Plat_SetClipboardText(shareCode.ToString().Get());

    panorama::CPanel2D* pButton = FindChildInLayoutFile("ButtonCopyShareCode");
    pButton->m_pPanel->AddClass("Success");
    pButton->m_pPanel->RemoveClassAfterDelay("Success", k_flResultClassTime);
    return true;
}
