// src: event name from the registrar of the event type below; class from RTTI (.?AVCDebugLayout@panorama@@).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_debug_layout.h"

namespace panorama {

struct Refresh {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c254
    static CUIEventType s_EventType;   // src: client.dll:0x104c254
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// client.dll:0xb8a2c0
void CDebugLayout::SetExpanded(CPanel2D* pInspectedPanel, bool bExpand) {
    DebugTreeEntry_t* pEntry = FindEntry(pInspectedPanel);
    if (!pEntry) {
        DispatchEventAsync(0.0f, Refresh(), this);
        return;
    }

    CPanel2D* pToggle = pEntry->m_hExpandToggle.Get();
    if (!pToggle || !pToggle->m_pPanel->IsSelected() == bExpand)
        return;

    CPanel2D* pLastRow = pEntry->m_hLastRow.Get();
    if (!pLastRow && bExpand) {
        AddChildRows(pEntry->m_hInspectedPanel.Get());
        return;
    }

    CPanel2D* pFirstRow = pEntry->m_hFirstRow.Get();
    int nFirstRow = pFirstRow ? m_pPanel->GetChildIndex(pFirstRow->UIPanel()) : -1;
    int nLastRow = pLastRow ? m_pPanel->GetChildIndex(pLastRow->UIPanel()) : -1;
    if (nFirstRow < 0 || nLastRow < 0)
        return;

    for (int nRow = nFirstRow + 1; nRow <= nLastRow; nRow++) {
        CPanel2D* pRow = GetChild(nRow);
        pRow->m_pPanel->SetVisible(bExpand);

        // Skip the rows inside a collapsed child.
        DebugTreeEntry_t* pRowEntry = FindEntryOfRow(pRow);
        CPanel2D* pRowToggle = pRowEntry->m_hExpandToggle.Get();
        if (pRowToggle && pRowEntry->m_hFirstRow.Get() == pRow && pRowToggle->m_pPanel->IsSelected()) {
            CPanel2D* pRowLast = pRowEntry->m_hLastRow.Get();
            if (pRowLast) {
                while (GetChild(nRow) != pRowLast)
                    nRow++;
            }
        }
    }
    pToggle->SetSelected(!bExpand);
}

} // namespace panorama
