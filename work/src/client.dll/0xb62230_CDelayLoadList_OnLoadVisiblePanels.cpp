// src: RTTI (.?AVCDelayLoadList@panorama@@ in client.dll; event handler registered at client.dll:0xb61553 for
//      "DelayLoadListLoadVisiblePanels" 0x104ce28 -> client.dll:0xb62230, 1154 B);
//      SortChildren comparator RTTI 0xcd0b90 (.?AV?$_Func_impl_no_alloc@P6AHPEBVIUIPanelClient@panorama@@0@ZHPEAV12@PEAV12@@std@@)
//      wrapping client.dll:0xb61ee0.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama/delay_load_list.h"
#include "source2/panorama/panel_children.h"
#include "source2/tier1/utlvector.h"

namespace panorama {

// src: client.dll:0xb61ee0 (comparator passed to IUIPanel::SortChildren at client.dll:0xb6260c; RTTI 0xcd0b90).
int CompareDelayLoadListPanelItems(const IUIPanelClient* pA, const IUIPanelClient* pB); // guess: name

// client.dll:0xb62230 (1154 B)
bool CDelayLoadList::OnLoadVisiblePanels(uint32_t nRequestID, int nFirst, int nCount) {
    if (static_cast<uint32_t>(m_nRequestID) != nRequestID)
        return true;

    if (!m_fnUpdate)
        return true;

    if (m_LastRange.m_nFirst == nFirst && m_LastRange.m_nLast == nCount)
        return true;

    CUtlVector<CPanel2D*> vecPanels;
    vecPanels.EnsureCount(nCount);
    vecPanels.FillWithValue(nullptr);

    for (CPanel2D* pChild : PanelChildren<CPanel2D>{ this }) {
        int nItemIndex = pChild->m_pPanel->GetAttribute("item_index", -1);
        if (nItemIndex >= nFirst && nItemIndex < nFirst + nCount) {
            vecPanels[nItemIndex - nFirst] = pChild;
        }
    }

    int nNextSlot = m_bField48 ? 0 : nCount;
    for (int i = 0; i < GetChildCount(); ++i) {
        CPanel2D* pChild = GetChild(i);
        int nItemIndex = pChild->m_pPanel->GetAttribute("item_index", -1);
        if (nItemIndex >= nFirst && nItemIndex < nFirst + nCount)
            continue;

        bool bReused = false;
        while (nNextSlot < nCount) {
            if (vecPanels[nNextSlot] == nullptr) {
                vecPanels[nNextSlot] = pChild;
                ++nNextSlot;
                bReused = true;
                break;
            }
            ++nNextSlot;
        }
        if (bReused)
            continue;

        if (!m_bField48) {
            delete pChild;
            --i;
            continue;
        }

        int nMaxCache = m_LastRange.m_nLast / 4;
        if (m_pContent->GetChildCount() >= nMaxCache) {
            delete pChild;
            --i;
            continue;
        }

        pChild->SetParent(m_pContent ? m_pContent->UIPanel() : nullptr);
        pChild->m_pPanel->SetAttribute("item_index", -1);
        --i;
    }

    int nCachedSlot = nNextSlot;
    while (nCachedSlot < nCount && m_pContent->GetChildCount() > 0) {
        while (nCachedSlot < nCount && vecPanels[nCachedSlot] != nullptr)
            ++nCachedSlot;
        if (nCachedSlot >= nCount)
            break;
        IUIPanel* pCachedUI = m_pContent->m_pPanel->GetLastChild();
        CPanel2D* pCached = pCachedUI ? static_cast<CPanel2D*>(pCachedUI->ClientPtr()) : nullptr;
        pCached->m_pPanel->SetParent(UIPanel());
        vecPanels[nCachedSlot] = pCached;
        ++nCachedSlot;
    }

    bool bNeedSort = false;
    for (int i = 0; i < nCount; ++i) {
        CPanel2D* pPanel = vecPanels[i];
        if (pPanel && pPanel->m_pPanel->GetAttribute("item_index", -1) == nFirst + i)
            continue;

        CPanel2D* pNewPanel = m_fnUpdate(this, nFirst + i, pPanel);
        if (pNewPanel) {
            pNewPanel->m_pPanel->SetAttribute("item_index", nFirst + i);
            bNeedSort = true;
        }
        if (pPanel && pNewPanel != pPanel) {
            delete pPanel;
        }
        vecPanels[i] = pNewPanel;
    }

    if (bNeedSort) {
        SortChildren(&CompareDelayLoadListPanelItems);
    }

    m_LastRange.m_nFirst = nFirst;
    m_LastRange.m_nLast = nCount;
    return true;
}

} // namespace panorama
