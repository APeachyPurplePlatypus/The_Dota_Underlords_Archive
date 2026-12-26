// src: RTTI (.?AVCDebugPanelComputed@panorama@@, vtable client.dll:0xcd66d0, dtor client.dll:0xb8e3e0, 144 B);
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// guess: member names and event handler name.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_SymPanelSelected; // src: client.dll:0x104ba00

class CUIScheduledEventHandle {
public:
    void Cancel(); // src: client.dll:0xb63aa0
    ~CUIScheduledEventHandle() { Cancel(); }

    uint64_t m_nData[5];
};
static_assert(sizeof(CUIScheduledEventHandle) == 0x28, "CUIScheduledEventHandle size");

class CDebugComputedList {
public:
    ~CDebugComputedList(); // src: client.dll:0x123b40

    uint64_t m_nData[5];
};
static_assert(sizeof(CDebugComputedList) == 0x28, "CDebugComputedList size");

class CDebugPanelComputedBase : public CPanel2D {
public:
    CDebugPanelComputedBase(CPanel2D* pParent, const char* pchID);
    virtual ~CDebugPanelComputedBase(); // src: client.dll:0xaf5df0
};

class CDebugPanelComputed : public CDebugPanelComputedBase {
public:
    CDebugPanelComputed(CPanel2D* pParent, const char* pchID) : CDebugPanelComputedBase(pParent, pchID) {}

    void OnPanelSelected(const CPanelPtr<IUIPanel>& pPanel); // src: client.dll:0xb91110

    ~CDebugPanelComputed() override {
        if (g_pUIEngine) {
            g_pUIEngine->UnregisterForUnhandledEvent(
                g_SymPanelSelected,
                UtlMakeDelegate(this, &CDebugPanelComputed::OnPanelSelected));
        }
    }

    static void* operator new(size_t nSize);

    uint64_t m_nUnk20;                        // +0x20
    CUIScheduledEventHandle m_hRefreshEvent;  // +0x28..+0x50
    CDebugComputedList m_listEntries;         // +0x50..+0x78
    uint64_t m_nRest[0x18];                   // +0x78..+0x138
};
static_assert(offsetof(CDebugPanelComputed, m_hRefreshEvent) == 0x28, "CDebugPanelComputed::m_hRefreshEvent");
static_assert(offsetof(CDebugPanelComputed, m_listEntries) == 0x50, "CDebugPanelComputed::m_listEntries");
static_assert(sizeof(CDebugPanelComputed) == 0x138, "CDebugPanelComputed size");

CDebugPanelComputed* CreateDebugPanelComputed(CPanel2D* pParent, const char* pchID) {
    return new CDebugPanelComputed(pParent, pchID);
}

} // namespace panorama
