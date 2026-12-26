// src: handler registered by client.dll:0x118940 for "DACCreateDuosMessage" (one argument, not used)
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_ui_context_menu_chat_line.h"
#include "source2/panorama/panel2d.h"
#include "source2/panorama_event.h"

extern panorama::CPanoramaSymbol g_Event_DismissAllContextMenus; // src: client.dll:0x104ce68

class DismissAllContextMenus {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104ce68 (the same global as the event constructors take it)
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) {
        return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// client.dll:0x119600
bool CDAC_UI_ContextMenu_ChatLine::OnCreateDuosMessage(int nMessage) {
    if (panorama::UIEngine()->AnyHandlerRegisteredForEvent(g_Event_DismissAllContextMenus))
        panorama::UIEngine()->DispatchEvent(DismissAllContextMenus::MakeEvent(nullptr));
    return true;
}
