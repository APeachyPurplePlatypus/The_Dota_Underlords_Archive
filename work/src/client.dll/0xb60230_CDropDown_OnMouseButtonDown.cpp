// src: RTTI - panorama::CDropDown, inherited by CDAC_UI_SettingsEnumDropDown.
// client.dll vtable entry 0xcd0040, CPanel2D slot 14. The pending flag
// is consumed by the related-panel check at 0xb5fd90.
#include "source2/panorama/panel2d.h"

namespace panorama {

extern const char* g_pszDropDownMenuVisibleClass; // src: client.dll:0x104cdf8
extern void SetDropDownMenuVisible(CPanel2D* pMenu, bool bVisible); // src: client.dll:0xb5f960

class CDropDown : public CPanel2D {
public:
    bool OnMouseButtonDown(const MouseData_t& code) override;

    CPanel2D* GetDropDownMenu() {
        if (m_pDropDownMenu.m_Handle == g_InvalidPanelHandle || !g_pUIEngine)
            return nullptr;

        IUIPanel* pMenu = g_pUIEngine->GetPanelPtr(m_pDropDownMenu.m_Handle);
        if (pMenu)
            return static_cast<CPanel2D*>(pMenu->ClientPtr());

        m_pDropDownMenu.m_Handle = g_InvalidPanelHandle;
        return nullptr;
    }

    CPanelPtr<CPanel2D> m_pDropDownMenu;
    void* m_pUnk28; // As in CDropDown::BSetProperty, type unresolved.
    bool m_bPending; // src: guess - menu was dismissed on button down
};
static_assert(offsetof(CDropDown, m_pDropDownMenu) == 0x20, "drop-down menu");
static_assert(offsetof(CDropDown, m_bPending) == 0x30, "pending flag");

bool CDropDown::OnMouseButtonDown(const MouseData_t&) {
    if (m_pPanel->HasClass(g_pszDropDownMenuVisibleClass)) {
        SetDropDownMenuVisible(GetDropDownMenu(), false);
        m_pPanel->SetFocus();
        m_bPending = true;
        return true;
    }
    m_bPending = false;
    return false;
}

} // namespace panorama
