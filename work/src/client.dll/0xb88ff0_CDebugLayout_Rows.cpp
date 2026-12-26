// src: event name from the registrar of the event type below; class from RTTI (.?AVCDebugLayout@panorama@@).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_debug_layout.h"

namespace panorama {

struct SetDebugTarget {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104ba00
    static CUIEventType s_EventType;   // src: client.dll:0x104ba00
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const CPanelPtr<CPanel2D>& hDebugTarget) {
        return new CUIEvent1<CPanelPtr<CPanel2D>>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, hDebugTarget);
    }
};

// guess: names. The panel type whose activation counts for the row around it.
extern CPanoramaSymbol g_symRowLabelType; // src: client.dll:0x104ba6c
inline CPanoramaSymbol GetRowLabelType() { return g_symRowLabelType; }

// guess: name. The handle of a panel, invalid for null.
inline CPanelPtr<CPanel2D> PanelPtrFromClient(CPanel2D* pPanel) {
    CPanelPtr<CPanel2D> ptr;
    IUIPanel* pUIPanel = pPanel ? pPanel->UIPanel() : nullptr;
    if (pUIPanel)
        ptr.m_Handle = UIEngine()->GetPanelHandle(pUIPanel);
    else
        ptr.m_Handle = g_InvalidPanelHandle;
    return ptr;
}

// client.dll:0xb8a910
DebugTreeEntry_t* CDebugLayout::FindEntry(CPanel2D* pInspectedPanel) {
    int iEntry = m_mapEntries.Find(PanelPtrFromClient(pInspectedPanel));
    if (iEntry == m_mapEntries.InvalidIndex())
        return nullptr;
    return &m_mapEntries[iEntry];
}

// client.dll:0xb8aaa0
DebugTreeEntry_t* CDebugLayout::FindEntryOfRow(CPanel2D* pRow) {
    for (int i = 0; i < m_mapEntries.MaxElement(); i++) {
        if (!m_mapEntries.IsValidIndex(i))
            continue;
        DebugTreeEntry_t* pEntry = &m_mapEntries[i];
        if (pRow == pEntry->m_hFirstRow.Get() || pRow == pEntry->m_hLastRow.Get())
            return &m_mapEntries[i];
    }
    return nullptr;
}

// client.dll:0xb88ff0
bool CDebugLayout::OnRowActivated(const CPanelPtr<IUIPanel>& hPanel) {
    IUIPanel* pUIPanel = hPanel.GetUIPanel();
    CPanel2D* pPanel = ToPanel2D(pUIPanel);
    if (pPanel->GetPanelType() == GetRowLabelType())
        pPanel = pPanel->GetParentClient();

    for (int i = 0; i < m_mapEntries.MaxElement(); i++) {
        if (!m_mapEntries.IsValidIndex(i))
            continue;
        DebugTreeEntry_t& entry = m_mapEntries[i];
        if (pPanel == entry.m_hFirstRow.Get() || pPanel == entry.m_hLastRow.Get()) {
            DispatchEvent(SetDebugTarget(), this, entry.m_hInspectedPanel);
            return true;
        }
        if (pPanel == entry.m_hExpandToggle.Get()) {
            CPanel2D* pToggle = entry.m_hExpandToggle.Get();
            bool bWasSelected = pToggle->m_pPanel->IsSelected();
            pToggle->SetSelected(!bWasSelected);
            bool bExpand = pToggle->m_pPanel->IsSelected();
            SetExpanded(entry.m_hInspectedPanel.Get(), bExpand);
            return true;
        }
    }
    return false;
}

} // namespace panorama
