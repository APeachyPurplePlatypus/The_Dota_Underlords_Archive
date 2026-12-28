// src: RTTI (.?AVCDropDown@panorama@@, .?AVCDropDownMenu@panorama@@); client.dll:0xb60670 (373 B, 3 chunks).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <string.h>
#include "source2/panorama/dropdown.h"

namespace panorama {

// client.dll:0xb60670 (373 B, 3 chunks)
void CDropDown::RemoveOption(const char* pchID) {
    CDropDownMenu* pMenu = m_pDropDownMenu.Get();
    CPanel2D* pOption = nullptr;
    for (int i = 0; i < pMenu->GetChildCount(); i++) {
        CPanel2D* pChild = pMenu->GetChild(i);
        if (strcmp(pChild->m_pPanel->GetID(), pchID) == 0) {
            pOption = pChild;
            break;
        }
    }
    if (pOption) {
        bool bWasSelected = (pOption == pMenu->m_pSelectedOption);
        delete pOption;
        if (bWasSelected) {
            pMenu->m_pSelectedOption = (pMenu->GetChildCount() > 0) ? pMenu->GetChild(0) : nullptr;
        }
    }
    UpdateSelection(false, false);
}

} // namespace panorama
