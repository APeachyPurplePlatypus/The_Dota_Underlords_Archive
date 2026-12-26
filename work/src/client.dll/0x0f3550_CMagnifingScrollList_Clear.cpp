// src: RTTI (.?AVCMagnifingScrollList@panorama@@ in client.dll), str "item_index" (0xd1ef98);
//      disasm client.dll:0x0f3550 (3-chunk CHAININFO 320 B); layout from 0x0f3200..0x0f350c & 0x0f4440.
#include <functional>

#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"
#include "source2/panorama/delay_load_list.h"

namespace panorama {

// src: RTTI .?AVCMagnifingScrollList@panorama@@; layout from client.dll:0x0f3200..0x0f3690 and 0x0f4440.
class CMagnifingScrollList : public CPanel2D {
public:
    // src: guess - clears visible list children, optionally recycling them into m_pCachedPanels
    void ClearList(bool bRecycleChildren);

    CPanel2D* m_pCachedPanels;                                           // +0x20
    int32_t m_nItemCount;                                                // +0x28
    float m_flSpacerSize;                                                // +0x2c
    int32_t m_nSpacerPeriod;                                             // +0x30
    bool m_bCacheUnusedPanels;                                           // +0x34
    std::function<CPanel2D*(CPanel2D*, int, CPanel2D*)> m_fnCreatePanel; // +0x38 (+0x70 _Impl)
    DelayLoadRange_t m_VisibleRange;                                     // +0x78 (+0x78 first, +0x7c count)
    void* m_pScrollTarget;                                               // +0x80
    int32_t m_nRequestID;                                                // +0x88
};
static_assert(offsetof(CMagnifingScrollList, m_pCachedPanels) == 0x20, "m_pCachedPanels");
static_assert(offsetof(CMagnifingScrollList, m_bCacheUnusedPanels) == 0x34, "m_bCacheUnusedPanels");
static_assert(offsetof(CMagnifingScrollList, m_VisibleRange) == 0x78, "m_VisibleRange");
static_assert(offsetof(CMagnifingScrollList, m_nRequestID) == 0x88, "m_nRequestID");

void CMagnifingScrollList::ClearList(bool bRecycleChildren) {
    ++m_nRequestID;
    int nCount = m_VisibleRange.m_nLast;
    m_VisibleRange.m_nFirst = 0;
    m_VisibleRange.m_nLast = 0;
    if (bRecycleChildren) {
        int nChildCount = GetChildCount();
        int nLimit = nChildCount < nCount ? nChildCount : nCount;
        for (int i = nLimit - 1; i >= 0; --i) {
            CPanel2D* pChild = GetChild(i);
            if (!m_bCacheUnusedPanels) {
                delete pChild;
            } else {
                int nMaxCached = m_VisibleRange.m_nLast / 4;
                if (m_pCachedPanels->GetChildCount() >= nMaxCached) {
                    delete pChild;
                } else {
                    pChild->SetParent(m_pCachedPanels ? m_pCachedPanels->UIPanel() : nullptr);
                    pChild->m_pPanel->SetAttribute("item_index", -1);
                }
            }
        }
    }
    m_pPanel->RemoveAndDeleteChildren();
    SetRepaint(0);
}

} // namespace panorama
