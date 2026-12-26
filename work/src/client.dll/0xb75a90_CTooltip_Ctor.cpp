// src: RTTI (.?AVCTooltip@panorama@@, vtable client.dll:0xcd3060, client.dll:0xb75a90, 120 B)
// guess: member names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include <stddef.h>
#include <stdint.h>

struct CUIEventType {
    uint16_t m_nValue;
};
extern CUIEventType g_EventTooltip; // src: client.dll:0x104cf70

#pragma pack(push, 4)
struct CPanelHandle {
    uint64_t m_Value;
    CPanelHandle();
};
#pragma pack(pop)
extern CPanelHandle g_InvalidPanelHandle; // src: client.dll:0x1052a50
inline CPanelHandle::CPanelHandle() : m_Value(g_InvalidPanelHandle.m_Value) {}

namespace panorama {

class CTooltip;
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
    virtual void v44();
    virtual void RegisterForUnhandledEvent(const CUIEventType& type, const CEventDelegate& del); // +0x168
};
extern IUIEngine* g_pUIEngine; // src: client.dll:0x1121670

class IUIPanel;

class CPanel2D {
public:
    CPanel2D(IUIPanel* pParent, const char* pchID); // src: client.dll:0xaf5d30
    virtual ~CPanel2D();

    IUIPanel* m_pUIPanel;  // +0x08
    CPanelHandle m_hSelf;  // +0x10
    uint64_t m_nUnk18;     // +0x18
};

class CTooltip : public CPanel2D {
public:
    bool m_bUnk20;            // +0x20
    bool m_bUnk21;            // +0x21
    uint16_t m_nPad22;        // +0x22
    CPanelHandle m_hPanel;    // +0x24

    void SetVisible(bool bVisible); // src: client.dll:0xb763d0
    void OnUnhandledEvent();        // src: client.dll:0xb760d0
    CTooltip(IUIPanel* pParent, const char* pchID);
};
static_assert(offsetof(CTooltip, m_hPanel) == 0x24, "m_hPanel");

struct CEventDelegate {
    CTooltip* m_pObj;
    void (CTooltip::*m_pFn)();
    CEventDelegate(CTooltip* pObj, void (CTooltip::*pFn)())
        : m_pObj(pObj), m_pFn(pFn) {}
};
static_assert(sizeof(CEventDelegate) == 0x10, "CEventDelegate size");

CTooltip::CTooltip(IUIPanel* pParent, const char* pchID)
    : CPanel2D(pParent, pchID)
    , m_hPanel() {
    m_bUnk20 = false;
    m_bUnk21 = false;
    SetVisible(false);
    if (g_pUIEngine) {
        CEventDelegate del(this, &CTooltip::OnUnhandledEvent);
        CUIEventType ev = g_EventTooltip;
        g_pUIEngine->RegisterForUnhandledEvent(ev, del);
    }
}

} // namespace panorama
