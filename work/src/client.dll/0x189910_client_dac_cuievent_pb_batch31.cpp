// src: client.dll batch 31 (gem-w4 r19) - CUIEvent1 protobuf constructors
//   0x189910: CUIEvent1<const CMsgGameModeState&>::CUIEvent1 (300 B)
//   0x18a840: CUIEvent1<const CMsgServerToClientChatMsg&>::CUIEvent1 (365 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <string>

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

extern void ClearUnknownFieldsSlow_9cb140(void* pUnknown); // src: client.dll:0x9cb140

struct InternalMetadataWithArenaBase {
    uintptr_t m_Ptr;
    InternalMetadataWithArenaBase() : m_Ptr(0) {}
    inline bool HaveUnknownFields() const { return (m_Ptr & 1u) != 0; }
    inline void DoClear() {
        if (HaveUnknownFields()) {
            void** ppContainer = reinterpret_cast<void**>(m_Ptr & ~static_cast<uintptr_t>(1));
            if (*ppContainer != nullptr) {
                ClearUnknownFieldsSlow_9cb140(ppContainer);
            }
        }
    }
};

struct ArenaStringPtr {
    std::string* m_pPtr;
    inline void ClearToEmptyNoArena(const std::string*) {
        m_pPtr->clear();
    }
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

// ---- CMsgGameModeState (vtbl 0xdc0508, default 0x1135960, once 0x118a640, init 0x36b320) ----
extern void* g_pVtbl_CMsgGameModeState;           // src: client.dll:0xdc0508
extern int64_t g_Once_CMsgGameModeState;          // src: client.dll:0x118a640
extern void InitDefaults_CMsgGameModeState();     // src: client.dll:0x36b320

class CMsgGameModeState {
public:
    void* m_pVtbl;
    google::protobuf::internal::InternalMetadataWithArenaBase m_InternalMetadata; // +0x08
    uint32_t m_HasBits[1]; // +0x10
    int32_t m_CachedSize;  // +0x14
    uint64_t m_pField18;   // +0x18
    int32_t m_nField20;    // +0x20
    int32_t m_nField24;    // +0x24

    static CMsgGameModeState _default_instance_; // src: client.dll:0x1135960

    CMsgGameModeState() : m_pVtbl(&g_pVtbl_CMsgGameModeState), m_InternalMetadata() {
        memset(m_HasBits, 0, sizeof(m_HasBits));
        if (this != &_default_instance_) {
            GoogleOnceInit_pb(&g_Once_CMsgGameModeState, &InitDefaults_CMsgGameModeState);
        }
        m_CachedSize = 0;
        m_nField20 = 0;
    }
    CMsgGameModeState(const CMsgGameModeState& from) : CMsgGameModeState() { CopyFrom(from); }
    void Clear() {
        memset(m_HasBits, 0, sizeof(m_HasBits));
        m_InternalMetadata.DoClear();
    }
    void MergeFrom(const CMsgGameModeState& from); // src: client.dll:0x39e1f0
    void CopyFrom(const CMsgGameModeState& from) {
        if (&from == this) return;
        Clear();
        MergeFrom(from);
    }
    CMsgGameModeState& operator=(const CMsgGameModeState& from) { CopyFrom(from); return *this; }
};

// ---- CMsgServerToClientChatMsg (vtbl 0xdb74d8, default 0x1134b80, once 0x118a3a8, init 0x36e1a0) ----
extern void* g_pVtbl_CMsgServerToClientChatMsg;       // src: client.dll:0xdb74d8
extern int64_t g_Once_CMsgServerToClientChatMsg;      // src: client.dll:0x118a3a8
extern void InitDefaults_CMsgServerToClientChatMsg(); // src: client.dll:0x36e1a0
extern const std::string g_FixedEmptyString_1115c10;  // src: client.dll:0x1115c10

class CMsgServerToClientChatMsg {
public:
    void* m_pVtbl;
    google::protobuf::internal::InternalMetadataWithArenaBase m_InternalMetadata; // +0x08
    uint32_t m_HasBits[1]; // +0x10
    int32_t m_CachedSize;  // +0x14
    google::protobuf::internal::ArenaStringPtr m_Str18; // +0x18
    uint32_t m_Fields20[7]; // +0x20..+0x3b
    int32_t m_nField3c;     // +0x3c

    static CMsgServerToClientChatMsg _default_instance_; // src: client.dll:0x1134b80

    CMsgServerToClientChatMsg() : m_pVtbl(&g_pVtbl_CMsgServerToClientChatMsg), m_InternalMetadata() {
        memset(m_HasBits, 0, sizeof(m_HasBits));
        if (this != &_default_instance_) {
            GoogleOnceInit_pb(&g_Once_CMsgServerToClientChatMsg, &InitDefaults_CMsgServerToClientChatMsg);
        }
        m_CachedSize = 0;
        m_Str18.m_pPtr = const_cast<std::string*>(&g_FixedEmptyString_1115c10);
        memset(m_Fields20, 0, sizeof(m_Fields20) + sizeof(m_nField3c));
    }
    CMsgServerToClientChatMsg(const CMsgServerToClientChatMsg& from) : CMsgServerToClientChatMsg() { CopyFrom(from); }
    void Clear() {
        uint32_t cached_has_bits = m_HasBits[0];
        if (cached_has_bits & 0x00000001u) {
            m_Str18.ClearToEmptyNoArena(&g_FixedEmptyString_1115c10);
        }
        if (cached_has_bits & 0x000000feu) {
            memset(m_Fields20, 0, sizeof(m_Fields20));
        }
        m_nField3c = 0;
        memset(m_HasBits, 0, sizeof(m_HasBits));
        m_InternalMetadata.DoClear();
    }
    void MergeFrom(const CMsgServerToClientChatMsg& from); // src: client.dll:0x3c3ba0
    void CopyFrom(const CMsgServerToClientChatMsg& from) {
        if (&from == this) return;
        Clear();
        MergeFrom(from);
    }
    CMsgServerToClientChatMsg& operator=(const CMsgServerToClientChatMsg& from) { CopyFrom(from); return *this; }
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

template <typename T0>
class CUIEvent1 : public CUIEventBase {
public:
    typename std::decay<T0>::type m_Arg0;
    CUIEvent1(const CUIEventType& eventType, const IUIPanel* pTarget, T0 a0)
        : CUIEventBase(eventType, pTarget) { m_Arg0 = a0; }
    virtual ~CUIEvent1() override {}
    virtual IUIEvent* Clone() const override {
        return new CUIEvent1<T0>(GetEventType(), GetTargetPanelPtr().Get(), m_Arg0);
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0)> fn(del);
        return fn(m_Arg0);
    }
};

} // namespace panorama

void ForceEmit_CUIEventPbBatch31(const CUIEventType& t, const panorama::IUIPanel* p,
    const CMsgGameModeState& m1,
    const CMsgServerToClientChatMsg& m4) {
    volatile void* sink = nullptr; // volatile: force emission of constructor instantiations
    sink = new panorama::CUIEvent1<const CMsgGameModeState&>(t, p, m1);
    sink = new panorama::CUIEvent1<const CMsgServerToClientChatMsg&>(t, p, m4);
    (void)sink;
}
