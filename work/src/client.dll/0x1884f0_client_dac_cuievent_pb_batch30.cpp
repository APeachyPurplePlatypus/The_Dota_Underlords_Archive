// src: client.dll batch 30 (gem-w4 r18) - CUIEvent1/2/3 protobuf constructors
//   0x189910: CUIEvent1<const CMsgGameModeState&>::CUIEvent1 (300 B)
//   0x247140: CUIEvent1<const CMsgCombatDebugSnapshot&>::CUIEvent1 (300 B)
//   0x18b060: CUIEvent2<PlayerSlot_t, const CMsgPlayerCombatResult&>::CUIEvent2 (319 B)
//   0x1884f0: CUIEvent3<PlayerSlot_t, const CMsgPlayerCombatResult&, bool>::CUIEvent3 (330 B)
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

class MessageLite {
public:
    virtual ~MessageLite();
};

class Message : public MessageLite {
public:
    virtual ~Message();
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
    InternalMetadataWithArenaBase() {}
    inline bool HaveUnknownFields() const { return (m_Ptr & 1u) != 0; }
    inline void DoClear();
};

extern void ClearUnknownFieldsSlow_9cb140(void* pUnknown); // src: client.dll:0x9cb140

inline void InternalMetadataWithArenaBase::DoClear() {
    if (HaveUnknownFields()) {
        void** ppContainer = reinterpret_cast<void**>(m_Ptr & ~static_cast<uintptr_t>(1));
        if (*ppContainer != nullptr) {
            ClearUnknownFieldsSlow_9cb140(ppContainer);
        }
    }
}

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

struct PlayerSlot_t {
    uint8_t m_Value;
    PlayerSlot_t() : m_Value(0) {}
    PlayerSlot_t(uint8_t v) : m_Value(v) {}
};
static_assert(sizeof(PlayerSlot_t) == 1, "PlayerSlot_t size");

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

    CMsgGameModeState() {
        m_pVtbl = &g_pVtbl_CMsgGameModeState;
        m_InternalMetadata.m_Ptr = 0;
        memset(m_HasBits, 0, sizeof(m_HasBits));
        if (this != &_default_instance_) {
            GoogleOnceInit_pb(&g_Once_CMsgGameModeState, &InitDefaults_CMsgGameModeState);
        }
        m_CachedSize = 0;
        m_nField20 = 0;
    }
    CMsgGameModeState(const CMsgGameModeState& from) : CMsgGameModeState() { CopyFrom(from); }
    void Clear() {
        m_HasBits[0] = 0;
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

// ---- CMsgCombatDebugSnapshot (vtbl 0xdb7668, default 0x1133670, once 0x118a290, init 0x36be50) ----
extern void* g_pVtbl_CMsgCombatDebugSnapshot;       // src: client.dll:0xdb7668
extern int64_t g_Once_CMsgCombatDebugSnapshot;      // src: client.dll:0x118a290
extern void InitDefaults_CMsgCombatDebugSnapshot(); // src: client.dll:0x36be50

class CMsgCombatDebugSnapshot {
public:
    void* m_pVtbl;
    google::protobuf::internal::InternalMetadataWithArenaBase m_InternalMetadata; // +0x08
    uint32_t m_HasBits[1]; // +0x10
    int32_t m_CachedSize;  // +0x14
    void* m_pField18;      // +0x18
    void* m_pField20;      // +0x20
    void* m_pField28;      // +0x28
    void* m_pField30;      // +0x30
    void* m_pField38;      // +0x38
    void* m_pField40;      // +0x40

    static CMsgCombatDebugSnapshot _default_instance_; // src: client.dll:0x1133670

    CMsgCombatDebugSnapshot() {
        m_pVtbl = &g_pVtbl_CMsgCombatDebugSnapshot;
        m_InternalMetadata.m_Ptr = 0;
        memset(m_HasBits, 0, sizeof(m_HasBits));
        m_pField18 = nullptr;
        m_pField20 = nullptr;
        m_pField28 = nullptr;
        m_pField30 = nullptr;
        m_pField38 = nullptr;
        m_pField40 = nullptr;
        if (this != &_default_instance_) {
            GoogleOnceInit_pb(&g_Once_CMsgCombatDebugSnapshot, &InitDefaults_CMsgCombatDebugSnapshot);
        }
        m_CachedSize = 0;
    }
    CMsgCombatDebugSnapshot(const CMsgCombatDebugSnapshot& from) : CMsgCombatDebugSnapshot() { CopyFrom(from); }
    void Clear(); // src: client.dll:0x3aae90
    void MergeFrom(const CMsgCombatDebugSnapshot& from); // src: client.dll:0x3ab6c0
    void CopyFrom(const CMsgCombatDebugSnapshot& from) {
        if (&from == this) return;
        Clear();
        MergeFrom(from);
    }
    CMsgCombatDebugSnapshot& operator=(const CMsgCombatDebugSnapshot& from) { CopyFrom(from); return *this; }
};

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

    CMsgPlayerCombatResult() {
        m_pVtbl = &g_pVtbl_CMsgPlayerCombatResult;
        m_InternalMetadata.m_Ptr = 0;
        memset(m_HasBits, 0, sizeof(m_HasBits));
        m_pField18 = nullptr;
        m_pField20 = nullptr;
        m_pField28 = nullptr;
        if (this != &_default_instance_) {
            GoogleOnceInit_pb(&g_Once_CMsgPlayerCombatResult, &InitDefaults_CMsgPlayerCombatResult);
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

    CMsgServerToClientChatMsg() {
        m_pVtbl = &g_pVtbl_CMsgServerToClientChatMsg;
        m_InternalMetadata.m_Ptr = 0;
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
        if (m_HasBits[0] & 0x00000001u) {
            m_Str18.ClearToEmptyNoArena(&g_FixedEmptyString_1115c10);
        }
        if (m_HasBits[0] & 0x000000feu) {
            memset(m_Fields20, 0, sizeof(m_Fields20));
        }
        m_nField3c = 0;
        m_HasBits[0] = 0;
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

template <typename T>
struct CUIEventArgTraits {
    using StorageType = T;
    static T ToArg(const T& v) { return v; }
    static void Clear(T&) {}
};
template <>
struct CUIEventArgTraits<const CMsgGameModeState&> {
    using StorageType = CMsgGameModeState;
    static const CMsgGameModeState& ToArg(const CMsgGameModeState& v) { return v; }
    static void Clear(CMsgGameModeState&) {}
};
template <>
struct CUIEventArgTraits<const CMsgCombatDebugSnapshot&> {
    using StorageType = CMsgCombatDebugSnapshot;
    static const CMsgCombatDebugSnapshot& ToArg(const CMsgCombatDebugSnapshot& v) { return v; }
    static void Clear(CMsgCombatDebugSnapshot&) {}
};
template <>
struct CUIEventArgTraits<const CMsgPlayerCombatResult&> {
    using StorageType = CMsgPlayerCombatResult;
    static const CMsgPlayerCombatResult& ToArg(const CMsgPlayerCombatResult& v) { return v; }
    static void Clear(CMsgPlayerCombatResult&) {}
};
template <>
struct CUIEventArgTraits<const CMsgServerToClientChatMsg&> {
    using StorageType = CMsgServerToClientChatMsg;
    static const CMsgServerToClientChatMsg& ToArg(const CMsgServerToClientChatMsg& v) { return v; }
    static void Clear(CMsgServerToClientChatMsg&) {}
};

template <typename TStorage, typename T>
inline void UIEventArgSet(TStorage& to, const T& from) { to = from; }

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
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    CUIEvent1(const CUIEventType& eventType, const IUIPanel* pTarget, T0 a0)
        : CUIEventBase(eventType, pTarget) { UIEventArgSet(m_Arg0, a0); }
    virtual ~CUIEvent1() override { CUIEventArgTraits<T0>::Clear(m_Arg0); }
    virtual IUIEvent* Clone() const override {
        return new CUIEvent1<T0>(GetEventType(), GetTargetPanelPtr().Get(), CUIEventArgTraits<T0>::ToArg(m_Arg0));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0)> fn(del);
        return fn(CUIEventArgTraits<T0>::ToArg(m_Arg0));
    }
};

template <typename T0, typename T1>
class CUIEvent2 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    CUIEvent2(const CUIEventType& eventType, const IUIPanel* pTarget, T0 a0, T1 a1)
        : CUIEventBase(eventType, pTarget) { UIEventArgSet(m_Arg0, a0); UIEventArgSet(m_Arg1, a1); }
    virtual ~CUIEvent2() override { CUIEventArgTraits<T0>::Clear(m_Arg0); CUIEventArgTraits<T1>::Clear(m_Arg1); }
    virtual IUIEvent* Clone() const override {
        return new CUIEvent2<T0, T1>(GetEventType(), GetTargetPanelPtr().Get(),
                                     CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1)> fn(del);
        return fn(CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1));
    }
};

