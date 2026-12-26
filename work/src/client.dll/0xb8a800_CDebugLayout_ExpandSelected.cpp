// src: class from RTTI (.?AVCDebugLayout@panorama@@); the method name is a guess.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_debug_layout.h"

namespace panorama {

extern int g_nMaxExpandedPanels; // src: client.dll:0x104d150 guess: name

// client.dll:0xb8a800
int CDebugLayout::ExpandSelected(CPanel2D* pInspectedPanel, int nExpanded) {
    DebugTreeEntry_t* pEntry = FindEntry(pInspectedPanel);
    if (!pEntry)
        return nExpanded;

    CPanel2D* pToggle = pEntry->m_hExpandToggle.Get();
    if (pToggle) {
        bool bExpand = pToggle->m_pPanel->IsSelected();
        if (bExpand == true) {
            SetExpanded(pInspectedPanel, bExpand);
            nExpanded++;
        }
    }

    for (int i = 0; i < pInspectedPanel->GetChildCount(); i++) {
        nExpanded = ExpandSelected(pInspectedPanel->GetChild(i), nExpanded);
        if (nExpanded > g_nMaxExpandedPanels)
            break;
    }
    return nExpanded;
}

} // namespace panorama
