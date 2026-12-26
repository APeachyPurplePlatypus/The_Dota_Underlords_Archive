#pragma once
// src: schema server.dll.json CAttributeManager (sizeof 0x68) and CAttributeManager::cached_attribute_float_t (sizeof 0x18); public
//      Source SDK attribute_manager.h names. The notifications go to the manager's own slot 2 (server.dll:0x9db130).
// Server form: define GAME_DLL before the includes. server_econ_entity.h has an older view without the networked members
// (server::CAttributeManager); the schema class ops sources carry private copies.
#include <stddef.h>
#include <stdint.h>

#include "entity_handle_parts.h"
#include "networkvar.h"
#include "tier1/utlvector.h"
#include "tier1_containers.h"

// public SDK CEntityHandle::Get through the entity list
inline CEntityIdentity* IdentityFromHandle(const CEntityHandle& hEntity) {
    if (hEntity.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int nEntry = EntityHandleEntryIndex(hEntity);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nEntry / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[nEntry % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index)
        return nullptr;
    return pIdentity;
}

inline CBaseEntity* EntityFromHandle(const CEntityHandle& hEntity) {
    CEntityIdentity* pIdentity = IdentityFromHandle(hEntity);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

// guess: name. A networked entity handle whose assignment compares the entities, not the handle values (public SDK CHandle
// operator!= on Get(); server.dll:0x9db13c looks up both handles).
template <class H, class Changer>
class CNetworkHandleByEntity {
public:
    const H& Set(const H& val) {
        if (m_Value.Get() != val.Get()) {
            Changer::NetworkStateChanged(this);
            m_Value = val;
        }
        return m_Value;
    }
    const H& operator=(const H& val) { return Set(val); }
    const H& operator=(const CNetworkHandleByEntity& val) { return Set(val.m_Value); }

    H m_Value;
};

// src: public Source SDK ehandle.h: two handles are equal when they give the same entity. server_entity_handle_list.h has the same
//      operator for the sources with the full entity headers, which cannot be included beside this file.
template <class T>
inline bool operator==(const CHandle<T>& hLeft, const CHandle<T>& hRight) {
    return EntityFromHandle(hLeft) == EntityFromHandle(hRight);
}

class CAttributeManager;

// src: RTTI .?AVIHasAttributes@@; public TF2 SDK ihasattributes.h names. Slots: server.dll:0x9942d0 (1, 3), 0x9957c0 (5)
class IHasAttributes {
public:
    virtual ~IHasAttributes() {}
    virtual CAttributeManager* GetAttributeManager() = 0;   // slot 1
    virtual CAttributeManager* GetAttributeContainer() = 0; // slot 2
    virtual CBaseEntity* GetAttributeOwner() = 0;           // slot 3
    virtual void* GetAttributeList() = 0;                   // slot 4
    virtual void ReapplyProvision() = 0;                    // slot 5
};

enum attributeprovidertypes_t { PROVIDER_GENERIC, PROVIDER_WEAPON }; // public TF2 SDK

class CAttributeManager {
public:
    typedef CAttributeManager ThisClass;

    struct cached_attribute_float_t {
        float flIn;                  // +0x00
        CUtlSymbolLarge iAttribHook; // +0x08
        float flOut;                 // +0x10
    };

    virtual void* Schema_DynamicBinding();                                                              // slot 0
    virtual void Am1();                                                                                 // slot 1
    virtual void NetworkStateChanged(uint32_t nOffset, int nIndex, ChangeAccessorFieldPathIndex_t path); // slot 2
    virtual void Am3();                                                                                 // slot 3
    virtual void Am4();                                                                                 // slot 4
    virtual void Am5();                                                                                 // slot 5
    // public TF2 SDK attribute_manager.h names
    virtual void InitializeAttributes(CBaseEntity* pEntity); // slot 6, server.dll:0x9938b0
    // slot 7, server.dll:0x9942d0, client.dll:0x8dccd0
    virtual float ApplyAttributeFloat(float flValue, CBaseEntity* pInitiator, CUtlSymbolLarge iszAttribHook,
                                      CUtlVector<CBaseEntity*>* pItemList);
    virtual void OnAttributeValuesChanged();                 // slot 8, server.dll:0x9db260
    // slot 9, server.dll:0x9940e0, client.dll:0x8dcae0 (slot 11 of the client class)
    virtual float ApplyAttributeFloatWrapper(float flValue, CBaseEntity* pInitiator, CUtlSymbolLarge iszAttribHook,
                                             CUtlVector<CBaseEntity*>* pItemList);

    // public TF2 SDK names
    void ClearCache();                               // server.dll:0x993df0
    void StopProvidingTo(CBaseEntity* pProvider);    // server.dll:0x9939b0
    bool IsBeingProvidedToBy(CBaseEntity* pEntity) const; // server.dll:0x993fb0
    void RemoveProvider(CBaseEntity* pProvider);     // expanded in StopProvidingTo

    CAttributeManager& operator=(const CAttributeManager& src); // server.dll:0x9db050

    class NetworkVar_m_hOuter {
    public:
        static void NetworkStateChanged(void* pVar) {
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, m_hOuter), ChangeAccessorFieldPathIndex_t());
        }
    };

    CUtlVector<CHandle<CBaseEntity> > m_Providers;                         // +0x08
    CUtlVector<CHandle<CBaseEntity> > m_Receivers;                         // +0x20
    CNetworkVar(int, m_iReapplyProvisionParity);                           // +0x38
    CNetworkHandleByEntity<CHandle<CBaseEntity>, NetworkVar_m_hOuter> m_hOuter; // +0x3c
    bool m_bPreventLoopback;                                               // +0x40
    CNetworkVar(int, m_ProviderType);                                      // +0x44 attributeprovidertypes_t
    CUtlVector<cached_attribute_float_t> m_CachedResults;                  // +0x48
    int m_iOldReapplyProvisionParity;                                      // +0x60 guess: name
};
static_assert(sizeof(CAttributeManager::cached_attribute_float_t) == 0x18, "cached_attribute_float_t size");
static_assert(offsetof(CAttributeManager, m_CachedResults) == 0x48, "CAttributeManager::m_CachedResults");
static_assert(sizeof(CAttributeManager) == 0x68, "CAttributeManager size");
