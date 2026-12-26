// src: RTTI .?AV?$CUIEvent5@VDACStreetfightID_t@@VUnderlordID_t@@I_NW4EDACLastGameLaunchOrigin@@@@panorama@@ ; FUN_0x0e8100 (CUIEvent5::Clone, panorama event with inline CUIEventBase ctor)
// flags: --profile valve --toolset 14.29.30037 (shipped vtable CUIEventBase 0xcbd5b0)
#include <stddef.h>
#include <stdint.h>
struct IMemAlloc { virtual void v0(); virtual void* Alloc(size_t nSize); };
extern "C" __declspec(dllimport) extern IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc
inline void* operator new(size_t nSize) { return g_pMemAlloc->Alloc(nSize); }
struct CUIEventType { uint16_t m_nValue; CUIEventType() : m_nValue(0xFFFF) {} };
#pragma pack(push, 4)
struct CPanelHandle {
    union { uint64_t m_Value; struct { uint32_t m_nIndex; uint32_t m_nSerial; }; };
    CPanelHandle();
    bool operator==(const CPanelHandle& rhs) const { return m_nIndex == rhs.m_nIndex && m_nSerial == rhs.m_nSerial; }
    CPanelHandle(const CPanelHandle&) = default;
    CPanelHandle& operator=(const CPanelHandle&) = default;
    CPanelHandle& operator=(CPanelHandle&& rhs) { m_Value = rhs.m_Value; return *this; }
};
#pragma pack(pop)
extern CPanelHandle g_InvalidPanelHandle; // src: client.dll:0x1052a50
inline CPanelHandle::CPanelHandle() { *this = g_InvalidPanelHandle; }
namespace panorama {
class CPanel2D;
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
    virtual CPanelHandle GetPanelHandle(const CPanel2D* pPanel);      // +0x110
    virtual CPanel2D* GetPanelFromHandle(const CPanelHandle& hPanel); // +0x118
};
}
extern panorama::IUIEngine* g_pUIEngine; // src: client.dll:0x1121670
class DACStreetfightID_t { public: uint32_t m_v; DACStreetfightID_t() = default; DACStreetfightID_t(const DACStreetfightID_t&) = default; DACStreetfightID_t& operator=(const DACStreetfightID_t&) = default; DACStreetfightID_t& operator=(DACStreetfightID_t&& r) { m_v = r.m_v; return *this; } };
class UnderlordID_t { public: uint8_t m_v; UnderlordID_t() = default; UnderlordID_t(const UnderlordID_t&) = default; UnderlordID_t& operator=(const UnderlordID_t&) = default; UnderlordID_t& operator=(UnderlordID_t&& r) { m_v = r.m_v; return *this; } };
enum EDACLastGameLaunchOrigin { };
namespace panorama {
template <typename T> struct CPanelPtr {
    mutable CPanelHandle m_Handle;
    CPanel2D* Get() const {
        if (m_Handle == g_InvalidPanelHandle) return nullptr;
        if (!g_pUIEngine) return nullptr;
        CPanel2D* pPanel = g_pUIEngine->GetPanelFromHandle(m_Handle);
        if (!pPanel) { m_Handle = g_InvalidPanelHandle; return nullptr; }
        return pPanel;
    }
};
class IUIEvent {
public:
    virtual ~IUIEvent() {}
    virtual const CPanelPtr<CPanel2D>& GetTargetPanelPtr() const = 0;
    virtual void GetEventDetails() = 0;
    virtual CUIEventType GetEventType() const = 0;
    virtual IUIEvent* Clone() const = 0;
    virtual bool Dispatch(const void* del) const = 0;
};
class CUIEventBase : public IUIEvent {
public:
    CUIEventType m_EventType;
    CPanelHandle m_Handle;
    CUIEventBase(CUIEventType eventType, const CPanel2D* pTarget) {
        m_EventType = eventType;
        if (pTarget) m_Handle = g_pUIEngine->GetPanelHandle(pTarget);
        else m_Handle = g_InvalidPanelHandle;
    }
    virtual ~CUIEventBase() override {}
    virtual const CPanelPtr<CPanel2D>& GetTargetPanelPtr() const override { return *(const CPanelPtr<CPanel2D>*)&m_Handle; }
    virtual void GetEventDetails() override {}
    virtual CUIEventType GetEventType() const override { return m_EventType; }
};
template <typename T0, typename T1, typename T2, typename T3, typename T4>
class CUIEvent5 : public CUIEventBase {
public:
    T0 m_Arg0;
    T1 m_Arg1;
    T2 m_Arg2;
    T3 m_Arg3;
    T4 m_Arg4;
    CUIEvent5(CUIEventType t, const CPanel2D* p, T0 a0, T1 a1, T2 a2, T3 a3, T4 a4) : CUIEventBase(t, p) {
        m_Arg0 = static_cast<T0&&>(a0);
        m_Arg1 = static_cast<T1&&>(a1);
        m_Arg2 = static_cast<T2&&>(a2);
        m_Arg3 = static_cast<T3&&>(a3);
        m_Arg4 = static_cast<T4&&>(a4);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIEvent5<DACStreetfightID_t, UnderlordID_t, uint32_t, bool, EDACLastGameLaunchOrigin>(GetEventType(), GetTargetPanelPtr().Get(), m_Arg0, m_Arg1, m_Arg2, m_Arg3, m_Arg4);
    }
    virtual bool Dispatch(const void*) const override { return false; }
};
template class CUIEvent5<DACStreetfightID_t, UnderlordID_t, uint32_t, bool, EDACLastGameLaunchOrigin>;
}
