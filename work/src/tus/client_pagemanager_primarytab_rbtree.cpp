// src: RTTI .?AVCUI_PageManager@@ (client.dll:0x93d7a0), str "PageManagerSelectedPrimaryTabChanged"
//      (event type client.dll:0x10c9bcc, MakeEvent client.dll:0x93cd50);
//      public Source 2 panorama panel client & tier1/utlrbtree.h (`CUtlRBTree::Insert(node, 0)`).
// Authentic /GL LTCG unity group matching:
//   - client.dll:0x93e040 (764 B, 6 chunks = 6 .pdata rows): CUI_PageManagerLtcg::UpdatePrimaryTab
//   - client.dll:0x948740 (378 B, 1 chunk  = 1 .pdata row ): CUtlRBTree::Insert(node, 0)
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/GL /Ob3 /fp:fast /d2OptimizeMagicStatics-`).

#include "include/client_pagemanager_rbtree.h"

// src: client.dll:0x93e040 (764 B, 6 chunks)
void CUI_PageManagerLtcg::UpdatePrimaryTab(panorama::IUIPanelPM* pPage, panorama::IUIEvent* pEvent) {
    const char* pszTab = pPage ? pPage->GetPrimaryTabName() : nullptr;
    if (!pszTab) {
        if (!m_strOverride.IsEmpty()) {
            pszTab = m_strOverride.Access();
        } else if (!m_strCurrent.IsEmpty()) {
            pszTab = m_strCurrent.Access();
        }
    }
    if (pEvent && pszTab && m_History.m_nNavigationLockDepth <= 0) {
        uint16_t idx = m_TabEvents.FindKey(CUtlString(pszTab));
        if (idx != MapTree_t::InvalidIndex()) {
            delete m_TabEvents.Element(idx).elem;
        }
        panorama::IUIEvent* pClone = pEvent->Clone();
        InsertOrReplaceTabEvent(CUtlString(pszTab), pClone);
    }
    if (!m_strCurrent.IsEqual_CaseInsensitive(pszTab)) {
        m_strCurrent = pszTab;
        DispatchUIEvent1<PageManagerSelectedPrimaryTabChanged>(this, m_strCurrent.Get());
    }
}
