// src: client.dll batch 32 (gem-w4 r19) - CUIEvent2/3 CMsgPlayerCombatResult constructors
//   0x18b060: CUIEvent2<PlayerSlot_t, const CMsgPlayerCombatResult&>::CUIEvent2 (319 B)
//   0x1884f0: CUIEvent3<PlayerSlot_t, const CMsgPlayerCombatResult&, bool>::CUIEvent3 (330 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier1_containers.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panelptr.h"

struct CUIEventType {
    uint16_t m_nValue;
    CUIEventType() : m_nValue(0xFFFF) {}
};
static_assert(sizeof(CUIEventType) == 0x02, "CUIEventType size mismatch");

namespace google {
namespace protobuf {

class Closure {
public:
    virtual ~Closure(); // src: client.dll:0x996ec0
    virtual void Run() = 0;
};

namespace internal {

// src: RTTI .?AVFunctionClosure0@internal@protobuf@google@@ (client.dll:0xc94ce8)
class FunctionClosure0 : public Closure {
public:
    void (*m_pfnFunction)();
    bool m_bSelfDeleting;

    FunctionClosure0(void (*pfn)(), bool bSelfDeleting)
        : m_pfnFunction(pfn), m_bSelfDeleting(bSelfDeleting) {}
    virtual void Run() override {
        void (*pfn)() = m_pfnFunction;
        if (m_bSelfDeleting) {
            delete this;
        }
        pfn();
    }
};

struct InternalMetadataWithArenaBase {
    uintptr_t m_Ptr;
    InternalMetadataWithArenaBase() : m_Ptr(0) {}
};

} // namespace internal
} // namespace protobuf
} // namespace google

extern void GoogleOnceInitImpl_9bea60(int64_t* pOnceState, google::protobuf::Closure* pClosure); // src: client.dll:0x9bea60

inline void GoogleOnceInit_pb(int64_t* pOnceState, void (*pfnInit)()) {
    if (*const_cast<const volatile int64_t*>(pOnceState) != 2) { // volatile: protobuf atomicops_internals_x86_msvc.h Acquire_Load
        google::protobuf::internal::FunctionClosure0 closure(pfnInit, false);
        GoogleOnceInitImpl_9bea60(pOnceState, &closure);
    }
}

class PlayerSlot_t {
public:
    uint8_t m_Value;
    PlayerSlot_t() : m_Value(0) {}
    PlayerSlot_t(uint8_t v) : m_Value(v) {}
};
static_assert(sizeof(PlayerSlot_t) == 1, "PlayerSlot_t size");

// ---- CMsgPlayerCombatResult (vtbl 0xdb30b0, default 0x1134b10, once 0x118a2c0, init 0x368d30) ----
extern void* g_pVtbl_CMsgPlayerCombatResult;       // src: client.dll:0xdb30b0
extern int64_t g_Once_CMsgPlayerCombatResult;      // src: client.dll:0x118a2c0
extern void InitDefaults_CMsgPlayerCombatResult(); // src: client.dll:0x368d30

class CMsgPlayerCombatResult {
public:
    void* m_pVtbl;
    google::protobuf::internal::InternalMetadataWithArenaBase m_InternalMetadata; // +0x08
    uint32_t m_HasBits[1]; // +0x10
    int32_t m_CachedSize;  // +0x14
    void* m_pField18;      // +0x18
    void* m_pField20;      // +0x20
    void* m_pField28;      // +0x28
    uint32_t m_Fields30[12]; // +0x30..+0x5f
    int32_t m_nField60;    // +0x60
    int32_t m_nField64;    // +0x64

    static CMsgPlayerCombatResult _default_instance_; // src: client.dll:0x1134b10

