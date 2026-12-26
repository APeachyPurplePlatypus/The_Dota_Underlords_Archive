// src: RTTI (.?AVCContextMenu@panorama@@, vtable client.dll:0xcd0f58, client.dll:0xb64900, 119 B)
// guess: member names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include <stddef.h>
#include <stdint.h>

struct CUIEventType {
    uint16_t m_nValue;
};
extern CUIEventType g_EventContextMenu; // src: client.dll:0x104ce68

namespace panorama {

class CContextMenuOwned {
public:
    virtual ~CContextMenuOwned() = default;
};

class CContextMenu;
struct CEventDelegate;

struct IUIEngine {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45();
    virtual void UnregisterForUnhandledEvent(const CUIEventType& type, const CEventDelegate& del); // +0x170
};
extern IUIEngine* g_pUIEngine; // src: client.dll:0x1121670

class CPanel2D {
public:
    virtual ~CPanel2D(); // src: client.dll:0xaf5df0

    void* m_pUIPanel;  // +0x08
    uint64_t m_hPanel; // +0x10
    uint64_t m_nUnk18; // +0x18
};

class CContextMenu : public CPanel2D {
public:
    uint64_t m_nUnk20;            // +0x20
    uint64_t m_nUnk28;            // +0x28
    CContextMenuOwned* m_pOwned;  // +0x30

    void OnUnhandledEvent(); // src: client.dll:0xb65490
    ~CContextMenu() override;
};
static_assert(offsetof(CContextMenu, m_pOwned) == 0x30, "m_pOwned");

struct CEventDelegate {
    CContextMenu* m_pObj;
    void (CContextMenu::*m_pFn)();
    CEventDelegate(CContextMenu* pObj, void (CContextMenu::*pFn)())
        : m_pObj(pObj), m_pFn(pFn) {}
};
static_assert(sizeof(CEventDelegate) == 0x10, "CEventDelegate size");

CContextMenu::~CContextMenu() {
    if (g_pUIEngine) {
        CEventDelegate del(this, &CContextMenu::OnUnhandledEvent);
        CUIEventType ev = g_EventContextMenu;
        g_pUIEngine->UnregisterForUnhandledEvent(ev, del);
    }
    if (m_pOwned) {
        delete m_pOwned;
        m_pOwned = nullptr;
    }
}

} // namespace panorama
