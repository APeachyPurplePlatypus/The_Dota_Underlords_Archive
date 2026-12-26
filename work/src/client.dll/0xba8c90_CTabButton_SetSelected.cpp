// src: RTTI .?AVCTabButton@panorama@@ (client.dll): SetSelected (vtable slot 68).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/p5_panorama_buttons.h"

namespace panorama {

// client.dll:0xba8c90
void CTabButton::SetSelected(bool bSelected) {
    if (bSelected) {
        m_pPanel->AddStyleFlag(k_EStyleFlagSelected);
        const char* pchGroup = m_sGroup.Get();
        if (g_pUIEngine->AnyHandlerRegisteredForEvent(g_Event_TabSelected))
            UIEngine()->DispatchEvent(MakeEvent_TabSelected(this, pchGroup));
    } else {
        m_pPanel->RemoveStyleFlag(k_EStyleFlagSelected);
    }
}

} // namespace panorama
