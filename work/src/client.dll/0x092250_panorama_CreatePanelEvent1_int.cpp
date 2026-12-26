// Reconstructed Panorama UI 1-argument panel event factory & parser:
//   - client.dll:0x118650 (247 B)  panorama::CreatePanelEvent0 (src: RTTI CUIPanelEvent0 / CUIEventBase / IUIEvent)
//   - client.dll:0x118750 (384 B + 32 B inline switch jump table, 6 CHAININFO chunks)
//                                   panorama::ParsePanelEvent0  (Family #30)
//
// Compiler: MSVC 14.29 (`--profile valve`)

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


// src: RTTI panorama::CUIPanelEvent1<int>
class CUIPanelEvent1 : public CUIEventBase {
public:
    int m_nArg0;
    CUIPanelEvent1(void* pTarget, int nArg0)
        : CUIEventBase(s_EventType, pTarget), m_nArg0(nArg0)
    {}
    virtual void f5() override;
};

// client.dll:0x092250 (245 B)
CUIPanelEvent1* CreatePanelEvent1(IUIPanel* pPanel, int nArg0) {
    return new CUIPanelEvent1(pPanel ? pPanel->GetTarget() : nullptr, nArg0);
}

} // namespace panorama
