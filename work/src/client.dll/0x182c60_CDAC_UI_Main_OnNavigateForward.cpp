// src: RTTI .?AVCDAC_UI_Main@@ (handler registered by the constructor client.dll:0x178ed0)
#include "source2/client_ui_page_manager.h"
#include "source2/client_ui_main.h"
#include "source2/client_panorama_client_gc_tooltip_event_parsers.h"

extern panorama::CPanoramaSymbol g_symPageManagerHistoryChanged; // src: str client.dll:0x060410, symbol 0x10c9bd0

inline void CUI_PageManager::GoToHistoryEntry(int nIndex) {
    if (nIndex < 0 || nIndex >= m_Sub28.m_vecEntries.Count())
        return;
    m_Sub28.m_bRestoring = true;
    m_Sub28.m_nCurrent = nIndex;
    m_strB = m_Sub28.m_vecEntries[nIndex].m_strPage;
    panorama::IUIEvent* pEvent = m_Sub28.m_vecEntries[nIndex].m_pEvent->Clone();
    panorama::UIEngine()->DispatchEvent(pEvent);
    m_strB.Set(nullptr);
    panorama::IUIEngine* pUIEngine = panorama::UIEngine();
    m_Sub28.m_bRestoring = false;
    if (pUIEngine->AnyHandlerRegisteredForEvent(g_symPageManagerHistoryChanged))
        panorama::UIEngine()->DispatchEvent(CreateUIEvent_PageManagerHistoryChanged(this));
}

// client.dll:0x182c60
bool CDAC_UI_Main::OnNavigateForward() {
    CUI_PageManager* pPageManager = m_Refresh.m_pPageManager;
    if (pPageManager->CanGoForward())
        pPageManager->GoForward();
    return true;
}
