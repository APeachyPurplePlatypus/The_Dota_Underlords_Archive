// src: RTTI - panorama::CDropDown slot 79 (vtable 0xccffd0), inherited by CDAC_UI_SettingsEnumDropDown.
// src: guess - apply the saved option ID and refresh the selection (client.dll:0xb602e0).
#include "source2/panorama/panel2d.h"
#include "source2/tier1/utlstring.h"

namespace panorama {

class CDropDownMenu : public CPanel2D {
public:
    CPanel2D* m_pOwnerDropDown;
    CPanel2D* m_pSelectedOption;
    bool m_bScrollToSelected;
};

class CDropDown : public CPanel2D {
public:
    virtual void ApplySavedSelection();
    void UpdateSelection(bool, bool); // src: guess - client.dll:0xb60a20

    CDropDownMenu* GetDropDownMenu()
    {
        if (m_pDropDownMenu.m_Handle == g_InvalidPanelHandle)
            return nullptr;
        if (!g_pUIEngine)
            return nullptr;
        IUIPanel* pMenu = g_pUIEngine->GetPanelPtr(m_pDropDownMenu.m_Handle);
        if (pMenu)
            return static_cast<CDropDownMenu*>(pMenu->ClientPtr());

        m_pDropDownMenu.m_Handle = g_InvalidPanelHandle;
        return nullptr;
    }

    CPanelPtr<CDropDownMenu> m_pDropDownMenu;
    CPanelPtr<CPanel2D> m_pOption;
    bool m_bPending;
    CUtlString m_strInitialSelection;
    CUtlString m_strSavedSelection;
};

static_assert(offsetof(CDropDown, m_strSavedSelection) == 0x40, "saved option ID");
static_assert(offsetof(CDropDownMenu, m_pSelectedOption) == 0x28, "selected option");

void CDropDown::ApplySavedSelection()
{
    const char* pchID = m_strSavedSelection.Access();
    if (pchID && *pchID) {
        CDropDownMenu* pMenu = GetDropDownMenu();
        IUIPanel* pChild = pMenu->m_pPanel->FindChild(pchID);
        if (pChild) {
            CPanel2D* pOption = static_cast<CPanel2D*>(pChild->ClientPtr());
            if (pOption)
                pMenu->m_pSelectedOption = pOption;
        }
        UpdateSelection(false, false);
    }
}

} // namespace panorama
