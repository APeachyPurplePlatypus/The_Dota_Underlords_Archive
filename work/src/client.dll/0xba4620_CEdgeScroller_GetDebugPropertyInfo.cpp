// src: RTTI (.?AVCEdgeScroller@panorama@@ vtable slot 69); str "pagescroll"
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_panel2d.h"
#include "../../include/source2/panorama/debug_property_output.h"

namespace panorama {

// client.dll:0xba4620
void CEdgeScroller::GetDebugPropertyInfo(CUtlVector<DebugPropertyOutput_t*>* pvecProperties) {
    static CPanoramaSymbol symPageScroll("pagescroll");

    CPanel2D::GetDebugPropertyInfo(pvecProperties);
    pvecProperties->AddToTail(new DebugPropertyOutput_t(symPageScroll.String(), m_bPageScroll ? "true" : "false"));
}

} // namespace panorama
