#pragma once
// src: Source networkvar.h idiom, as in work/src/server.dll/include/networkvar.h (see work/notes/networkvar-arg-order.md): assigning a
// CNetworkVar member compares, calls the per-member changer with the member's address, then stores the value.
// The shared entity header declares many networked members as plain values (m_spawnflags, the m_Local fields); this header
// gives such a member its changer without changing the class. The path object is made after the owner is recovered, the
// "defaults of the virtual" row of the variant table in that note (argument order rcx, r9, edx, r8: server.dll:0x981ba0).
#include <stddef.h>

#include "server_entities.h"

#define NETWORK_VAR_CHANGER(ownerClass, member)                                                                                  \
    struct ownerClass##_NetworkVar_##member {                                                                                    \
        static void NetworkStateChanged(void* ptr) {                                                                             \
            ownerClass* pOuter = (ownerClass*)((char*)ptr - offsetof(ownerClass, member));                                       \
            pOuter->NetworkStateChanged(offsetof(ownerClass, member), -1, ChangeAccessorFieldPathIndex_t());                     \
        }                                                                                                                        \
    };

// The same for a member whose shipped setters build the path object first (argument order r9, rcx, edx, r8), as the CNetworkVar
// members of networkvar.h do (server.dll:0x8d1001, 0x96ba7b). Needs networkvar.h.
#define NETWORK_VAR_CHANGER_PATH_FIRST(ownerClass, member)                                                                       \
    struct ownerClass##_NetworkVar_##member {                                                                                    \
        static void NetworkStateChanged(void* ptr) {                                                                             \
            NetworkVarStateChanged<ownerClass>(ptr, offsetof(ownerClass, member), ChangeAccessorFieldPathIndex_t());             \
        }                                                                                                                        \
    };

// src: CNetworkVarBase<Type, Changer>::Set
template <class Changer, class Type>
inline const Type& SetNetworkVar(Type& var, const Type val) {
    if (var != val) {
        Changer::NetworkStateChanged(&var);
        var = val;
    }
    return var;
}
