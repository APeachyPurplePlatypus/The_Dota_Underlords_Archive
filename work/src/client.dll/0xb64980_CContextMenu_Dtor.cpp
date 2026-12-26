// src: RTTI (.?AVCContextMenu@panorama@@, vtable client.dll:0xcd0f58, dtor client.dll:0xb64980, 153 B);
//      uses canonical source2/panorama/panel2d.h, iuiengine.h, iuipanel.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_SymContextMenuDismiss; // src: client.dll:0x104ce68

class CContextMenuBase : public CPanel2D {
public:
    CContextMenuBase(CPanel2D* pParent, const char* pchID);
    virtual ~CContextMenuBase(); // src: client.dll:0xaf5df0
};

class CContextMenu : public CContextMenuBase {
public:
    CContextMenu(CPanel2D* pParent, const char* pchID) : CContextMenuBase(pParent, pchID) {}
    void OnUnhandledEvent(const CPanelPtr<IUIPanel>& pPanel); // src: client.dll:0xb65490
    ~CContextMenu() override {
        if (g_pUIEngine) {
            g_pUIEngine->UnregisterForUnhandledEvent(
                g_SymContextMenuDismiss,
                UtlMakeDelegate(this, &CContextMenu::OnUnhandledEvent));
        }
        if (m_pSubMenu) {
            delete m_pSubMenu;
            m_pSubMenu = nullptr;
        }
    }
    static void* operator new(size_t nSize);

    uint64_t m_nMenuState;    // +0x20
    uint64_t m_nMenuFlags;    // +0x28
    IUIPanel* m_pSubMenu;     // +0x30
    uint64_t m_nItemCount;    // +0x38
    uint64_t m_nActiveItem;   // +0x40
};
static_assert(offsetof(CContextMenu, m_pSubMenu) == 0x30, "CContextMenu::m_pSubMenu");
static_assert(sizeof(CContextMenu) == 0x48, "CContextMenu size");

CContextMenu* CreateContextMenu(CPanel2D* pParent, const char* pchID) {
    return new CContextMenu(pParent, pchID);
}

} // namespace panorama
