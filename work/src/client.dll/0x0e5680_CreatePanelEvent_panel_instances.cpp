// client.dll: panel-event factories (CUIPanelEventN variants), one per shipped function: new panorama::CUIPanelEventN<args>(event type, target panel handle, args)
// src: RTTI panorama::CUIPanelEvent1 / CUIPanelEvent2 / CUIPanelEvent3 (vtables ??_7?$CUIPanelEventN@...@panorama@@6B@), base panorama::CUIEventBase
// guess: member layout of the templates (one member per argument, in order) and the slot count of IUIEvent/CUIEventBase
#include <stddef.h>
#include <stdint.h>

struct IMemAlloc {
    virtual void v0();
    virtual void* Alloc(size_t nSize);
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

inline void* operator new(size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}

#pragma pack(push, 4)
struct CPanelHandle {
    uint64_t m_Value;

    CPanelHandle();
    CPanelHandle& operator=(const CPanelHandle& rhs) {
        m_Value = rhs.m_Value;
        return *this;
    }
};
#pragma pack(pop)

extern CPanelHandle g_InvalidPanelHandle; // src: client.dll:0x1052a50

inline CPanelHandle::CPanelHandle()
    : m_Value(g_InvalidPanelHandle.m_Value)
{}

struct CUIEventType {
    uint16_t m_nValue;
    CUIEventType() : m_nValue(0xFFFF) {}
};

extern CUIEventType s_EventType; // src: per-event static in client.dll .data (e.g., 0x10a8a94)

struct IUIPanel {
    virtual void* GetTarget(); // slot 0
};

struct IUIContext {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual IUIPanel* GetPanel(); // slot 7 (+0x38)
};

struct IUIEngine {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33();
    virtual CPanelHandle GetPanelHandle(void* pPanel); // slot 34 (+0x110)
};

extern IUIEngine* g_pUIEngine; // src: client.dll:0x1121670

namespace panorama {

// src: RTTI .?AVIUIEvent@panorama@@
class IUIEvent {
public:
    virtual void f0() = 0;
    virtual void f1() = 0;
    virtual void f2() = 0;
    virtual void f3() = 0;
    virtual void f4() = 0;
    virtual void f5() = 0;
};

// src: RTTI .?AVCUIEventBase@panorama@@ (vtable client.dll:0xcbd5b0)
class CUIEventBase : public IUIEvent {
public:
    CUIEventType m_EventType;
    CPanelHandle m_PanelHandle;

    CUIEventBase(CUIEventType eventType, void* pTarget) {
        m_EventType = eventType;
        if (pTarget) {
            m_PanelHandle = g_pUIEngine->GetPanelHandle(pTarget);
        } else {
            m_PanelHandle = g_InvalidPanelHandle;
        }
    }

    virtual void f0() override;
    virtual void f1() override;
    virtual void f2() override;
    virtual void f3() override;
    virtual void f4() override;
};




template <class A0> class CUIPanelEvent1 : public CUIEventBase { public: A0 m_a0; CUIPanelEvent1(CUIEventType eventType, void* pTarget, A0 a0) : CUIEventBase(eventType, pTarget), m_a0(a0) {} virtual void f5(); };
template <class A0, class A1> class CUIPanelEvent2 : public CUIEventBase { public: A0 m_a0; A1 m_a1; CUIPanelEvent2(CUIEventType eventType, void* pTarget, A0 a0, A1 a1) : CUIEventBase(eventType, pTarget), m_a0(a0), m_a1(a1) {} virtual void f5(); };
template <class A0, class A1, class A2> class CUIPanelEvent3 : public CUIEventBase { public: A0 m_a0; A1 m_a1; A2 m_a2; CUIPanelEvent3(CUIEventType eventType, void* pTarget, A0 a0, A1 a1, A2 a2) : CUIEventBase(eventType, pTarget), m_a0(a0), m_a1(a1), m_a2(a2) {} virtual void f5(); };
enum ScrollBehavior_t : unsigned char { SCROLL_BEHAVIOR_UNKNOWN };
}
class CUI_Page;
extern CUIEventType g_EventType_104ce20; // src: client.dll .data 0x104ce20
extern CUIEventType g_EventType_10a8b04; // src: client.dll .data 0x10a8b04
extern CUIEventType g_EventType_10a95bc; // src: client.dll .data 0x10a95bc
extern CUIEventType g_EventType_10c9c14; // src: client.dll .data 0x10c9c14
extern CUIEventType g_EventType_10c9cd4; // src: client.dll .data 0x10c9cd4
extern CUIEventType g_EventType_10c9ce0; // src: client.dll .data 0x10c9ce0
// src: FUN_0e5680, RTTI panorama::CUIPanelEvent1<unsigned long long>
panorama::CUIPanelEvent1<unsigned long long>* CreatePanelEvent_0e5680(IUIPanel* pPanel, unsigned long long a0) {
    return new panorama::CUIPanelEvent1<unsigned long long>(g_EventType_10a8b04, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_0f29e0, RTTI panorama::CUIPanelEvent3<int, panorama::ScrollBehavior_t, bool>
panorama::CUIPanelEvent3<int, panorama::ScrollBehavior_t, bool>* CreatePanelEvent_0f29e0(IUIPanel* pPanel, int a0, panorama::ScrollBehavior_t a1, bool a2) {
    return new panorama::CUIPanelEvent3<int, panorama::ScrollBehavior_t, bool>(g_EventType_104ce20, pPanel ? pPanel->GetTarget() : nullptr, a0, a1, a2);
}
// src: FUN_13bec0, RTTI panorama::CUIPanelEvent2<int, int>
panorama::CUIPanelEvent2<int, int>* CreatePanelEvent_13bec0(IUIPanel* pPanel, int a0, int a1) {
    return new panorama::CUIPanelEvent2<int, int>(g_EventType_10a95bc, pPanel ? pPanel->GetTarget() : nullptr, a0, a1);
}
// src: FUN_93cae0, RTTI panorama::CUIPanelEvent2<CUI_Page*, CUI_Page*>
panorama::CUIPanelEvent2<CUI_Page*, CUI_Page*>* CreatePanelEvent_93cae0(IUIPanel* pPanel, CUI_Page* a0, CUI_Page* a1) {
    return new panorama::CUIPanelEvent2<CUI_Page*, CUI_Page*>(g_EventType_10c9ce0, pPanel ? pPanel->GetTarget() : nullptr, a0, a1);
}
// src: FUN_93cc50, RTTI panorama::CUIPanelEvent2<CUI_Page*, CUI_Page*>
panorama::CUIPanelEvent2<CUI_Page*, CUI_Page*>* CreatePanelEvent_93cc50(IUIPanel* pPanel, CUI_Page* a0, CUI_Page* a1) {
    return new panorama::CUIPanelEvent2<CUI_Page*, CUI_Page*>(g_EventType_10c9cd4, pPanel ? pPanel->GetTarget() : nullptr, a0, a1);
}
// src: FUN_93f000, RTTI panorama::CUIPanelEvent1<bool>
panorama::CUIPanelEvent1<bool>* CreatePanelEvent_93f000(IUIPanel* pPanel, bool a0) {
    return new panorama::CUIPanelEvent1<bool>(g_EventType_10c9c14, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
