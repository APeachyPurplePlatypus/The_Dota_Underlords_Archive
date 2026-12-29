#pragma once
// Selection of the popup manager that receives a new popup.
// src: shipped out of line at client.dll:0x1c34e0 (203 B, str "RootHidden"). The same walk stands expanded in client.dll:0x1ad440,
//      0x1ccdd0, 0x1b9f00, 0x104530, 0x225230, 0x125210 and twice in 0x0ffa10 (143 functions in all). Root list
//      client.dll:0x11612c8, filled by the CUI_Root constructor client.dll:0x943630 and emptied by its destructor 0x943aa0.
#include "panorama/iuiwindow.h"
#include "client_ui_popup_manager.h"
#include "client_ui_root.h"
#include "tier1/utlvector.h"

// guess: type and member names. 16-byte element: the window of the root panel, then the root panel itself.
struct RootPanelEntry_t {
    panorama::IUIWindow* m_pWindow;
    CUI_Root* m_pRootPanel;
};
static_assert(sizeof(RootPanelEntry_t) == 0x10, "RootPanelEntry_t size");

extern CUtlVector<RootPanelEntry_t> g_vecRootPanels; // src: client.dll:0x11612c8 guess: name

// guess: name. The most recently created root panel that is shown and owns a popup manager. The compare of the index
// against the count is kept in every expanded copy.
inline CUI_PopupManager* GetActivePopupManager(int rootCount) {
    for (int i = rootCount - 1; i >= 0; i--) {
        CUI_Root* pRoot = i < g_vecRootPanels.Count() ? g_vecRootPanels[i].m_pRootPanel : nullptr;
        if (!pRoot->m_pPanel->GetParentWindow()->IsVisible())
            continue;
        if (pRoot->GetParentClient()->m_pPanel->HasClass("RootHidden"))
            continue;
        if (pRoot->m_pPopupManager)
            return pRoot->m_pPopupManager;
    }
    return nullptr;
}

inline CUI_PopupManager* GetActivePopupManager() {
    return GetActivePopupManager(g_vecRootPanels.Count());
}
