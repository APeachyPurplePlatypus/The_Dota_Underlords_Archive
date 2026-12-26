// src: class from RTTI (.?AVCDebugLayout@panorama@@); method names are guesses.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_debug_layout.h"

__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSearch); // src: imp:tier0.dll

namespace panorama {

// client.dll:0xb8b6f0
int CDebugLayout::MatchSearchText(CPanel2D* pInspectedPanel) {
    if (m_sSearchText.IsEmpty())
        return k_SearchMatch_NoSearch;

    if (pInspectedPanel->m_pPanel->GetID() && V_stristr_fast(pInspectedPanel->m_pPanel->GetID(), m_sSearchText))
        return k_SearchMatch_Yes;
    if (V_stristr_fast(pInspectedPanel->GetPanelType().String(), m_sSearchText))
        return k_SearchMatch_Yes;

    const CUtlVector<CPanoramaSymbol>& vecClasses = pInspectedPanel->m_pPanel->GetClasses();
    for (int i = 0; i < vecClasses.Count(); i++) {
        if (V_stristr_fast(vecClasses[i].String(), m_sSearchText))
            return k_SearchMatch_Yes;
    }
    return k_SearchMatch_No;
}

} // namespace panorama
