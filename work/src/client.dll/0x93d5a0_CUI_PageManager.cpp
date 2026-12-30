#include "source2/client_ui_page_manager.h"
#include "include/p8_event_registration.h"

// src: str - event registrations at client.dll:0x104c2a0 and 0x10c9bd8.
extern panorama::CPanoramaSymbol g_symTopLevelWindowVisibilityChanged;
extern panorama::CPanoramaSymbol g_symPageManagerClearHiddenPagesReadyForDisplay;

// src: guess - client.dll:0x1190158 holds callbacks queued before the manager exists.
using PageManagerInitFn = void (*)(CUI_PageManager*);
extern CUtlVector<PageManagerInitFn>* g_pPendingPageInitializers;

// src: guess - client.dll:0x94a4e0 compares unsigned bytes with an empty fallback.
static bool PageNameLess(const CUtlString& left, const CUtlString& right)
{
    return strcmp(left.Get(), right.Get()) < 0;
}

CUI_PageManager::CUI_PageManager(panorama::CPanel2D* pParent, const char* pchPanelID)
    : CPageMgrPanelBase(pParent, pchPanelID), m_pActivePage(nullptr)
{
    m_mapPagesA.SetLessFunc(PageNameLess);
    m_mapPagesB.SetLessFunc(PageNameLess);

    RegisterForUnhandledEvent(g_symTopLevelWindowVisibilityChanged, this,
                              &CUI_PageManager::OnWindowVisibilityChanged);
    RegisterEventHandler(g_symPageManagerClearHiddenPagesReadyForDisplay, this, this,
                         &CUI_PageManager::OnClearHiddenPagesReadyForDisplay);

    if (g_pPendingPageInitializers) {
        for (auto initialize : *g_pPendingPageInitializers)
            initialize(this);
        delete g_pPendingPageInitializers;
        g_pPendingPageInitializers = nullptr;
    }
}