    CMsgPlayerCombatResult() : m_pVtbl(&g_pVtbl_CMsgPlayerCombatResult), m_InternalMetadata() {
        memset(m_HasBits, 0, sizeof(m_HasBits));
        if (this != &_default_instance_) {
            m_pField18 = nullptr;
            m_pField20 = nullptr;
            m_pField28 = nullptr;
            GoogleOnceInit_pb(&g_Once_CMsgPlayerCombatResult, &InitDefaults_CMsgPlayerCombatResult);
        } else {
            m_pField18 = nullptr;
            m_pField20 = nullptr;
            m_pField28 = nullptr;
        }
        m_CachedSize = 0;
        memset(m_Fields30, 0, sizeof(m_Fields30));
        m_nField64 = 0;
    }
    CMsgPlayerCombatResult(const CMsgPlayerCombatResult& from) : CMsgPlayerCombatResult() { CopyFrom(from); }
    void Clear(); // src: client.dll:0x375850
    void MergeFrom(const CMsgPlayerCombatResult& from); // src: client.dll:0x376eb0
    void CopyFrom(const CMsgPlayerCombatResult& from) {
        if (&from == this) return;
        Clear();
        MergeFrom(from);
    }
    CMsgPlayerCombatResult& operator=(const CMsgPlayerCombatResult& from) { CopyFrom(from); return *this; }
};

namespace panorama {

class IUIEvent {
public:
    virtual ~IUIEvent() {}
    virtual const CPanelPtr<IUIPanel>& GetTargetPanelPtr() const = 0;
    virtual void GetEventDetails() = 0;
    virtual CUIEventType GetEventType() const = 0;
    virtual bool CanBubble() const = 0;
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const = 0;
    virtual IUIEvent* Clone() const = 0;
};

class CUIEventBase : public IUIEvent {
public:
    CUIEventType m_EventType;          // +0x08
    CPanelPtr<IUIPanel> m_TargetPanel; // +0x0c

    CUIEventBase(CUIEventType eventType, const IUIPanel* pTarget) {
        m_EventType = eventType;
        m_TargetPanel = pTarget;
    }

    virtual ~CUIEventBase() override {}
    virtual const CPanelPtr<IUIPanel>& GetTargetPanelPtr() const override { return m_TargetPanel; }
    virtual void GetEventDetails() override {}
    virtual CUIEventType GetEventType() const override { return m_EventType; }
    virtual bool CanBubble() const override { return false; }
};

template <typename T0, typename T1>
class CUIEvent2 : public CUIEventBase {
public:
    typename std::decay<T0>::type m_Arg0;
    typename std::decay<T1>::type m_Arg1;
    CUIEvent2(const CUIEventType& eventType, const IUIPanel* pTarget, T0 a0, T1 a1)
        : CUIEventBase(eventType, pTarget) {
        m_Arg0 = a0;
        m_Arg1 = a1;
    }
    virtual ~CUIEvent2() override {}
    virtual IUIEvent* Clone() const override {
        return new CUIEvent2<T0, T1>(GetEventType(), GetTargetPanelPtr().Get(), m_Arg0, m_Arg1);
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1)> fn(del);
        return fn(m_Arg0, m_Arg1);
    }
};

template <typename T0, typename T1, typename T2>
class CUIEvent3 : public CUIEventBase {
public:
    typename std::decay<T0>::type m_Arg0;
    typename std::decay<T1>::type m_Arg1;
    typename std::decay<T2>::type m_Arg2;
    CUIEvent3(const CUIEventType& eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2)
        : CUIEventBase(eventType, pTarget) {
        m_Arg0 = a0;
        m_Arg1 = a1;
        m_Arg2 = a2;
    }
    virtual ~CUIEvent3() override {}
    virtual IUIEvent* Clone() const override {
        return new CUIEvent3<T0, T1, T2>(GetEventType(), GetTargetPanelPtr().Get(), m_Arg0, m_Arg1, m_Arg2);
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1, T2)> fn(del);
        return fn(m_Arg0, m_Arg1, m_Arg2);
    }
};

} // namespace panorama

void ForceEmit_CUIEventPbBatch32(const CUIEventType& t, const panorama::IUIPanel* p,
    PlayerSlot_t slot,
    const CMsgPlayerCombatResult& m3,
    bool bFlag) {
    volatile void* sink = nullptr; // volatile: force emission of constructor instantiations
    sink = new panorama::CUIEvent2<PlayerSlot_t, const CMsgPlayerCombatResult&>(t, p, slot, m3);
    sink = new panorama::CUIEvent3<PlayerSlot_t, const CMsgPlayerCombatResult&, bool>(t, p, slot, m3, bFlag);
    (void)sink;
}
