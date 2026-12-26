// src: RTTI (.?AVCDAC_UI_Settings_Panel@@ in client.dll)
//      disasm client.dll:0x20a7b0 (167 B) - recursive SetEnabled helper on a panel and its children

#include "source2/panorama_panel2d.h"

class CDAC_UI_Settings_Panel : public panorama::CPanel2D {
public:
    // src: client.dll:0x20a7b0; guess: name (third parameter is dead inside the body, passed as false on recursion)
    void SetChildEnabled(panorama::CPanel2D* pPanel, bool bEnabled, bool bRecursive);
};

void CDAC_UI_Settings_Panel::SetChildEnabled(panorama::CPanel2D* pPanel, bool bEnabled, bool bRecursive) {
    (void)bRecursive;
    pPanel->m_pPanel->SetEnabled(bEnabled);
    for (int i = 0; i < pPanel->m_pPanel->GetChildCount(); ++i) {
        panorama::IUIPanel* pChild = pPanel->m_pPanel->GetChild(i);
        SetChildEnabled(pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr, bEnabled, false);
    }
}