template <typename T0, typename T1, typename T2>
class CUIEvent3 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    typename CUIEventArgTraits<T2>::StorageType m_Arg2;
    CUIEvent3(const CUIEventType& eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2)
        : CUIEventBase(eventType, pTarget) { UIEventArgSet(m_Arg0, a0); UIEventArgSet(m_Arg1, a1); UIEventArgSet(m_Arg2, a2); }
    virtual ~CUIEvent3() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0); CUIEventArgTraits<T1>::Clear(m_Arg1); CUIEventArgTraits<T2>::Clear(m_Arg2);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIEvent3<T0, T1, T2>(GetEventType(), GetTargetPanelPtr().Get(),
                                         CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                         CUIEventArgTraits<T2>::ToArg(m_Arg2));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1, T2)> fn(del);
        return fn(CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1), CUIEventArgTraits<T2>::ToArg(m_Arg2));
    }
};

} // namespace panorama

void ForceEmit_CUIEventPbBatch30(const CUIEventType& t, const panorama::IUIPanel* p,
    const CMsgGameModeState& m1,
    const CMsgCombatDebugSnapshot& m2,
    PlayerSlot_t slot,
    const CMsgPlayerCombatResult& m3,
    bool bFlag,
    const CMsgServerToClientChatMsg& m4) {
    volatile void* sink = nullptr; // volatile: force emission of constructor instantiations
    sink = new panorama::CUIEvent1<const CMsgGameModeState&>(t, p, m1);
    sink = new panorama::CUIEvent1<const CMsgCombatDebugSnapshot&>(t, p, m2);
    sink = new panorama::CUIEvent2<PlayerSlot_t, const CMsgPlayerCombatResult&>(t, p, slot, m3);
    sink = new panorama::CUIEvent3<PlayerSlot_t, const CMsgPlayerCombatResult&, bool>(t, p, slot, m3, bFlag);
    sink = new panorama::CUIEvent1<const CMsgServerToClientChatMsg&>(t, p, m4);
    (void)sink;
}
