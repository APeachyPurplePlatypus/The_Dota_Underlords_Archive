// src: RTTI .?AVCDebugLayout@panorama@@; client.dll:0xb87370, called by CDebugLayout::Rebuild (0xb88430). guess: the method name.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_debug_layout.h"

namespace panorama {

// client.dll:0xb87370
void CDebugLayout::ExpandToPanel(CPanel2D* pInspectedPanel) {
    CUtlVector<CPanel2D*> vecPath;
    for (CPanel2D* pPanel = pInspectedPanel; pPanel; pPanel = pPanel->GetParentClient())
        vecPath.AddToTail(pPanel);

    for (int i = vecPath.Count() - 1; i >= 0; i--) {
        CPanel2D* pPanel = vecPath[i];
        if (!FindEntry(pPanel) && (i != vecPath.Count() - 1 || !AddRow(pPanel, nullptr, 0)))
            break;
        if (i != 0)
            SetExpanded(pPanel, true);
    }
}

} // namespace panorama
