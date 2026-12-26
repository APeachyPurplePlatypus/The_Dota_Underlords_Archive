// src: RTTI .?AVCDAC_UI_Hud@@ (the constructor client.dll:0x14e700 registers the handler); str "error_message"; event
//      "DACDisplayErrorMessage" (type client.dll:0x10a8d94).
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/panorama/iuiengine.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACDismissErrorMessage {
public:
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, float a0); // src: client.dll:0x14aec0
};

static const float k_flErrorMessageDuration = 2.0f; // guess: name

// client.dll:0x160040
bool CDAC_UI_Hud::OnDisplayErrorMessage(const char* pszMessage) {
    if (m_pErrorMessage) {
        m_nErrorMessageTime = ReadClientCurTime();
        SetDialogVariable("error_message", pszMessage);
        m_pErrorMessage->m_pPanel->RemoveClass("Show");
        m_pErrorMessage->m_pPanel->ApplyStyles(false);
        m_pErrorMessage->m_pPanel->AddClass("Show");
        panorama::UIEngine()->DispatchEventAsync(k_flErrorMessageDuration, DACDismissErrorMessage::MakeEvent(this, m_nErrorMessageTime));
    }
    return true;
}
