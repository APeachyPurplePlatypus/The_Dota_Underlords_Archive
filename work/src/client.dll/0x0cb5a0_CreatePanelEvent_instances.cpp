// client.dll: panel-event factories, one per shipped function: new panorama::CUIEventN<args>(event type, target panel handle, args)
// src: RTTI panorama::CUIEvent1 / CUIEvent2 / CUIEvent3 (vtables ??_7?$CUIEventN@...@panorama@@6B@), base panorama::CUIEventBase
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



template <class A0> class CUIEvent1 : public CUIEventBase { public: A0 m_a0; CUIEvent1(CUIEventType eventType, void* pTarget, A0 a0) : CUIEventBase(eventType, pTarget), m_a0(a0) {} virtual void f5(); };
template <class A0, class A1> class CUIEvent2 : public CUIEventBase { public: A0 m_a0; A1 m_a1; CUIEvent2(CUIEventType eventType, void* pTarget, A0 a0, A1 a1) : CUIEventBase(eventType, pTarget), m_a0(a0), m_a1(a1) {} virtual void f5(); };
template <class A0, class A1, class A2> class CUIEvent3 : public CUIEventBase { public: A0 m_a0; A1 m_a1; A2 m_a2; CUIEvent3(CUIEventType eventType, void* pTarget, A0 a0, A1 a1, A2 a2) : CUIEventBase(eventType, pTarget), m_a0(a0), m_a1(a1), m_a2(a2) {} virtual void f5(); };
}
struct EconItemIDs_t;
extern CUIEventType g_EventType_10a8870; // src: client.dll .data 0x10a8870
extern CUIEventType g_EventType_10a88b8; // src: client.dll .data 0x10a88b8
extern CUIEventType g_EventType_10a8aa4; // src: client.dll .data 0x10a8aa4
extern CUIEventType g_EventType_10a8ba0; // src: client.dll .data 0x10a8ba0
extern CUIEventType g_EventType_10a8bb0; // src: client.dll .data 0x10a8bb0
extern CUIEventType g_EventType_10a8bc4; // src: client.dll .data 0x10a8bc4
extern CUIEventType g_EventType_10a8c7c; // src: client.dll .data 0x10a8c7c
extern CUIEventType g_EventType_10a8e04; // src: client.dll .data 0x10a8e04
extern CUIEventType g_EventType_10a8f2c; // src: client.dll .data 0x10a8f2c
extern CUIEventType g_EventType_10a8f54; // src: client.dll .data 0x10a8f54
extern CUIEventType g_EventType_10a8fa4; // src: client.dll .data 0x10a8fa4
extern CUIEventType g_EventType_10a90b4; // src: client.dll .data 0x10a90b4
extern CUIEventType g_EventType_10a90bc; // src: client.dll .data 0x10a90bc
extern CUIEventType g_EventType_10a90d0; // src: client.dll .data 0x10a90d0
extern CUIEventType g_EventType_10a90d4; // src: client.dll .data 0x10a90d4
extern CUIEventType g_EventType_10a91b4; // src: client.dll .data 0x10a91b4
extern CUIEventType g_EventType_10a9364; // src: client.dll .data 0x10a9364
extern CUIEventType g_EventType_10a9370; // src: client.dll .data 0x10a9370
extern CUIEventType g_EventType_10a9444; // src: client.dll .data 0x10a9444
extern CUIEventType g_EventType_10a95d4; // src: client.dll .data 0x10a95d4
extern CUIEventType g_EventType_10a9624; // src: client.dll .data 0x10a9624
extern CUIEventType g_EventType_10ae1b8; // src: client.dll .data 0x10ae1b8
extern CUIEventType g_EventType_10ae9f0; // src: client.dll .data 0x10ae9f0
extern CUIEventType g_EventType_10aec90; // src: client.dll .data 0x10aec90
extern CUIEventType g_EventType_10aec94; // src: client.dll .data 0x10aec94
extern CUIEventType g_EventType_10aeca4; // src: client.dll .data 0x10aeca4
extern CUIEventType g_EventType_10aeca8; // src: client.dll .data 0x10aeca8
extern CUIEventType g_EventType_10aecb0; // src: client.dll .data 0x10aecb0
extern CUIEventType g_EventType_10aecb4; // src: client.dll .data 0x10aecb4
extern CUIEventType g_EventType_10aecb8; // src: client.dll .data 0x10aecb8
extern CUIEventType g_EventType_10c9c00; // src: client.dll .data 0x10c9c00
// src: FUN_0cb5a0, RTTI panorama::CUIEvent1<bool>
panorama::CUIEvent1<bool>* CreatePanelEvent_0cb5a0(IUIPanel* pPanel, bool a0) {
    return new panorama::CUIEvent1<bool>(g_EventType_10a9444, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_0edae0, RTTI panorama::CUIEvent1<bool>
panorama::CUIEvent1<bool>* CreatePanelEvent_0edae0(IUIPanel* pPanel, bool a0) {
    return new panorama::CUIEvent1<bool>(g_EventType_10a8f2c, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_0eebb0, RTTI panorama::CUIEvent3<unsigned long long, unsigned int, unsigned int>
panorama::CUIEvent3<unsigned long long, unsigned int, unsigned int>* CreatePanelEvent_0eebb0(IUIPanel* pPanel, unsigned long long a0, unsigned int a1, unsigned int a2) {
    return new panorama::CUIEvent3<unsigned long long, unsigned int, unsigned int>(g_EventType_10a90b4, pPanel ? pPanel->GetTarget() : nullptr, a0, a1, a2);
}
// src: FUN_0eedc0, RTTI panorama::CUIEvent2<unsigned long long, unsigned int>
panorama::CUIEvent2<unsigned long long, unsigned int>* CreatePanelEvent_0eedc0(IUIPanel* pPanel, unsigned long long a0, unsigned int a1) {
    return new panorama::CUIEvent2<unsigned long long, unsigned int>(g_EventType_10a90bc, pPanel ? pPanel->GetTarget() : nullptr, a0, a1);
}
// src: FUN_0efa30, RTTI panorama::CUIEvent1<unsigned long long>
panorama::CUIEvent1<unsigned long long>* CreatePanelEvent_0efa30(IUIPanel* pPanel, unsigned long long a0) {
    return new panorama::CUIEvent1<unsigned long long>(g_EventType_10a8f54, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_0f2b80, RTTI panorama::CUIEvent3<unsigned int, int, int>
panorama::CUIEvent3<unsigned int, int, int>* CreatePanelEvent_0f2b80(IUIPanel* pPanel, unsigned int a0, int a1, int a2) {
    return new panorama::CUIEvent3<unsigned int, int, int>(g_EventType_10a8870, pPanel ? pPanel->GetTarget() : nullptr, a0, a1, a2);
}
// src: FUN_0f4d80, RTTI panorama::CUIEvent1<bool>
panorama::CUIEvent1<bool>* CreatePanelEvent_0f4d80(IUIPanel* pPanel, bool a0) {
    return new panorama::CUIEvent1<bool>(g_EventType_10a90d0, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_100090, RTTI panorama::CUIEvent3<unsigned int, int, EconItemIDs_t*>
panorama::CUIEvent3<unsigned int, int, EconItemIDs_t*>* CreatePanelEvent_100090(IUIPanel* pPanel, unsigned int a0, int a1, EconItemIDs_t* a2) {
    return new panorama::CUIEvent3<unsigned int, int, EconItemIDs_t*>(g_EventType_10a88b8, pPanel ? pPanel->GetTarget() : nullptr, a0, a1, a2);
}
// src: FUN_119860, RTTI panorama::CUIEvent2<int, int>
panorama::CUIEvent2<int, int>* CreatePanelEvent_119860(IUIPanel* pPanel, int a0, int a1) {
    return new panorama::CUIEvent2<int, int>(g_EventType_10a8aa4, pPanel ? pPanel->GetTarget() : nullptr, a0, a1);
}
// src: FUN_1304e0, RTTI panorama::CUIEvent2<int, int>
panorama::CUIEvent2<int, int>* CreatePanelEvent_1304e0(IUIPanel* pPanel, int a0, int a1) {
    return new panorama::CUIEvent2<int, int>(g_EventType_10a8ba0, pPanel ? pPanel->GetTarget() : nullptr, a0, a1);
}
// src: FUN_130eb0, RTTI panorama::CUIEvent3<unsigned int, float, float>
panorama::CUIEvent3<unsigned int, float, float>* CreatePanelEvent_130eb0(IUIPanel* pPanel, unsigned int a0, float a1, float a2) {
    return new panorama::CUIEvent3<unsigned int, float, float>(g_EventType_10a8bb0, pPanel ? pPanel->GetTarget() : nullptr, a0, a1, a2);
}
// src: FUN_133b70, RTTI panorama::CUIEvent2<unsigned int, int>
panorama::CUIEvent2<unsigned int, int>* CreatePanelEvent_133b70(IUIPanel* pPanel, unsigned int a0, int a1) {
    return new panorama::CUIEvent2<unsigned int, int>(g_EventType_10a8c7c, pPanel ? pPanel->GetTarget() : nullptr, a0, a1);
}
// src: FUN_1476f0, RTTI panorama::CUIEvent1<bool>
panorama::CUIEvent1<bool>* CreatePanelEvent_1476f0(IUIPanel* pPanel, bool a0) {
    return new panorama::CUIEvent1<bool>(g_EventType_10a8fa4, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_148ac0, RTTI panorama::CUIEvent1<bool>
panorama::CUIEvent1<bool>* CreatePanelEvent_148ac0(IUIPanel* pPanel, bool a0) {
    return new panorama::CUIEvent1<bool>(g_EventType_10a95d4, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_1498a0, RTTI panorama::CUIEvent2<int, int>
panorama::CUIEvent2<int, int>* CreatePanelEvent_1498a0(IUIPanel* pPanel, int a0, int a1) {
    return new panorama::CUIEvent2<int, int>(g_EventType_10a8e04, pPanel ? pPanel->GetTarget() : nullptr, a0, a1);
}
// src: FUN_14aec0, RTTI panorama::CUIEvent1<float>
panorama::CUIEvent1<float>* CreatePanelEvent_14aec0(IUIPanel* pPanel, float a0) {
    return new panorama::CUIEvent1<float>(g_EventType_10a8bc4, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_168db0, RTTI panorama::CUIEvent2<int, int>
panorama::CUIEvent2<int, int>* CreatePanelEvent_168db0(IUIPanel* pPanel, int a0, int a1) {
    return new panorama::CUIEvent2<int, int>(g_EventType_10a91b4, pPanel ? pPanel->GetTarget() : nullptr, a0, a1);
}
// src: FUN_1a4ac0, RTTI panorama::CUIEvent1<unsigned long long>
panorama::CUIEvent1<unsigned long long>* CreatePanelEvent_1a4ac0(IUIPanel* pPanel, unsigned long long a0) {
    return new panorama::CUIEvent1<unsigned long long>(g_EventType_10aec90, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_1afd10, RTTI panorama::CUIEvent1<bool>
panorama::CUIEvent1<bool>* CreatePanelEvent_1afd10(IUIPanel* pPanel, bool a0) {
    return new panorama::CUIEvent1<bool>(g_EventType_10a90d4, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_1eabf0, RTTI panorama::CUIEvent1<float>
panorama::CUIEvent1<float>* CreatePanelEvent_1eabf0(IUIPanel* pPanel, float a0) {
    return new panorama::CUIEvent1<float>(g_EventType_10a9364, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_1eaf90, RTTI panorama::CUIEvent2<int, float>
panorama::CUIEvent2<int, float>* CreatePanelEvent_1eaf90(IUIPanel* pPanel, int a0, float a1) {
    return new panorama::CUIEvent2<int, float>(g_EventType_10a9370, pPanel ? pPanel->GetTarget() : nullptr, a0, a1);
}
// src: FUN_22ae40, RTTI panorama::CUIEvent1<bool>
panorama::CUIEvent1<bool>* CreatePanelEvent_22ae40(IUIPanel* pPanel, bool a0) {
    return new panorama::CUIEvent1<bool>(g_EventType_10a9624, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_3164e0, RTTI panorama::CUIEvent1<unsigned long long>
panorama::CUIEvent1<unsigned long long>* CreatePanelEvent_3164e0(IUIPanel* pPanel, unsigned long long a0) {
    return new panorama::CUIEvent1<unsigned long long>(g_EventType_10ae1b8, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_636300, RTTI panorama::CUIEvent1<unsigned long long>
panorama::CUIEvent1<unsigned long long>* CreatePanelEvent_636300(IUIPanel* pPanel, unsigned long long a0) {
    return new panorama::CUIEvent1<unsigned long long>(g_EventType_10aeca4, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_6364e0, RTTI panorama::CUIEvent1<unsigned long long>
panorama::CUIEvent1<unsigned long long>* CreatePanelEvent_6364e0(IUIPanel* pPanel, unsigned long long a0) {
    return new panorama::CUIEvent1<unsigned long long>(g_EventType_10aeca8, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_636d80, RTTI panorama::CUIEvent1<unsigned long long>
panorama::CUIEvent1<unsigned long long>* CreatePanelEvent_636d80(IUIPanel* pPanel, unsigned long long a0) {
    return new panorama::CUIEvent1<unsigned long long>(g_EventType_10aecb0, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_636f60, RTTI panorama::CUIEvent1<unsigned long long>
panorama::CUIEvent1<unsigned long long>* CreatePanelEvent_636f60(IUIPanel* pPanel, unsigned long long a0) {
    return new panorama::CUIEvent1<unsigned long long>(g_EventType_10aecb4, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_637140, RTTI panorama::CUIEvent1<unsigned long long>
panorama::CUIEvent1<unsigned long long>* CreatePanelEvent_637140(IUIPanel* pPanel, unsigned long long a0) {
    return new panorama::CUIEvent1<unsigned long long>(g_EventType_10aecb8, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_637400, RTTI panorama::CUIEvent1<unsigned long long>
panorama::CUIEvent1<unsigned long long>* CreatePanelEvent_637400(IUIPanel* pPanel, unsigned long long a0) {
    return new panorama::CUIEvent1<unsigned long long>(g_EventType_10aec94, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_637b20, RTTI panorama::CUIEvent1<bool>
panorama::CUIEvent1<bool>* CreatePanelEvent_637b20(IUIPanel* pPanel, bool a0) {
    return new panorama::CUIEvent1<bool>(g_EventType_10ae9f0, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
// src: FUN_93edc0, RTTI panorama::CUIEvent1<bool>
panorama::CUIEvent1<bool>* CreatePanelEvent_93edc0(IUIPanel* pPanel, bool a0) {
    return new panorama::CUIEvent1<bool>(g_EventType_10c9c00, pPanel ? pPanel->GetTarget() : nullptr, a0);
}
