// src: RTTI (.?AVCDropDown@panorama@@, vtable client.dll:0xccffd0, dtor client.dll:0xb5e350, 203 B);
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// guess: member names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern void FreeUtlStringBuffer(void** ppData); // src: client.dll:0xaf4d00

struct CPanelUtlString {
    ~CPanelUtlString() {
        if (m_pData) {
            FreeUtlStringBuffer(&m_pData);
        }
    }
    void* m_pData;
};

class CDropDownBase : public CPanel2D {
public:
    CDropDownBase(CPanel2D* pParent, const char* pchID);
    virtual ~CDropDownBase(); // src: client.dll:0xaf5df0
};

class CDropDown : public CDropDownBase {
public:
    CDropDown(CPanel2D* pParent, const char* pchID) : CDropDownBase(pParent, pchID) {}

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

    ~CDropDown() override {
        if (m_pDropDownMenu.m_Handle != g_InvalidPanelHandle && g_pUIEngine) {
            IUIPanel* pPanel = g_pUIEngine->GetPanelPtr(m_pDropDownMenu.m_Handle);
            if (pPanel) {
                CPanel2D* pMenu = static_cast<CPanel2D*>(pPanel->ClientPtr());
                if (pMenu) {
                    delete pMenu;
                    m_pDropDownMenu.m_Handle = g_InvalidPanelHandle;
                }
            } else {
                m_pDropDownMenu.m_Handle = g_InvalidPanelHandle;
            }
        }
    }

    static void* operator new(size_t nSize);

    CPanelPtr<CPanel2D> m_pDropDownMenu;   // +0x20
    void* m_pUnk28;                        // +0x28
    void* m_pUnk30;                        // +0x30
    CPanelUtlString m_strInitialSelection; // +0x38
    CPanelUtlString m_strMenuClass;        // +0x40
};
static_assert(offsetof(CDropDown, m_pDropDownMenu) == 0x20, "CDropDown::m_pDropDownMenu");
static_assert(offsetof(CDropDown, m_strInitialSelection) == 0x38, "CDropDown::m_strInitialSelection");
static_assert(offsetof(CDropDown, m_strMenuClass) == 0x40, "CDropDown::m_strMenuClass");
static_assert(sizeof(CDropDown) == 0x48, "CDropDown size");

CDropDown* CreateDropDown(CPanel2D* pParent, const char* pchID) {
    return new CDropDown(pParent, pchID);
}

} // namespace panorama
