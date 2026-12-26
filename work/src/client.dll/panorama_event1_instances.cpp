// Per-event 1-argument panel event factories of client.dll. Each factory allocates the event class named by the RTTI of the
// vtable it stores (CUIEvent1<T> / CUIPanelEvent1<T>), with the event type of its own event (a per-event static, g_unk_<rva>).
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

enum EDACGameMode : int { EDACGameMode_Unknown };
enum EDACResponseConcept : int { EDACResponseConcept_Unknown };

namespace panorama {
// src: RTTI .?AVIUIEvent@panorama@@
class IUIEvent {
public:
    virtual void f0() = 0; virtual void f1() = 0; virtual void f2() = 0; virtual void f3() = 0;
    virtual void f4() = 0; virtual void f5() = 0;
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
template <class T>
class CUIEvent1 : public CUIEventBase {
public:
    T m_nArg0;
    CUIEvent1(CUIEventType eventType, void* pTarget, T nArg0) : CUIEventBase(eventType, pTarget), m_nArg0(nArg0) {}
    virtual void f5() override;
};
template <class T>
class CUIPanelEvent1 : public CUIEventBase {
public:
    T m_nArg0;
    CUIPanelEvent1(CUIEventType eventType, void* pTarget, T nArg0) : CUIEventBase(eventType, pTarget), m_nArg0(nArg0) {}
    virtual void f5() override;
};
}

extern CUIEventType g_unk_0104c260;
extern CUIEventType g_unk_0104c264;
extern CUIEventType g_unk_010a8544;
extern CUIEventType g_unk_010a8548;
extern CUIEventType g_unk_010a8564;
extern CUIEventType g_unk_010a8568;
extern CUIEventType g_unk_010a85e4;
extern CUIEventType g_unk_010a8610;
extern CUIEventType g_unk_010a8614;
extern CUIEventType g_unk_010a8640;
extern CUIEventType g_unk_010a86f8;
extern CUIEventType g_unk_010a871c;
extern CUIEventType g_unk_010a8724;
extern CUIEventType g_unk_010a8754;
extern CUIEventType g_unk_010a8758;
extern CUIEventType g_unk_010a8760;
extern CUIEventType g_unk_010a8764;
extern CUIEventType g_unk_010a8768;
extern CUIEventType g_unk_010a876c;
extern CUIEventType g_unk_010a8774;
extern CUIEventType g_unk_010a8778;
extern CUIEventType g_unk_010a877c;
extern CUIEventType g_unk_010a8780;
extern CUIEventType g_unk_010a8788;
extern CUIEventType g_unk_010a878c;
extern CUIEventType g_unk_010a8794;
extern CUIEventType g_unk_010a8798;
extern CUIEventType g_unk_010a879c;
extern CUIEventType g_unk_010a87a4;
extern CUIEventType g_unk_010a87a8;
extern CUIEventType g_unk_010a87b8;
extern CUIEventType g_unk_010a880c;
extern CUIEventType g_unk_010a8810;
extern CUIEventType g_unk_010a883c;
extern CUIEventType g_unk_010a885c;
extern CUIEventType g_unk_010a88bc;
extern CUIEventType g_unk_010a8acc;
extern CUIEventType g_unk_010a8b20;
extern CUIEventType g_unk_010a8b24;
extern CUIEventType g_unk_010a8b28;
extern CUIEventType g_unk_010a8b44;
extern CUIEventType g_unk_010a8ba4;
extern CUIEventType g_unk_010a8bd4;
extern CUIEventType g_unk_010a8bd8;
extern CUIEventType g_unk_010a8bec;
extern CUIEventType g_unk_010a8bfc;
extern CUIEventType g_unk_010a8c20;
extern CUIEventType g_unk_010a8c24;
extern CUIEventType g_unk_010a8c34;
extern CUIEventType g_unk_010a8c3c;
extern CUIEventType g_unk_010a8cf4;
extern CUIEventType g_unk_010a8d00;
extern CUIEventType g_unk_010a8d10;
extern CUIEventType g_unk_010a8d18;
extern CUIEventType g_unk_010a8d40;
extern CUIEventType g_unk_010a8d98;
extern CUIEventType g_unk_010a8d9c;
extern CUIEventType g_unk_010a8da4;
extern CUIEventType g_unk_010a8dc4;
extern CUIEventType g_unk_010a8ddc;
extern CUIEventType g_unk_010a8de4;
extern CUIEventType g_unk_010a8e0c;
extern CUIEventType g_unk_010a8e30;
extern CUIEventType g_unk_010a8e48;
extern CUIEventType g_unk_010a8ef4;
extern CUIEventType g_unk_010a8f0c;
extern CUIEventType g_unk_010a8f14;
extern CUIEventType g_unk_010a8f34;
extern CUIEventType g_unk_010a8f3c;
extern CUIEventType g_unk_010a8f48;
extern CUIEventType g_unk_010a8f4c;
extern CUIEventType g_unk_010a8f50;
extern CUIEventType g_unk_010a8f58;
extern CUIEventType g_unk_010a8f5c;
extern CUIEventType g_unk_010a8f60;
extern CUIEventType g_unk_010a8f64;
extern CUIEventType g_unk_010a8f68;
extern CUIEventType g_unk_010a8f80;
extern CUIEventType g_unk_010a8fc0;
extern CUIEventType g_unk_010a8fd0;
extern CUIEventType g_unk_010a8fd4;
extern CUIEventType g_unk_010a8fdc;
extern CUIEventType g_unk_010a9078;
extern CUIEventType g_unk_010a9084;
extern CUIEventType g_unk_010a9088;
extern CUIEventType g_unk_010a90f4;
extern CUIEventType g_unk_010a91a0;
extern CUIEventType g_unk_010a91bc;
extern CUIEventType g_unk_010a91c0;
extern CUIEventType g_unk_010a91c4;
extern CUIEventType g_unk_010a923c;
extern CUIEventType g_unk_010a9264;
extern CUIEventType g_unk_010a9304;
extern CUIEventType g_unk_010a9308;
extern CUIEventType g_unk_010a930c;
extern CUIEventType g_unk_010a9310;
extern CUIEventType g_unk_010a9314;
extern CUIEventType g_unk_010a9324;
extern CUIEventType g_unk_010a934c;
extern CUIEventType g_unk_010a9378;
extern CUIEventType g_unk_010a9414;
extern CUIEventType g_unk_010a9418;
extern CUIEventType g_unk_010a9448;
extern CUIEventType g_unk_010a9468;
extern CUIEventType g_unk_010a946c;
extern CUIEventType g_unk_010a9490;
extern CUIEventType g_unk_010a9494;
extern CUIEventType g_unk_010a94d0;
extern CUIEventType g_unk_010a94d4;
extern CUIEventType g_unk_010a94e0;
extern CUIEventType g_unk_010a94e8;
extern CUIEventType g_unk_010a94ec;
extern CUIEventType g_unk_010a953c;
extern CUIEventType g_unk_010a954c;
extern CUIEventType g_unk_010a95c0;
extern CUIEventType g_unk_010a95dc;
extern CUIEventType g_unk_010a95f4;
extern CUIEventType g_unk_010a9610;
extern CUIEventType g_unk_010a9620;
extern CUIEventType g_unk_010a9650;
extern CUIEventType g_unk_010a96a8;
extern CUIEventType g_unk_010a96b0;
extern CUIEventType g_unk_010a96b4;
extern CUIEventType g_unk_010a96b8;
extern CUIEventType g_unk_010a96f0;
extern CUIEventType g_unk_010aec9c;
extern CUIEventType g_unk_010b2314;
extern CUIEventType g_unk_010c9bd8;

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00092470
panorama::CUIEvent1<int>* FUN_00092470(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8548, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00092eb0
panorama::CUIEvent1<int>* FUN_00092eb0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a91c4, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00095930
panorama::CUIEvent1<int>* FUN_00095930(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8564, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00095b10
panorama::CUIEvent1<int>* FUN_00095b10(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8568, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000a0990
panorama::CUIEvent1<int>* FUN_000a0990(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a85e4, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000a1ba0
panorama::CUIEvent1<int>* FUN_000a1ba0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8610, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000a1d80
panorama::CUIEvent1<int>* FUN_000a1d80(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8614, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000a2b30
panorama::CUIEvent1<int>* FUN_000a2b30(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8640, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000c3670
panorama::CUIEvent1<int>* FUN_000c3670(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_0104c264, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000c3770
panorama::CUIEvent1<int>* FUN_000c3770(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_0104c260, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000c3f50
panorama::CUIEvent1<int>* FUN_000c3f50(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a91bc, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000c4050
panorama::CUIEvent1<int>* FUN_000c4050(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a91c0, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@W4EDACGameMode@@@panorama (vtable 0xd12a30), FUN_000c55b0
panorama::CUIEvent1<EDACGameMode>* FUN_000c55b0(IUIPanel* pPanel, EDACGameMode nArg0)
{
    return new panorama::CUIEvent1<EDACGameMode>(g_unk_010a8754, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000c5a60
panorama::CUIEvent1<int>* FUN_000c5a60(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a885c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIPanelEvent1@H@panorama (vtable 0xcc2cb0), FUN_000c8150
panorama::CUIPanelEvent1<int>* FUN_000c8150(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIPanelEvent1<int>(g_unk_010a871c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIPanelEvent1@H@panorama (vtable 0xcc2cb0), FUN_000c9010
panorama::CUIPanelEvent1<int>* FUN_000c9010(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIPanelEvent1<int>(g_unk_010a86f8, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000cb850
panorama::CUIEvent1<int>* FUN_000cb850(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8724, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000cfbe0
panorama::CUIEvent1<int>* FUN_000cfbe0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8758, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000cfdc0
panorama::CUIEvent1<int>* FUN_000cfdc0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8760, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000cffa0
panorama::CUIEvent1<int>* FUN_000cffa0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8764, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000d0180
panorama::CUIEvent1<int>* FUN_000d0180(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8768, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000d0360
panorama::CUIEvent1<int>* FUN_000d0360(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a876c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000d0540
panorama::CUIEvent1<int>* FUN_000d0540(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8774, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000d0720
panorama::CUIEvent1<int>* FUN_000d0720(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8778, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000d0900
panorama::CUIEvent1<int>* FUN_000d0900(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a877c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000d0ae0
panorama::CUIEvent1<int>* FUN_000d0ae0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8780, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000d0e70
panorama::CUIEvent1<int>* FUN_000d0e70(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8788, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000d1050
panorama::CUIEvent1<int>* FUN_000d1050(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a878c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000d13e0
panorama::CUIEvent1<int>* FUN_000d13e0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8794, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000d15c0
panorama::CUIEvent1<int>* FUN_000d15c0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8798, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000d17a0
panorama::CUIEvent1<int>* FUN_000d17a0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a879c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000d1b30
panorama::CUIEvent1<int>* FUN_000d1b30(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a87a4, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000d1d10
panorama::CUIEvent1<int>* FUN_000d1d10(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a87a8, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIPanelEvent1@H@panorama (vtable 0xcc2cb0), FUN_000d22d0
panorama::CUIPanelEvent1<int>* FUN_000d22d0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIPanelEvent1<int>(g_unk_010a87b8, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_000dd2b0
panorama::CUIEvent1<unsigned int>* FUN_000dd2b0(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010a880c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000dd530
panorama::CUIEvent1<int>* FUN_000dd530(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8810, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000e1ef0
panorama::CUIEvent1<int>* FUN_000e1ef0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a883c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_000ef330
panorama::CUIEvent1<unsigned int>* FUN_000ef330(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010a8f34, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_000ef430
panorama::CUIEvent1<int>* FUN_000ef430(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8f3c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_000ef730
panorama::CUIEvent1<unsigned int>* FUN_000ef730(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010a8f48, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_000ef830
panorama::CUIEvent1<unsigned int>* FUN_000ef830(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010a8f4c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_000ef930
panorama::CUIEvent1<unsigned int>* FUN_000ef930(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010a8f50, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_000efb30
panorama::CUIEvent1<unsigned int>* FUN_000efb30(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010a8f58, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_000efc30
panorama::CUIEvent1<unsigned int>* FUN_000efc30(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010a8f5c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_000efd30
panorama::CUIEvent1<unsigned int>* FUN_000efd30(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010a8f60, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_000efe30
panorama::CUIEvent1<unsigned int>* FUN_000efe30(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010a8f64, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_000eff30
panorama::CUIEvent1<unsigned int>* FUN_000eff30(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010a8f68, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_00100260
panorama::CUIEvent1<unsigned int>* FUN_00100260(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010a88bc, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIPanelEvent1@H@panorama (vtable 0xcc2cb0), FUN_001079b0
panorama::CUIPanelEvent1<int>* FUN_001079b0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIPanelEvent1<int>(g_unk_010a95dc, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0011b860
panorama::CUIEvent1<int>* FUN_0011b860(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8acc, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0012f2a0
panorama::CUIEvent1<int>* FUN_0012f2a0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8b20, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0012f580
panorama::CUIEvent1<int>* FUN_0012f580(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8b24, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0012f760
panorama::CUIEvent1<int>* FUN_0012f760(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8b28, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001306f0
panorama::CUIEvent1<int>* FUN_001306f0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8ba4, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001312c0
panorama::CUIEvent1<int>* FUN_001312c0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8f0c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001314a0
panorama::CUIEvent1<int>* FUN_001314a0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8bd4, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001320d0
panorama::CUIEvent1<int>* FUN_001320d0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8c24, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001322b0
panorama::CUIEvent1<int>* FUN_001322b0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8bd8, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001330b0
panorama::CUIEvent1<int>* FUN_001330b0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8bec, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00133440
panorama::CUIEvent1<int>* FUN_00133440(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8f14, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00134f80
panorama::CUIEvent1<int>* FUN_00134f80(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8d9c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001379a0
panorama::CUIEvent1<int>* FUN_001379a0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8d10, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00137b80
panorama::CUIEvent1<int>* FUN_00137b80(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8cf4, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00139540
panorama::CUIEvent1<int>* FUN_00139540(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8d40, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00139dd0
panorama::CUIEvent1<int>* FUN_00139dd0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8d00, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0013a4c0
panorama::CUIEvent1<int>* FUN_0013a4c0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8d18, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIPanelEvent1@H@panorama (vtable 0xcc2cb0), FUN_0013bfc0
panorama::CUIPanelEvent1<int>* FUN_0013bfc0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIPanelEvent1<int>(g_unk_010a95c0, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0013cac0
panorama::CUIEvent1<int>* FUN_0013cac0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8b44, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_00145850
panorama::CUIEvent1<unsigned int>* FUN_00145850(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010a8f80, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00149c60
panorama::CUIEvent1<int>* FUN_00149c60(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8e0c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0014a010
panorama::CUIEvent1<int>* FUN_0014a010(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8da4, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0014a580
panorama::CUIEvent1<int>* FUN_0014a580(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8ef4, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0014b0f0
panorama::CUIEvent1<int>* FUN_0014b0f0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8bfc, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0014c150
panorama::CUIEvent1<int>* FUN_0014c150(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8c20, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0014c870
panorama::CUIEvent1<int>* FUN_0014c870(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8c34, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0014cba0
panorama::CUIEvent1<int>* FUN_0014cba0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8c3c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0014def0
panorama::CUIEvent1<int>* FUN_0014def0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8d98, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001620a0
panorama::CUIEvent1<int>* FUN_001620a0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8ddc, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00162940
panorama::CUIEvent1<int>* FUN_00162940(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8de4, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00165690
panorama::CUIEvent1<int>* FUN_00165690(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8dc4, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0016d430
panorama::CUIEvent1<int>* FUN_0016d430(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8e30, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00171ae0
panorama::CUIEvent1<int>* FUN_00171ae0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8e48, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001981d0
panorama::CUIEvent1<int>* FUN_001981d0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8fd0, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIPanelEvent1@I@panorama (vtable 0xcdcbe0), FUN_001983b0
panorama::CUIPanelEvent1<unsigned int>* FUN_001983b0(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIPanelEvent1<unsigned int>(g_unk_010a8fd4, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_00198630
panorama::CUIEvent1<unsigned int>* FUN_00198630(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010a8fc0, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001a1a30
panorama::CUIEvent1<int>* FUN_001a1a30(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8fdc, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001b0cd0
panorama::CUIEvent1<int>* FUN_001b0cd0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9078, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001b29d0
panorama::CUIEvent1<int>* FUN_001b29d0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9084, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001b2bb0
panorama::CUIEvent1<int>* FUN_001b2bb0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9088, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001ba970
panorama::CUIEvent1<int>* FUN_001ba970(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a90f4, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001c5c60
panorama::CUIEvent1<int>* FUN_001c5c60(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a91a0, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001d3300
panorama::CUIEvent1<int>* FUN_001d3300(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a923c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_001d4b50
panorama::CUIEvent1<unsigned int>* FUN_001d4b50(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010a9448, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_001d4d40
panorama::CUIEvent1<unsigned int>* FUN_001d4d40(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010a9378, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001d6e60
panorama::CUIEvent1<int>* FUN_001d6e60(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9264, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001db650
panorama::CUIEvent1<int>* FUN_001db650(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9304, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001db930
panorama::CUIEvent1<int>* FUN_001db930(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9308, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001dbc10
panorama::CUIEvent1<int>* FUN_001dbc10(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a930c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001dbef0
panorama::CUIEvent1<int>* FUN_001dbef0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9310, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001dc0d0
panorama::CUIEvent1<int>* FUN_001dc0d0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9314, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001e1440
panorama::CUIEvent1<int>* FUN_001e1440(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9324, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001e6710
panorama::CUIEvent1<int>* FUN_001e6710(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a934c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001f4670
panorama::CUIEvent1<int>* FUN_001f4670(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9414, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_001f4850
panorama::CUIEvent1<int>* FUN_001f4850(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9418, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00203450
panorama::CUIEvent1<int>* FUN_00203450(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9468, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00203630
panorama::CUIEvent1<int>* FUN_00203630(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a946c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00204590
panorama::CUIEvent1<int>* FUN_00204590(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9490, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00204770
panorama::CUIEvent1<int>* FUN_00204770(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9494, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0020dc80
panorama::CUIEvent1<int>* FUN_0020dc80(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a94d4, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0020de60
panorama::CUIEvent1<int>* FUN_0020de60(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a94d0, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0020e4d0
panorama::CUIEvent1<int>* FUN_0020e4d0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a94e0, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@W4EDACResponseConcept@@@panorama (vtable 0xd4ddc8), FUN_0020f100
panorama::CUIEvent1<EDACResponseConcept>* FUN_0020f100(IUIPanel* pPanel, EDACResponseConcept nArg0)
{
    return new panorama::CUIEvent1<EDACResponseConcept>(g_unk_010b2314, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00210c80
panorama::CUIEvent1<int>* FUN_00210c80(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a94e8, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00210f60
panorama::CUIEvent1<int>* FUN_00210f60(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a94ec, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0021c590
panorama::CUIEvent1<int>* FUN_0021c590(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a953c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0021db50
panorama::CUIEvent1<int>* FUN_0021db50(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a954c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00227440
panorama::CUIEvent1<int>* FUN_00227440(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a95f4, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00229070
panorama::CUIEvent1<int>* FUN_00229070(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9610, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0022ac60
panorama::CUIEvent1<int>* FUN_0022ac60(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a9620, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIPanelEvent1@H@panorama (vtable 0xcc2cb0), FUN_00232010
panorama::CUIPanelEvent1<int>* FUN_00232010(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIPanelEvent1<int>(g_unk_010a9650, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_002323b0
panorama::CUIEvent1<int>* FUN_002323b0(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a96f0, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_0023d860
panorama::CUIEvent1<int>* FUN_0023d860(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a96a8, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00242470
panorama::CUIEvent1<int>* FUN_00242470(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a96b0, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00242650
panorama::CUIEvent1<int>* FUN_00242650(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a96b4, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00242830
panorama::CUIEvent1<int>* FUN_00242830(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a96b8, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_00637940
panorama::CUIEvent1<unsigned int>* FUN_00637940(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010aec9c, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@I@panorama (vtable 0xd0bc40), FUN_0093d3c0
panorama::CUIEvent1<unsigned int>* FUN_0093d3c0(IUIPanel* pPanel, unsigned int nArg0)
{
    return new panorama::CUIEvent1<unsigned int>(g_unk_010c9bd8, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

// src: RTTI ?$CUIEvent1@H@panorama (vtable 0xcc0d90), FUN_00092250
panorama::CUIEvent1<int>* FUN_00092250(IUIPanel* pPanel, int nArg0)
{
    return new panorama::CUIEvent1<int>(g_unk_010a8544, pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}
