// src: RTTI (.?AVCDropDown@panorama@@; client.dll:0xb5e660, 392 B);
//      str "initialselection", "menuclass";
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// guess: method name (BSetProperty) and member names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

struct CPanelUtlString {
    void Set(const char* pchValue); // src: client.dll:0xbf6550
    void* m_pData;
};

class CDropDown : public CPanel2D {
public:
    bool BSetProperty(CPanoramaSymbol symName, const char* pchValue); // src: client.dll:0xb5e660 (392 B)
    bool BaseBSetProperty(CPanoramaSymbol symName, const char* pchValue); // src: client.dll:0xaf6260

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

    CPanelPtr<CPanel2D> m_pDropDownMenu;   // +0x20
    void* m_pUnk28;                        // +0x28
    void* m_pUnk30;                        // +0x30
    CPanelUtlString m_strInitialSelection; // +0x38
};
static_assert(offsetof(CDropDown, m_pDropDownMenu) == 0x20, "CDropDown::m_pDropDownMenu");
static_assert(offsetof(CDropDown, m_strInitialSelection) == 0x38, "CDropDown::m_strInitialSelection");

bool CDropDown::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symInitialSelection("initialselection");
    if (symName == s_symInitialSelection) {
        m_strInitialSelection.Set(pchValue);
        return true;
    }

    static CPanoramaSymbol s_symMenuClass("menuclass");
    if (symName == s_symMenuClass) {
        GetDropDownMenu()->m_pPanel->AddClasses(pchValue);
        return true;
    }

    return BaseBSetProperty(symName, pchValue);
}

} // namespace panorama
