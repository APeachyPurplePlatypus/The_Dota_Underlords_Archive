// src: RTTI (.?AVCDebugLayout@panorama@@, vtable client.dll:0xcd5658);
//      event names "UpdateDirtyPanelInfo" (0x104d12c), "DebugLayoutPanelRowSelected" (0x104d110),
//      "DebugLayoutPanelOpen", VPROF "UpdatePanelInfo" / "UpdatePanelInfo - update".
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_debug_layout.h"
#include "source2/tier0/vprof.h"

namespace panorama {

// src: event registration client.dll:0x070f40 ("UpdateDirtyPanelInfo", type id client.dll:0x104d12c)
struct UpdateDirtyPanelInfo {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d12c
    static CUIEventType s_EventType;   // src: client.dll:0x104d12c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

extern CPanoramaSymbol g_symRowLabelType;             // src: client.dll:0x104ba6c
extern const char* g_pchDebugLayoutPanelRowSelected;  // src: client.dll:0x104d110 ("DebugLayoutPanelRowSelected")

// client.dll:0xb89580 (551 B)
bool CDebugLayout::OnContextMenuRequested(const CPanelPtr<IUIPanel>& hPanel) {
    CPanel2D* pPanel = ToPanel2D(hPanel.GetUIPanel());
    if (pPanel->GetPanelType() == CPanoramaSymbol(g_symRowLabelType))
        pPanel = pPanel->GetParentClient();

    for (int i = 0; i < m_mapEntries.MaxElement(); i++) {
        if (!m_mapEntries.IsValidIndex(i))
            continue;
        DebugTreeEntry_t& entry = m_mapEntries[i];
        if (pPanel == entry.m_hFirstRow.Get() || pPanel == entry.m_hLastRow.Get()) {
            ExpandSelected(entry.m_hInspectedPanel.Get(), 0);
        }
    }
    return true;
}

// client.dll:0xb89830 (270 B; ICF pair with OnPanelStyleFlagsChanged, both registered in ctor 0xb86790)
bool CDebugLayout::OnPanelStyleChanged(const CPanelPtr<IUIPanel>& hPanel) {
    if (m_treeDirtyPanels.Count() == 0) {
        DispatchEventAsync(0.05f, UpdateDirtyPanelInfo(), this);
    }
    m_treeDirtyPanels.InsertIfNotFound(hPanel);
    return false;
}

// client.dll:0xb89830 (ICF pair with OnPanelStyleChanged)
bool CDebugLayout::OnPanelStyleFlagsChanged(const CPanelPtr<IUIPanel>& hPanel) {
    if (m_treeDirtyPanels.Count() == 0) {
        DispatchEventAsync(0.05f, UpdateDirtyPanelInfo(), this);
    }
    m_treeDirtyPanels.InsertIfNotFound(hPanel);
    return false;
}

// client.dll:0xb89940 (278 B)
bool CDebugLayout::OnSetDebugTarget(const CPanelPtr<CPanel2D>& hPanel) {
    DebugTreeEntry_t* pEntry = FindEntry(m_hSelectedPanel.Get());
    if (pEntry) {
        pEntry->m_hFirstRow.Get()->m_pPanel->RemoveClass(g_pchDebugLayoutPanelRowSelected);
    }
    m_hSelectedPanel = hPanel;
    Rebuild(false);
    m_bScrollToSelected = true;
    return false;
}

// client.dll:0xb89a80 (835 B)
bool CDebugLayout::OnUpdateDirtyPanelInfo() {
    for (int i = 0; i < m_treeDirtyPanels.MaxElement(); i++) {
        if (!m_treeDirtyPanels.IsValidIndex(i))
            continue;
        CPanel2D* pPanel = ToPanel2D(m_treeDirtyPanels[i].GetUIPanel());
        if (!pPanel)
            continue;
        VPROF_BUDGET("UpdatePanelInfo", "PanoramaUI");
        DebugTreeEntry_t* pEntry = FindEntry(pPanel);
        if (!pEntry)
            continue;
        {
            VPROF_BUDGET("UpdatePanelInfo - update", "PanoramaUI");
            CPanel2D* pOpen = ToPanel2D(pEntry->m_hFirstRow.Get()->m_pPanel->FindChild("DebugLayoutPanelOpen"));
            bool bHasChildren = pPanel->m_pPanel->GetChildCount() != 0 && pPanel != this;
            UpdatePanelRow(pOpen, pPanel, bHasChildren);
        }
    }
    m_treeDirtyPanels.Purge();
    return true;
}

// client.dll:0xb8bea0 (259 B)
void CDebugLayout::OnLayoutTraverse(float flFinalWidth, float flFinalHeight) {
    m_pPanel->OnLayoutTraverse(flFinalWidth, flFinalHeight);
    if (m_bScrollToSelected) {
        m_bScrollToSelected = false;
        DebugTreeEntry_t* pEntry = FindEntry(m_hSelectedPanel.Get());
        if (pEntry) {
            pEntry->m_hFirstRow.Get()->m_pPanel->ScrollParentToMakePanelFit(static_cast<ScrollBehavior_t>(0), false);
        }
    }
}

} // namespace panorama
