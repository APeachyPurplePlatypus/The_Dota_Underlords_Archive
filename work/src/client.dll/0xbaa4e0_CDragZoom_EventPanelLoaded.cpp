// src: RTTI .?AVCDragZoom@panorama@@; client.dll:0xbaa4e0 handles the event "PanelLoaded" (0x104c0fc), registered in the factory 0xba9a70.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_widgets_p21.h"
#include "source2/tier1/utlvector.h"

namespace panorama {

// Moves the children of the layout file into the content panel.
bool CDragZoomOps::EventPanelLoaded(const CPanelPtr<IUIPanel>& hPanel) {
    CUtlVector<CPanel2D*> vecChildren;
    for (int i = 0; i < GetChildCount(); i++) {
        if (GetChild(i) != m_pZoomChild)
            vecChildren.AddToTail(GetChild(i));
    }
    for (CPanel2D* pChild : vecChildren)
        pChild->SetParent(m_pZoomChild ? m_pZoomChild->UIPanel() : nullptr);
    return true;
}

} // namespace panorama
