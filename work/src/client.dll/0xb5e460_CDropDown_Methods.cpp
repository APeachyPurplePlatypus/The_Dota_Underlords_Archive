// src: RTTI (.?AVCDropDown@panorama@@, .?AVCDropDownMenu@panorama@@,
//      .?AV?$CUIPanelEvent1@V?$CPanelPtr@VIUIPanel@panorama@@@panorama@@@panorama@@,
//      .?AV?$CUIEvent2@_NV?$CPanelPtr@VCPanel2D@panorama@@@panorama@@@panorama@@),
//      str "DropDownChild" @ client.dll:0xcd0538.
// panorama::CDropDown / CDropDownMenu methods:
//   CDropDown::AddOption (client.dll:0xb5e460, 416 B)
//   CDropDown::OnMenuEventD (client.dll:0xb5eec0, 570 B, 3 chunks)
//   CDropDown::OnMenuEventE (client.dll:0xb5f100, 482 B, 3 chunks)
//   CDropDownMenu::OnOptionEvent (client.dll:0xb5f380, 276 B, 3 chunks)
//   CDropDownMenu::CloseMenu (client.dll:0xb5f960, 381 B, 3 chunks)
//   CDropDown::OnInitializedFromLayout (client.dll:0xb5fdf0, 562 B, 3 chunks)
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include <float.h>

#include "include/panorama_dispatch_event.h"
#include "source2/client_settings_enum_dropdown.h"

namespace panorama {

extern CPanoramaSymbol g_symRowLabelType;         // src: client.dll:0x104ba6c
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

// guess: event descriptor name for client.dll:0x104c1e4 (CUIPanelEvent1<CPanelPtr<IUIPanel>>).
struct DropDownOptionEvent {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c1e4
    static CUIEventType s_EventType;   // src: client.dll:0x104c1e4
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, CPanelPtr<IUIPanel> arg0) {
        return new CUIPanelEvent1<CPanelPtr<IUIPanel>>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0);
    }
};

// client.dll:0xb5e460 (416 B)
void CDropDown::AddOption(CPanel2D* pOption) {
    if (m_pDropDownMenu.Get()) {
        CDropDownMenu* pMenu = m_pDropDownMenu.Get();
        pOption->m_pPanel->SetParent(pMenu ? pMenu->UIPanel() : nullptr);
        pOption->m_pPanel->SetSelectionPosition(FLT_MAX, FLT_MAX);
        pOption->m_pPanel->SetTabIndex(FLT_MAX);
        pOption->m_pPanel->AddClass("DropDownChild");
        CPanoramaSymbol symLabel = g_symRowLabelType;
        if (pOption->GetPanelType() == symLabel) {
            pOption->m_pPanel->SetAcceptsFocus(true);
            static_cast<CLabel*>(pOption)->m_bAllowTextSelection = false;
        }
        if (!pMenu->m_pSelectedOption) {
            pMenu->m_pSelectedOption = pOption;
        }
    } else {
        pOption->m_pPanel->SetParent(this ? UIPanel() : nullptr);
    }
}

// client.dll:0xb5eec0 (570 B, 3 chunks)
bool CDropDown::OnMenuEventD(const CPanelPtr<IUIPanel>& pPanel) {
    (void)pPanel;
    CPanel2D* pSelected = m_pDropDownMenu.Get()->m_pSelectedOption;
    CDropDownMenu* pMenu = m_pDropDownMenu.Get();
    int nIndex = !pSelected ? -1 : pMenu->m_pPanel->GetChildIndex(pSelected->UIPanel());
    if (nIndex + 1 < m_pDropDownMenu.Get()->m_pPanel->GetChildCount()) {
        IUIPanel* pNextPanel = m_pDropDownMenu.Get()->m_pPanel->GetChild(nIndex + 1);
        CPanel2D* pNext = pNextPanel ? static_cast<CPanel2D*>(pNextPanel->ClientPtr()) : nullptr;
        const char* pchID = pNext->m_pPanel->GetID();
        m_pDropDownMenu.Get()->SetSelected(pchID);
    }
    return true;
}

// client.dll:0xb5f100 (482 B, 3 chunks)
bool CDropDown::OnMenuEventE(const CPanelPtr<IUIPanel>& pPanel) {
    (void)pPanel;
    CPanel2D* pSelected = m_pDropDownMenu.Get()->m_pSelectedOption;
    CDropDownMenu* pMenu = m_pDropDownMenu.Get();
    if (pSelected) {
        int nIndex = pMenu->m_pPanel->GetChildIndex(pSelected->UIPanel());
        if (nIndex >= 1) {
            IUIPanel* pPrevPanel = m_pDropDownMenu.Get()->m_pPanel->GetChild(nIndex - 1);
            CPanel2D* pPrev = pPrevPanel ? static_cast<CPanel2D*>(pPrevPanel->ClientPtr()) : nullptr;
            const char* pchID = pPrev->m_pPanel->GetID();
            m_pDropDownMenu.Get()->SetSelected(pchID);
        }
    }
    return true;
}

// client.dll:0xb5f380 (276 B, 3 chunks)
bool CDropDownMenu::OnOptionEvent(const CPanelPtr<IUIPanel>& pPanel) {
    DispatchEvent(DropDownOptionEvent(), m_pOwnerDropDown, pPanel);
    return false;
}

// client.dll:0xb5f960 (381 B, 3 chunks)
void CDropDownMenu::CloseMenu(bool bSelected) {
    m_pPanel->RemoveClass(g_pszDropDownMenuVisibleClass);
    if (m_pOwnerDropDown->m_pPanel->IsEnabled()) {
        m_pOwnerDropDown->m_pPanel->SetFocus();
    }
    DispatchEvent(DropDownMenuClosed(), m_pOwnerDropDown, bSelected, m_pOwnerDropDown);
}

// client.dll:0xb5fdf0 (562 B, 3 chunks)
void CDropDown::OnInitializedFromLayout() {
    while (m_pPanel->GetChildCount() > 0) {
        CPanel2D* pChild = GetChild(0);
        pChild->m_pPanel->SetParent(nullptr);
        CDropDownMenu* pMenu = m_pDropDownMenu.Get();
        pChild->m_pPanel->SetParent(pMenu ? pMenu->UIPanel() : nullptr);
        pChild->m_pPanel->SetSelectionPosition(FLT_MAX, FLT_MAX);
        pChild->m_pPanel->SetTabIndex(FLT_MAX);
        pChild->m_pPanel->AddClass("DropDownChild");
        CPanoramaSymbol symLabel = g_symRowLabelType;
        if (pChild->GetPanelType() == symLabel) {
            pChild->m_pPanel->SetAcceptsFocus(true);
            static_cast<CLabel*>(pChild)->m_bAllowTextSelection = false;
        }
        if (!pMenu->m_pSelectedOption) {
            pMenu->m_pSelectedOption = pChild;
        }
    }
    if (!m_strInitialSelection.IsEmpty()) {
        const char* pchID = m_strInitialSelection.Get();
        CDropDownMenu* pMenu = m_pDropDownMenu.Get();
        IUIPanel* pChildPanel = pMenu->m_pPanel->FindChild(pchID);
        if (pChildPanel) {
            CPanel2D* pChild = static_cast<CPanel2D*>(pChildPanel->ClientPtr());
            if (pChild) {
                pMenu->m_pSelectedOption = pChild;
            }
        }
        m_strSavedSelection = m_strInitialSelection;
        m_strInitialSelection = nullptr;
    }
    UpdateSelection(true, false);
}

} // namespace panorama
