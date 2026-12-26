// src: RTTI (.?AVCDAC_UI_SettingsEnumDropDown@@ inherits panorama::CDropDown; client.dll:0xb60030, 225 B);
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// guess: member name (m_pDropDownMenu).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

class CDropDown : public CPanel2D {
public:
    void OnLayoutTraverse(float flFinalWidth, float flFinalHeight) override; // src: client.dll:0xb60030 (225 B)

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

void CDropDown::OnLayoutTraverse(float flFinalWidth, float flFinalHeight) {
    m_pPanel->OnLayoutTraverse(flFinalWidth, flFinalHeight);
    if (GetDropDownMenu()) {
        GetDropDownMenu()->m_pPanel->InvalidatePosition();
    }
}

} // namespace panorama
