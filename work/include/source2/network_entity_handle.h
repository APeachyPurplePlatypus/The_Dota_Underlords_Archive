#pragma once
// src: Source SDK networkvar.h CNetworkHandleBase<Type, Changer>::Set(const Type* val): compare the entity the handle
//      refers to, notify the holder, assign, return val. server.dll:0x813780 and eight more instances (219 B each),
//      one per networked entity handle member.
// guess: CNetworkEntityHandle is split from the shared CNetworkHandleBase (networkvar.h), which has the handle-by-value
//      Set only and takes the handle type instead of the entity type.

#include <stddef.h>

#include "source2/entity_handle_parts.h"
#include "source2/networkvar.h"

template <class Type, class Changer>
class CNetworkEntityHandle : public CNetworkHandleBase<CHandle<Type>, Changer> {
public:
    const Type* Set(const Type* val);
    const Type* operator=(const Type* val) { return Set(val); }

    CBaseEntity* GetEntity() const {
        CEntityIdentity* pIdentity = GetIdentity();
        return pIdentity ? pIdentity->m_pInstance : nullptr;
    }

private:
    CEntityIdentity* GetIdentity() const {
        const CEntityHandle& hEntity = this->m_Value;
        if (hEntity.m_Index > 0xFFFFFFFDu) {
            return nullptr;
        }
        int nEntry = EntityHandleEntryIndex(hEntity);
        CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nEntry / 512];
        if (!pChunk) {
            return nullptr;
        }
        CEntityIdentity* pIdentity = &pChunk[nEntry % 512];
        if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index) {
            return nullptr;
        }
        return pIdentity;
    }
};

template <class Type, class Changer>
const Type* CNetworkEntityHandle<Type, Changer>::Set(const Type* val) {
    if (GetEntity() != val) {
        Changer::NetworkStateChanged(this);
        SetHandlePartsFromEntity(this->m_Value, val);
    }
    return val;
}

// The changer of a handle member that its class declares as a plain handle (NETWORK_VAR_START in the SDK, where it is
// nested in the holder). guess: the name carries the holder because it sits at namespace scope here.
#define NETWORK_HANDLE_CHANGER(holder, name)                                                                     \
    struct holder##_NetworkVar_##name {                                                                          \
        static void NetworkStateChanged(void* pVar) {                                                            \
            NetworkVarStateChanged<holder>(pVar, offsetof(holder, name), ChangeAccessorFieldPathIndex_t());       \
        }                                                                                                        \
    }
