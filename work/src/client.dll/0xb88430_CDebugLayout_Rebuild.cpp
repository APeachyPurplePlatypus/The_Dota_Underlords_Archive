// src: RTTI (.?AVCDebugLayout@panorama@@); VPROF "CDebugLayout::Build" / "PanoramaUI";
//      class name "DebugLayoutPanelRowSelected" (client.dll:0x104d110).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_debug_layout.h"
#include "source2/panorama/iuiwindow.h"
#include "source2/tier0/vprof.h"

namespace panorama {

extern const char* g_pchDebugLayoutPanelRowSelected; // src: client.dll:0x104d110 ("DebugLayoutPanelRowSelected")

// client.dll:0xb88430 (1,558 B, 5 chunks)
void CDebugLayout::Rebuild(bool bForce) {
    VPROF_BUDGET("CDebugLayout::Build", "PanoramaUI");

    CPanel2D* pSelected = m_hSelectedPanel.Get();
    if (!pSelected) {
        m_hRootPanel.SetClient(static_cast<CPanel2D*>(nullptr));
        m_pPanel->RemoveAndDeleteChildren();
        m_mapEntries.RemoveAll();
        return;
    }

    bool bWasExpanded = false;
    DebugTreeEntry_t* pSelectedEntry = FindEntry(pSelected);
    if (pSelectedEntry) {
        bWasExpanded = pSelectedEntry->m_hExpandToggle.Get() && !pSelectedEntry->m_hExpandToggle.Get()->m_pPanel->IsSelected();
    }

    CPanel2D* pRoot = pSelected;
    for (CPanel2D* pParent = pRoot->GetParentClient(); pParent; pParent = pParent->GetParentClient()) {
        pRoot = pParent;
    }

    if (bForce) {
        m_pPanel->RemoveAndDeleteChildren();
        m_mapEntries.RemoveAll();
    }

    m_hRootPanel.Assign(pRoot);

    CUtlVector<IUIWindow*> vecWindows;
    vecWindows.AddToTail(pSelected->m_pPanel->GetParentWindow());
    UIEngine()->GetWindowsForDebugger(&vecWindows);

    for (int i = 0; i < vecWindows.Count(); i++) {
        IUIWindow* pMyWindow = m_pPanel->GetParentWindow();
        IUIWindow* pWindow = vecWindows[i];
        if (pMyWindow == pWindow)
            continue;

        const CUtlLinkedList<IUIPanel*, unsigned short>& listPanels = pWindow->GetPanels();
        for (unsigned short j = listPanels.Head(); j != listPanels.InvalidIndex(); j = listPanels.Next(j)) {
            CPanel2D* pWinRoot = ToPanel2D(listPanels.Element(j));
            ExpandToPanel(pRoot != pWinRoot ? pWinRoot : pSelected);
        }
    }

    DebugTreeEntry_t* pNewEntry = FindEntry(pSelected);
    if (pNewEntry) {
        pNewEntry->m_hFirstRow.Get()->m_pPanel->AddClass(g_pchDebugLayoutPanelRowSelected);
        if (bWasExpanded && pNewEntry->m_hExpandToggle.Get()) {
            SetExpanded(pSelected, true);
        }
    }
}

} // namespace panorama
