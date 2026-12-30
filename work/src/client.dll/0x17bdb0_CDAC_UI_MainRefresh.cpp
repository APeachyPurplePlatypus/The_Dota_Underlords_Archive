// src: RTTI CDAC_UI_Main, secondary vtable at +0x50 (client.dll:0x178f31).
#include "source2/client_ui_page_manager.h"
#include "source2/client_ui_main.h"
#include "source2/client_db_page_heropedia_heroes.h"
#include "source2/client_panorama_client_gc_tooltip_event_parsers.h"

extern HeropediaHeroLists_t* g_pHeropediaHeroLists; // src: client.dll:0x11318b8
extern panorama::CPanoramaSymbol g_symPageManagerHistoryChanged; // src: str client.dll:0x060410, symbol 0x10c9bd0

// src: guess - discard the cached hero lists and rebuild the current history page.
void CDAC_UI_MainRefresh::RefreshPages()
{
    delete g_pHeropediaHeroLists;
    m_bRefreshing = true;
    CUI_PageManager* manager = m_pPageManager;
    g_pHeropediaHeroLists = nullptr;
    manager->m_pActivePage = nullptr;
    manager->m_pPanel->RemoveAndDeleteChildren();

    auto& history = manager->m_Sub28;
    int index = history.m_nCurrent;
    if (index >= 0 && index < history.m_vecEntries.Count()) {
        history.m_bRestoring = true;
        manager->m_strB = history.m_vecEntries[index].m_strPage;
        auto* event = history.m_vecEntries[index].m_pEvent->Clone();
        panorama::UIEngine()->DispatchEvent(event);
        manager->m_strB.Set(nullptr);
        auto* engine = panorama::UIEngine();
        history.m_bRestoring = false;
        if (engine->AnyHandlerRegisteredForEvent(g_symPageManagerHistoryChanged))
            panorama::UIEngine()->DispatchEvent(CreateUIEvent_PageManagerHistoryChanged(manager));
    }
    m_bRefreshing = false;
}
