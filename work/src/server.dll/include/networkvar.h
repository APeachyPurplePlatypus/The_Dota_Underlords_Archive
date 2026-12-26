#pragma once
// src: Source networkvar.h idiom (CNetworkVar / CNetworkVarBase<Type, Changer> / NETWORK_VAR_START),
//      adapted to the Source 2 entity notification CBaseEntity::NetworkStateChanged(nOffset, nArrayIndex,
//      ChangeAccessorFieldPathIndex_t) at vtable +0xa0 (declared in work/include/source2/server_entities.h).
// A networked member is a CNetworkVarBase<Type, NetworkVar_<name>>. Assigning compares, calls the per-member
// changer, which recovers the outer entity from the member address and notifies it, then stores the value.
// Evidence: networked setters in server.dll load the call arguments as r9 (path index), rcx (outer entity),
// edx (offset), r8 (array index). That order is what this changer gives (its default path argument is
// built before the outer pointer is recovered); an explicit NetworkStateChanged() call on the entity gives
// r9, edx, r8, rcx instead (server.dll 0x8bfd40). See work/notes/networkvar-arg-order.md.
#include <stddef.h>

#include "../../../include/source2/server_fog.h" // ChangeAccessorFieldPathIndex_t

template <class Type, class Changer>
class CNetworkVarBase {
public:
    template <class C>
    const Type& operator=(const C& val) {
        return Set((const Type)val);
    }

    // The new value is taken by value: shipped setters keep it in a register across the notification call even
    // when it comes from another member or from a local whose address was passed out (0x8775e0, 0x3c0130).
    const Type& Set(const Type val) {
        if (m_Value != val) {
            NetworkStateChanged();
            m_Value = val;
        }
        return m_Value;
    }

    const Type& Get() const { return m_Value; }
    operator const Type&() const { return m_Value; }

protected:
    void NetworkStateChanged() { Changer::NetworkStateChanged(this); }

    Type m_Value;
};

// Declares the changer for member `name` of the enclosing class (which typedefs ThisClass).
#define NETWORK_VAR_START(type, name)                                                                        \
    class NetworkVar_##name;                                                                                  \
    friend class NetworkVar_##name;                                                                           \
    typedef ThisClass MakeANetworkVar_##name;                                                                 \
    class NetworkVar_##name {                                                                                 \
    public:                                                                                                   \
        static inline int GetOffset() { return (int)offsetof(MakeANetworkVar_##name, name); }                 \
        static inline void NetworkStateChanged(void* ptr, int nArrayIndex = -1,                               \
                                               ChangeAccessorFieldPathIndex_t nPathIndex = ChangeAccessorFieldPathIndex_t()) { \
            ((MakeANetworkVar_##name*)(((char*)ptr) - GetOffset()))->NetworkStateChanged(GetOffset(), nArrayIndex, nPathIndex); \
        }                                                                                                     \
    };

#define NETWORK_VAR_END(type, name, base) base<type, NetworkVar_##name> name;

#define CNetworkVar(type, name) \
    NETWORK_VAR_START(type, name) \
    NETWORK_VAR_END(type, name, CNetworkVarBase)
