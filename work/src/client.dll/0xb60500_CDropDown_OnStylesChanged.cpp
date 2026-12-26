// src: RTTI (.?AVCDAC_UI_SettingsEnumDropDown@@ inherits panorama::CDropDown; client.dll:0xb60500, 211 B);
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// guess: helper, member, and global names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern const char* g_pszDropDownMenuVisibleClass; // src: client.dll:0x104cdf8
extern void SetDropDownMenuVisible(CPanel2D* pMenu, bool bVisible); // src: client.dll:0xb5f960

class CDropDown : public CPanel2D {
public:
    void OnStylesChanged() override; // src: client.dll:0xb60500 (211 B)

    CPanel2D* GetDropDownMenu() {
        if (m_pDropDownMenu.m_Handle == g_InvalidPanelHandle) {
            return nullptr;
        }
        if (!g_pUIEngine) {
            return nullptr;
        }
        IUIPanel* pPanel = g_pUIEngine->GetPanelPtr(m_pDropDownMenu.m_Handle);
        if (pPanel) {
            return static_cast<CPanel2D*>(pPanel->ClientPtr());
        }
        m_pDropDownMenu.m_Handle = g_InvalidPanelHandle;
        return nullptr;
    }

    CPanelPtr<CPanel2D> m_pDropDownMenu; // +0x20
};
static_assert(offsetof(CDropDown, m_pDropDownMenu) == 0x20, "CDropDown::m_pDropDownMenu");

void CDropDown::OnStylesChanged() {
    if (m_pPanel->GetParent()) {
        m_pPanel->GetParent()->ClientPtr()->OnChildStylesChanged();
    }
    if (!m_pPanel->IsEnabled() && m_pPanel->HasClass(g_pszDropDownMenuVisibleClass)) {
        SetDropDownMenuVisible(GetDropDownMenu(), false);
    }
}

} // namespace panorama
