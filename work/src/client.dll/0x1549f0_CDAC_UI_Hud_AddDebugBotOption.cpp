// src: str "DevBotOption"; called by CDAC_UI_Hud::FillBotPersonalityList (client.dll:0x153710)
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/panorama_event.h"

// guess: class shape (event descriptor with the type id and MakeEvent); names are the registered event strings
#define DECLARE_DEBUG_BOT_EVENT(name)                                                                        \
    class name {                                                                                             \
    public:                                                                                                  \
        static CUIEventType s_EventType;                                                                     \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, panorama::CPanel2D* pOption) { \
            return new panorama::CUIEvent1<panorama::CPanel2D*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, pOption); \
        }                                                                                                    \
    }

DECLARE_DEBUG_BOT_EVENT(DACClickedDebugBot);   // src: event type client.dll:0x10a8c64
DECLARE_DEBUG_BOT_EVENT(DACDebugBotMouseOver); // src: event type client.dll:0x10a8c68
DECLARE_DEBUG_BOT_EVENT(DACDebugBotMouseOut);  // src: event type client.dll:0x10a8c6c

// client.dll:0x1549f0 (480 B)
void CDAC_UI_Hud::AddDebugBotOption(panorama::CPanel2D* pOption) {
    pOption->m_pPanel->AddClass("DevBotOption");
    pOption->m_pPanel->SetAcceptsFocus(true);
    pOption->SetOnActivate(DACClickedDebugBot::MakeEvent(this, pOption));
    pOption->SetOnMouseOver(DACDebugBotMouseOver::MakeEvent(nullptr, pOption));
    pOption->SetOnMouseOut(DACDebugBotMouseOut::MakeEvent(nullptr, pOption));
}
