// src: class from RTTI (.?AVCDebugLayout@panorama@@); method names are guesses.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_debug_layout.h"

namespace panorama {

// client.dll:0xb88270
void CDebugLayout::SetRowSearchClass(int eMatch, CPanel2D* pRow) {
    static CPanoramaSymbol s_symNoSearch("");
    static CPanoramaSymbol s_symSearch("search");
    static CPanoramaSymbol s_symMatches("MatchesSearch");
    static CPanoramaSymbol s_symDoesntMatch("DoesntMatchSearch");

    if (eMatch == k_SearchMatch_NoSearch)
        pRow->m_pPanel->SwitchClass(s_symSearch, s_symNoSearch);
    else if (eMatch == k_SearchMatch_Yes)
        pRow->m_pPanel->SwitchClass(s_symSearch, s_symMatches);
    else
        pRow->m_pPanel->SwitchClass(s_symSearch, s_symDoesntMatch);
}

} // namespace panorama
