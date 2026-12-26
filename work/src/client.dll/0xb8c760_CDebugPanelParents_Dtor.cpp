// src: RTTI (.?AVCDebugPanelParents@panorama@@, vtable client.dll:0xcd5ee0, dtor client.dll:0xb8c760, 250 B);
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// guess: event handler and symbol names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_SymPanelSelected;   // src: client.dll:0x104ba00
extern CPanoramaSymbol g_SymPanelRemoved;    // src: client.dll:0x104c14c
extern CPanoramaSymbol g_SymPanelChanged;    // src: client.dll:0x104c148

class CDebugPanelParentsBase : public CPanel2D {
public:
    CDebugPanelParentsBase(CPanel2D* pParent, const char* pchID);
    virtual ~CDebugPanelParentsBase(); // src: client.dll:0xaf5df0
};

class CDebugPanelParents : public CDebugPanelParentsBase {
public:
    CDebugPanelParents(CPanel2D* pParent, const char* pchID) : CDebugPanelParentsBase(pParent, pchID) {}

    void OnPanelSelected(const CPanelPtr<IUIPanel>& pPanel); // src: client.dll:0xb8ce10
    void OnPanelRemoved(const CPanelPtr<IUIPanel>& pPanel);  // src: client.dll:0xb8cd10 (ICF)
    void OnPanelChanged(const CPanelPtr<IUIPanel>& pPanel);  // src: client.dll:0xb8cd10 (ICF)

    ~CDebugPanelParents() override {
        if (g_pUIEngine) {
            g_pUIEngine->UnregisterForUnhandledEvent(
                g_SymPanelSelected,
                UtlMakeDelegate(this, &CDebugPanelParents::OnPanelSelected));
        }
        if (g_pUIEngine) {
            g_pUIEngine->UnregisterForUnhandledEvent(
                g_SymPanelRemoved,
                UtlMakeDelegate(this, &CDebugPanelParents::OnPanelRemoved));
        }
        if (g_pUIEngine) {
            g_pUIEngine->UnregisterForUnhandledEvent(
                g_SymPanelChanged,
                UtlMakeDelegate(this, &CDebugPanelParents::OnPanelChanged));
        }
    }

    static void* operator new(size_t nSize);

    uint64_t m_nUnk20; // +0x20
    uint64_t m_nUnk28; // +0x28
};
static_assert(sizeof(CDebugPanelParents) == 0x30, "CDebugPanelParents size");

CDebugPanelParents* CreateDebugPanelParents(CPanel2D* pParent, const char* pchID) {
    return new CDebugPanelParents(pParent, pchID);
}

} // namespace panorama
