// src: RTTI (.?AVCDropDown@panorama@@, .?AVCDropDownMenu@panorama@@,
//      .?AV?$CUIEvent2@_NV?$CPanelPtr@VCPanel2D@panorama@@@panorama@@@panorama@@).
// panorama::CDropDown / CDropDownMenu selection methods:
//   CDropDownMenu::OnShow (client.dll:0xb603a0, 340 B, 5 chunks)
//   CDropDownMenu::SetSelected (client.dll:0xb607f0, 354 B, 3 chunks)
//   CDropDown::SetSelected (client.dll:0xb60960, 187 B)
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_dispatch_event.h"
#include "source2/client_settings_enum_dropdown.h"

namespace panorama {

extern const char* g_pszDropDownMenuVisibleClass; // src: client.dll:0x104cdf8

struct DropDownMenuClosed {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104cde4
    static CUIEventType s_EventType;   // src: client.dll:0x104cde4
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool arg0, CPanel2D* pArg1) {
        CPanelPtr<CPanel2D> arg1;
        IUIPanel* pUIPanel = pArg1 ? pArg1->UIPanel() : nullptr;
        if (pUIPanel)
            arg1.m_Handle = UIEngine()->GetPanelHandle(pUIPanel);
        else
            arg1.m_Handle = g_InvalidPanelHandle;
        return new CUIEvent2<bool, CPanelPtr<CPanel2D>>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0, arg1);
    }
};

// client.dll:0xb607f0 (354 B, 3 chunks)
void CDropDownMenu::SetSelected(const char* pchID) {
    IUIPanel* pChildPanel = m_pPanel->FindChild(pchID);
    if (pChildPanel) {
        CPanel2D* pChild = static_cast<CPanel2D*>(pChildPanel->ClientPtr());
        if (pChild)
            m_pSelectedOption = pChild;
    }
    DispatchEvent(DropDownMenuClosed(), m_pOwnerDropDown, true, m_pOwnerDropDown);
}

// client.dll:0xb60960 (187 B)
void CDropDown::SetSelected(const char* pchID, bool bSuppressEvent) {
    CDropDownMenu* pMenu = m_pDropDownMenu.Get();
    IUIPanel* pChildPanel = pMenu->m_pPanel->FindChild(pchID);
    if (pChildPanel) {
        CPanel2D* pChild = static_cast<CPanel2D*>(pChildPanel->ClientPtr());
        if (pChild)
            pMenu->m_pSelectedOption = pChild;
    }
    UpdateSelection(!bSuppressEvent, false);
}

// client.dll:0xb603a0 (340 B, 5 chunks)
void CDropDownMenu::OnShow() {
    CDropDown* pOwner = static_cast<CDropDown*>(m_pOwnerDropDown);
    if (!pOwner->m_strSavedSelection.IsEmpty()) {
        pOwner->SetSelected(pOwner->m_strSavedSelection.Get(), true);
    }
    m_pPanel->InvalidateSizeAndPosition();
    m_bScrollToSelected = true;
    if (m_pOwnerDropDown) {
        const char* pchNamespace = m_pOwnerDropDown->m_pPanel->GetInputNamespace();
        m_pPanel->SetInputNamespace(pchNamespace);
    }
    m_pPanel->AddClass(g_pszDropDownMenuVisibleClass);
    if (m_pSelectedOption && m_pSelectedOption->m_pPanel->IsVisible()) {
        m_pSelectedOption->m_pPanel->SetFocus();
    } else {
        m_pPanel->SetFocus();
    }
}

} // namespace panorama
