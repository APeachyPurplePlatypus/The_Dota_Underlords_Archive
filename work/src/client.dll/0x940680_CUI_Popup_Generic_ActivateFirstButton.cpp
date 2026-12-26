// src: RTTI (.?AVCUI_Popup_Generic@@ neighbor client.dll:0x93fe00);
//      str "ButtonContainer" @ client.dll:0xebdd80, str "onactivate" @ client.dll:0xebe120;
//      disasm client.dll:0x940680 (189 B).
// src: guess - ActivateFirstButton (finds ButtonContainer child 0 and dispatches onactivate if enabled).
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include "source2/panorama_panel2d.h"

static inline void DispatchPanelEventByName(panorama::CPanel2D* pPanel, panorama::CPanoramaSymbol symEvent) {
    pPanel->m_pPanel->DispatchPanelEvent(symEvent);
}

class CUI_Popup_Generic : public panorama::CPanel2D {
public:
    bool ActivateFirstButton(); // src: guess - client.dll:0x940680
};

// client.dll:0x940680 (189 B)
bool CUI_Popup_Generic::ActivateFirstButton() {
    panorama::IUIPanel* pContainerPanel = m_pPanel->FindChildInLayoutFile("ButtonContainer");
    panorama::CPanel2D* pContainer = pContainerPanel ? static_cast<panorama::CPanel2D*>(pContainerPanel->ClientPtr()) : nullptr;
    if (pContainer->m_pPanel->GetChildCount() > 0) {
        panorama::IUIPanel* pButtonPanel = pContainer->m_pPanel->GetChild(0);
        panorama::CPanel2D* pButton = pButtonPanel ? static_cast<panorama::CPanel2D*>(pButtonPanel->ClientPtr()) : nullptr;
        if (pButton->m_pPanel->IsEnabled()) {
            DispatchPanelEventByName(pButton, "onactivate");
            return true;
        }
    }
    return false;
}
