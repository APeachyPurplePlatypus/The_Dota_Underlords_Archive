// src: RTTI (.?AVCDebugPanelStyle@panorama@@, vtable client.dll:0xcd6f90, dtor client.dll:0xb91cd0, 186 B);
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// guess: event handler and symbol names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_SymPanelSelected; // src: client.dll:0x104ba00
extern CPanoramaSymbol g_SymStyleChanged;  // src: client.dll:0x104c150

class CDebugPanelStyleBase : public CPanel2D {
public:
    CDebugPanelStyleBase(CPanel2D* pParent, const char* pchID);
    virtual ~CDebugPanelStyleBase(); // src: client.dll:0xaf5df0
};

class CDebugPanelStyle : public CDebugPanelStyleBase {
public:
    CDebugPanelStyle(CPanel2D* pParent, const char* pchID) : CDebugPanelStyleBase(pParent, pchID) {}

    void OnPanelSelected(const CPanelPtr<IUIPanel>& pPanel); // src: client.dll:0xb98110
    void OnStyleChanged(const CPanelPtr<IUIPanel>& pPanel);  // src: client.dll:0xb98010

    ~CDebugPanelStyle() override {
        if (g_pUIEngine) {
            g_pUIEngine->UnregisterForUnhandledEvent(
                g_SymPanelSelected,
                UtlMakeDelegate(this, &CDebugPanelStyle::OnPanelSelected));
        }
        if (g_pUIEngine) {
            g_pUIEngine->UnregisterForUnhandledEvent(
                g_SymStyleChanged,
                UtlMakeDelegate(this, &CDebugPanelStyle::OnStyleChanged));
        }
    }

    static void* operator new(size_t nSize);

    uint64_t m_nUnk20; // +0x20
};
static_assert(sizeof(CDebugPanelStyle) == 0x28, "CDebugPanelStyle size");

CDebugPanelStyle* CreateDebugPanelStyle(CPanel2D* pParent, const char* pchID) {
    return new CDebugPanelStyle(pParent, pchID);
}

} // namespace panorama
