// src: RTTI .?AVCDAC_UI_NotificationContainer@@ (handler registered by the constructor client.dll:0x1992e0); str "showTime"
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_ui_panel_layouts.h"
#include "source2/panorama_event.h"
#include "source2/tier1/convar.h"

extern "C" __declspec(dllimport) double Plat_FloatTime(); // tier0

extern ConVar dac_notification_hold_time; // src: client.dll:0x114a6b0

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class AsyncUpdate {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8fbc
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) {
        return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// client.dll:0x19a090
bool CDAC_UI_NotificationContainer::OnAsyncUpdate() {
    UpdateNotifications();
    for (int i = 0; i < m_vecEvents.Count(); ++i) {
        panorama::CPanel2D* pNotification = m_vecEvents[i];
        const int nShowTime = pNotification->m_pPanel->GetAttribute("showTime", 0);
        const double flEndTime = nShowTime + dac_notification_hold_time.GetFloat();
        if (flEndTime < Plat_FloatTime())
            HideNotification(pNotification);
    }
    if (m_vecEvents.Count() > 0 || m_vecPending.Count() > 0)
        panorama::UIEngine()->DispatchEventAsync(0.2f, AsyncUpdate::MakeEvent(this));
    return true;
}
