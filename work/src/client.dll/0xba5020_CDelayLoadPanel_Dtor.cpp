// src: RTTI (.?AVCDelayLoadPanel@panorama@@, client.dll:0xba5020, 142 B);
//      uses canonical source2/panorama/panel2d.h and <functional>.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <functional>

#include "source2/panorama/panel2d.h"

namespace panorama {

class CDelayLoadPanelBase : public CPanel2D {
public:
    CDelayLoadPanelBase(CPanel2D* pParent, const char* pchID);
    virtual ~CDelayLoadPanelBase(); // src: client.dll:0xaf5df0
};

class CDelayLoadPanel : public CDelayLoadPanelBase {
public:
    CDelayLoadPanel(CPanel2D* pParent, const char* pchID) : CDelayLoadPanelBase(pParent, pchID) {}
    ~CDelayLoadPanel() override {} // src: RTTI (.?AVCDelayLoadPanel@panorama@@, client.dll:0xba5020, 142 B)
    static void* operator new(size_t nSize);

    std::function<void()> m_fnOnLoad;   // +0x20..+0x60
    std::function<void()> m_fnOnUnload; // +0x60..+0xa0
    uint64_t m_nLoadState;              // +0xa0
    uint64_t m_nLoadPriority;           // +0xa8
    bool m_bLoaded;                     // +0xb0
};
static_assert(offsetof(CDelayLoadPanel, m_fnOnLoad) == 0x20, "CDelayLoadPanel::m_fnOnLoad");
static_assert(offsetof(CDelayLoadPanel, m_fnOnUnload) == 0x60, "CDelayLoadPanel::m_fnOnUnload");
static_assert(sizeof(CDelayLoadPanel) == 0xb8, "CDelayLoadPanel size");

CDelayLoadPanel* CreateDelayLoadPanel(CPanel2D* pParent, const char* pchID) {
    return new CDelayLoadPanel(pParent, pchID);
}

} // namespace panorama
