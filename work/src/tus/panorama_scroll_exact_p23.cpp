// Reconstructed Source 2 Translation Unit: panorama_scroll_exact_p23.cpp
// src: client.dll:0xaf4d20, 0xaf85c0, 0xaf8620, 0xaf86a0, 0xaf8700, 0xaff4f0, 0xb61ee0.
// Canonical recipe: area=panorama (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/panorama_scroll_exact_p23.h"

namespace panorama {

void CloneUIEventValue(IClonableUIEventValue** ppOut, IClonableUIEventValue* const* ppSrc) {
    IClonableUIEventValue* pSrc = *ppSrc;
    if (pSrc) {
        *ppOut = pSrc->CloneValue();
    } else {
        *ppOut = nullptr;
    }
}

bool CPanel2DScrollStepOps::OnScrollRight() {
    IUIScrollBar* pScroll = static_cast<IUIPanelScrollBarView*>(static_cast<void*>(UIPanel()))->GetHorizontalScrollBar();
    if (!pScroll) {
        return false;
    }
    pScroll->SetScrollPosition(pScroll->GetScrollPos() + 32.0f, false);
    return true;
}

bool CPanel2DScrollStepOps::OnScrollUp() {
    IUIScrollBar* pScroll = static_cast<IUIPanelScrollBarView*>(static_cast<void*>(UIPanel()))->GetVerticalScrollBar();
    if (!pScroll) {
        return false;
    }
    pScroll->SetScrollPosition(pScroll->GetScrollPos() - 48.0f, false);
    return true;
}

bool CPanel2DScrollStepOps::OnScrollDown() {
    IUIScrollBar* pScroll = static_cast<IUIPanelScrollBarView*>(static_cast<void*>(UIPanel()))->GetVerticalScrollBar();
    if (!pScroll) {
        return false;
    }
    pScroll->SetScrollPosition(pScroll->GetScrollPos() + 48.0f, false);
    return true;
}

bool CPanel2DScrollStepOps::OnScrollLeft() {
    IUIScrollBar* pScroll = static_cast<IUIPanelScrollBarView*>(static_cast<void*>(UIPanel()))->GetHorizontalScrollBar();
    if (!pScroll) {
        return false;
    }
    pScroll->SetScrollPosition(pScroll->GetScrollPos() - 32.0f, false);
    return true;
}

int32_t CompareDelayLoadListItems(const CPanel2D* pA, const CPanel2D* pB) {
    int32_t nA = static_cast<IUIPanelScrollBarView*>(static_cast<void*>(pA->m_pPanel))->GetAttributeInt("item_index", -1);
    int32_t nB = static_cast<IUIPanelScrollBarView*>(static_cast<void*>(pB->m_pPanel))->GetAttributeInt("item_index", -1);
    if (nA == nB) {
        return 0;
    }
    return (nA < nB) ? -1 : 1;
}

CPanoramaSymbolCtorOps::CPanoramaSymbolCtorOps(const char* pszName) {
    m_nId = g_pUISymbolEngine->MakeSymbol(pszName);
}

} // namespace panorama
