// src: RTTI (.?AVCGrid@panorama@@, client.dll); str "CGrid::GetFocusedChildVisibleIndex" (0xcd8b88),
//      "PanoramaUI" (0xd00b10); imp:tier0.dll!g_VProfCurrentProfile, EnterScope, ExitScope.
// panorama::CGrid::GetItemCount (VPROF name CGrid::GetFocusedChildVisibleIndex, client.dll:0xb9c760, 428 B, 3 chunks).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"
#include "source2/tier0/vprof.h"

namespace panorama {

// client.dll:0xb9c760 (428 B, 3 chunks)
int32_t CGrid::GetItemCount() {
    VPROF_BUDGET("CGrid::GetFocusedChildVisibleIndex", "PanoramaUI");
    int nVisibleIndex = 0;
    int nCount = m_pPanel->GetChildCount();
    if (m_hFocusChild.Get()) {
        for (int i = 0; i < nCount; ++i) {
            CPanel2D* pChild = GetChild(i);
            if (pChild->m_pPanel->IsVisible()) {
                if (pChild == m_hFocusChild.Get())
                    return nVisibleIndex;
                ++nVisibleIndex;
            }
        }
    }
    return 0;
}

} // namespace panorama
