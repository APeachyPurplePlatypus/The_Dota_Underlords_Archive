// src: RTTI .?AVCDropDown@panorama@@ (vtable client.dll:0xccffd0); str "%sDropDownMenu" (client.dll:0xb5dcf0)
// Recipe: panorama area, 14.29.30148 valve /Ob3 /fp:fast.
#include "source2/client_settings_enum_dropdown.h"
#include "source2/tier1/fmtstr.h"

namespace panorama {

extern CPanoramaSymbol g_symPanelType_CDropDown; // src: client.dll:0x104cdf0
extern CPanoramaSymbol g_Event_Activated;        // src: client.dll:0x104c120 "Activated"
extern CPanoramaSymbol g_symDropDownEventB;      // src: client.dll:0x104cde4; guess: name
extern CPanoramaSymbol g_symDropDownEventC;      // src: client.dll:0x104c1a4; guess: name
extern CPanoramaSymbol g_symDropDownEventD;      // src: client.dll:0x104cde8; guess: name
extern CPanoramaSymbol g_symDropDownEventE;      // src: client.dll:0x104cdec; guess: name

// client.dll:0xb5dcf0
CDropDown::CDropDown(CPanel2D* pParent, const char* pchPanelID) : CPanel2D(pParent, pchPanelID) {
    m_bPending = false;
    m_pOption.SetClient<CPanel2D>(nullptr);
    m_pPanel->SetAcceptsFocus(true);

    bool bHasID = pchPanelID && pchPanelID[0];
    m_pDropDownMenu.SetClient(new CDropDownMenu(this, bHasID ? CFmtStr("%sDropDownMenu", pchPanelID).Access() : nullptr));
    m_pDropDownMenu.Get()->m_pPanel->SetChildFocusOnHover(true);

    if (!UIEngine()->HaveEventHandlersRegisteredForType(g_symPanelType_CDropDown)) {
        if (UIEngine())
            UIEngine()->RegisterPanelTypeEventHandler(g_Event_Activated, g_symPanelType_CDropDown, UtlMakeDelegate((CDropDown*)nullptr, &CDropDown::OnDropDownHidden), false);
        if (UIEngine())
            UIEngine()->RegisterPanelTypeEventHandler(g_symDropDownEventB, g_symPanelType_CDropDown, UtlMakeDelegate((CDropDown*)nullptr, &CDropDown::OnMenuEventB), false);
        if (UIEngine())
            UIEngine()->RegisterPanelTypeEventHandler(g_symDropDownEventC, g_symPanelType_CDropDown, UtlMakeDelegate((CDropDown*)nullptr, &CDropDown::OnMenuEventC), false);
        if (UIEngine())
            UIEngine()->RegisterPanelTypeEventHandler(g_symDropDownEventD, g_symPanelType_CDropDown, UtlMakeDelegate((CDropDown*)nullptr, &CDropDown::OnMenuEventD), false);
        if (UIEngine())
            UIEngine()->RegisterPanelTypeEventHandler(g_symDropDownEventE, g_symPanelType_CDropDown, UtlMakeDelegate((CDropDown*)nullptr, &CDropDown::OnMenuEventE), false);
    }
}

} // namespace panorama
