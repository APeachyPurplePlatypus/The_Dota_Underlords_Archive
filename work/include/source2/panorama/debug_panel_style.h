#pragma once
// src: RTTI .?AVCDebugPanelStyle@panorama@@, vtable 0xcd6f90, allocation 0xb95670
#include "panel2d.h"
#include "panelptr.h"

namespace panorama {

// src: guess - event names inferred from the registered callbacks
extern CPanoramaSymbol g_SymPanelSelected; // src: client.dll:0x104ba00
extern CPanoramaSymbol g_SymStyleChanged;  // src: client.dll:0x104c150

// The existing destructor record identifies CPanel2D's destructor by this base name.
class CDebugPanelStyleBase : public CPanel2D {
public:
    CDebugPanelStyleBase(CPanel2D* pParent, const char* pchID);
    virtual ~CDebugPanelStyleBase(); // src: client.dll:0xaf5df0
};

class CDebugPanelStyle : public CDebugPanelStyleBase {
public:
    CDebugPanelStyle(CPanel2D* pParent, const char* pchID) : CDebugPanelStyleBase(pParent, pchID) {}

    // src: str - profiling scopes in client.dll
    void Build();                 // 0xb949e0
    void AppendElementStyles();   // 0xb933a0
    void AppendCascadeStyles();   // 0xb92600
    void AppendInheritedStyles(); // 0xb93680
    void AppendAnimations();      // 0xb92060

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

    CPanelPtr<CPanel2D> m_SelectedPanel;
};
static_assert(offsetof(CDebugPanelStyle, m_SelectedPanel) == 0x20, "Selected panel");
static_assert(sizeof(CDebugPanelStyle) == 0x28, "CDebugPanelStyle size");

} // namespace panorama
