#pragma once
// Networked variable wrappers shared by client.dll and server.dll sources (public Source SDK 2013 networkvar.h:
// CNetworkVarBase<Type, Changer> and the CNetworkVar( type, name ) member macro, in the Source 2 shape).
// guess: the template is spelled CNetworkVariableBase here because the SDK name CNetworkVarBase is still defined by
// client_networkvar.h (one parameter, client only) and by two private server headers (work/src/server.dll/include/
// w145_netvar.h and networkvar.h: 56 recorded units). No recorded symbol contains the template name, so renaming it
// once those users are converted is byte- and symbol-neutral.
// src: a networked member is default-constructed to zero and an assignment writes only when the value differs
//      (client.dll:0x2995d0 VPhysicsCollisionAttribute_t class ops, op 1: `cmp; je; mov` per member). On the server the
//      same assignment first reports the change to the object that holds the member: `this - offsetof(member)` is the
//      holder, and its virtual NetworkStateChanged receives (member offset, -1, default path index 0xffff)
//      (server.dll:0x3dfcf0, the out-of-line copy assignment of VPhysicsCollisionAttribute_t: `mov edx,<offset>;
//      movzx r9d,si; lea r8d,[rdx-<offset+1>]; call [vtable+8]`, then the value is re-read from the source and stored).
// Which form a translation unit gets is the SDK's module switch: server sources define GAME_DLL before their includes
// (the SDK passes it on the compiler command line); without it the client form is used.
#include <stddef.h>
#include <stdint.h>

// The path-index argument of NetworkStateChanged (moved here unchanged from server_fog.h; the default value 0xffff is
// what every notification of a directly held member passes).
struct ChangeAccessorFieldPathIndex_t {
    ChangeAccessorFieldPathIndex_t() : m_Value(0xffff) {}
    ChangeAccessorFieldPathIndex_t(uint16_t v) : m_Value(v) {}
    uint16_t m_Value;
};
static_assert(sizeof(ChangeAccessorFieldPathIndex_t) == 2, "ChangeAccessorFieldPathIndex_t size");

// guess: name. The client side of the SDK's per-member Changer class: no notification.
struct CNetworkVarNoChange {
    static void NetworkStateChanged(void* pVar) {}
};

template <class T, class Changer = CNetworkVarNoChange>
class CNetworkVariableBase {
public:
    CNetworkVariableBase() { m_Value = 0; }
    // guess: a member constructed with an initial value stores it and reports the member unconditionally (server
    // timers: server.dll:0x44a6c0 IntervalTimer `mov [p+8],-1.0f; NetworkStateChanged(8)`, 0x44a820 CountdownTimer the
    // same for m_duration then m_timestamp, in declaration order: no zero store, no compare).
    explicit CNetworkVariableBase(const T& val) : m_Value(val) { Changer::NetworkStateChanged(this); }

    const T& Set(const T& val) {
        if (m_Value != val) {
            Changer::NetworkStateChanged(this);
            m_Value = val;
        }
        return m_Value;
    }
    const T& operator=(const T& val) { return Set(val); }
    const T& operator=(const CNetworkVariableBase<T, Changer>& val) { return Set(val.m_Value); }
    operator const T&() const { return m_Value; }
    const T& Get() const { return m_Value; }

    T m_Value;
};

// Networked entity handle (SDK CNetworkHandleBase): the handle's own constructor leaves it invalid; assignment compares
// the handle value (client.dll:0x29b090 C_fogplayerparams_t op 1: `cmp dword; je; mov`; server.dll:0x3dd940 reports
// offset 8 before the store).
template <class H, class Changer = CNetworkVarNoChange>
class CNetworkHandleBase {
public:
    const H& Set(const H& val) {
        if (m_Value.m_Index != val.m_Index) {
            Changer::NetworkStateChanged(this);
            m_Value = val;
        }
        return m_Value;
    }
    const H& operator=(const H& val) { return Set(val); }
    const H& operator=(const CNetworkHandleBase<H, Changer>& val) { return Set(val.m_Value); }
    operator const H&() const { return m_Value; }
    const H& Get() const { return m_Value; }

    H m_Value;
};

// The notification step shared by every networked member (guess: name): the holder is `member - offset`; it is told
// the member offset, array index -1 and the path index. Passing the path index through this helper is what gives the
// shipped argument set-up order (offset, path index, this, -1: server.dll:0x3dd940 op 1).
template <class TOuter>
inline void NetworkVarStateChanged(void* pVar, uint32_t nOffset, ChangeAccessorFieldPathIndex_t path) {
    TOuter* pOuter = reinterpret_cast<TOuter*>(static_cast<char*>(pVar) - nOffset);
    pOuter->NetworkStateChanged(nOffset, -1, path);
}

// CNetworkVar( type, name ): a networked member of the class whose `ThisClass` typedef is in scope.
#ifdef GAME_DLL
#define CNetworkVar(type, name)                                                                              \
    class NetworkVar_##name {                                                                                \
    public:                                                                                                  \
        static void NetworkStateChanged(void* pVar) {                                                        \
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, name), ChangeAccessorFieldPathIndex_t()); \
        }                                                                                                    \
    };                                                                                                       \
    CNetworkVariableBase<type, NetworkVar_##name> name
#define CNetworkHandle(type, name)                                                                           \
    class NetworkVar_##name {                                                                                \
    public:                                                                                                  \
        static void NetworkStateChanged(void* pVar) {                                                        \
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, name), ChangeAccessorFieldPathIndex_t()); \
        }                                                                                                    \
    };                                                                                                       \
    CNetworkHandleBase<CHandle<type>, NetworkVar_##name> name
#else
#define CNetworkVar(type, name) CNetworkVariableBase<type> name
#define CNetworkHandle(type, name) CNetworkHandleBase<CHandle<type> > name
#endif
