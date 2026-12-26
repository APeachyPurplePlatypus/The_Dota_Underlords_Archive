// src: caller CDAC_UI_Hud_Tutorial::OnHudUpdate (client.dll:0x166d02)
#include "include/cdac_ui_hud_tutorial.h"
#include "source2/panorama/iuiengine.h"

extern "C" __declspec(dllimport) double Plat_FloatTime();

// client.dll:0x167540
void CDAC_UI_Hud_Tutorial::SendDelayedEvents() {
    for (int i = 0; i < m_vecDelayedEvents.Count(); ++i) {
        DelayedEvent_t& event = m_vecDelayedEvents[i];
        if (event.m_flTime <= Plat_FloatTime()) {
            const char* pszEnd = nullptr;
            panorama::IUIEvent* pEvent = g_pUIEngine->CreateEventFromString(nullptr, event.m_strEvent.Get(), &pszEnd);
            if (pEvent)
                g_pUIEngine->DispatchEvent(pEvent);
            event.m_bSent = true;
        }
    }
    for (int i = 0; i < m_vecDelayedEvents.Count(); ++i) {
        if (m_vecDelayedEvents[i].m_bSent)
            m_vecDelayedEvents.Remove(i--);
    }
}
