// Reconstructed Source 2 Translation Unit: panorama_scroll_exact_p23.cpp
// src: client.dll:0xaf4d20, 0xaff4f0, 0xb61ee0.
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

int32_t CompareDelayLoadListItems(const CPanel2D* pA, const CPanel2D* pB) {
    int32_t nA = pA->m_pPanel->GetAttribute("item_index", -1);
    int32_t nB = pB->m_pPanel->GetAttribute("item_index", -1);
    if (nA == nB) {
        return 0;
    }
    return (nA < nB) ? -1 : 1;
}

CPanoramaSymbolCtorOps::CPanoramaSymbolCtorOps(const char* pszName) {
    m_nId = g_pUISymbolEngine->MakeSymbol(pszName);
}

} // namespace panorama
