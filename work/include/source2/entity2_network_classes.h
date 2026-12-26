#pragma once
// src: RTTI .?AV?$CEntity2NetworkClasses@VClientClass@@@@ (client.dll vtable 0xe4fe80), .?AV?$CEntity2NetworkClasses@VServerClass@@@@
//      (server.dll vtable 0xef0658): for every networked entity, by entity index, its network class and send state.
//      Member layout from slot 0 (client.dll:0x71cad0, server.dll:0x76a300), which fills one entry.
#include <stddef.h>
#include <stdint.h>

#include "entity_common.h"
#include "entity_handle_parts.h"
#include "entityindex.h"
#include "tier1/utlmap.h"

class ClientClass;
class ServerClass;

// src: stored map name CUtlMap<int,struct Entity2Networkable_t,unsigned short,...> (server.dll:0xeec610, client.dll:0xe4e0b0).
// guess: every member name.
struct Entity2Networkable_t {
    void* m_pNetworkClass = nullptr;          // +0x00 ServerClass or ClientClass
    CEntityIdentity* m_pIdentity = nullptr;   // +0x08
    CEntityInstance* m_pInstance = nullptr;   // +0x10
    void* m_pUserData = nullptr;              // +0x18 set by slot 3
    void* m_pUnk20 = nullptr;                 // +0x20 only cleared so far
    void* m_pUnk28 = nullptr;                 // +0x28 only cleared so far
    int m_nIdentityFlagsHigh = 0;             // +0x30 the identity's +0x34
    int m_nSerialNumber = -1;                 // +0x34
    int m_nEntityIndex = -1;                  // +0x38
    bool m_bUnk3C = false;                    // +0x3c result of the entity's virtual at +0x4a0
};
static_assert(sizeof(Entity2Networkable_t) == 0x40, "Entity2Networkable_t size");
static_assert(offsetof(Entity2Networkable_t, m_pUserData) == 0x18, "Entity2Networkable_t::m_pUserData");

template <typename NETWORK_CLASS>
class CEntity2NetworkClasses {
public:
    // guess: all four names
    virtual void AddEntity(CEntityInstance* pEntity);                      // slot 0
    virtual const void* GetClasses() const;                                // slot 1 guess: returns the map
    virtual void RemoveEntity(CEntityInstance* pEntity);                   // slot 2 (client.dll:0x71c970, server.dll:0x76a1a0: open, see PARKED.md)
    virtual void SetUserData(CEntityInstance* pEntity, void* pUserData);   // slot 3 (client.dll:0x71c870, server.dll:0x76a0a0)

    void* m_pUnk08; // +0x08 not read by the four slots
    CUtlMap<int, Entity2Networkable_t, unsigned short> m_Entities; // +0x10
};
static_assert(offsetof(CEntity2NetworkClasses<ClientClass>, m_Entities) == 0x10, "CEntity2NetworkClasses::m_Entities");

// src: public Source 2 SDK CEntityInstance::GetRefEHandle over the two-part handle (entity_handle_parts.h)
inline CEntityHandle EntityRefHandle(const CEntityInstance* pEntity) {
    if (pEntity->m_pEntity)
        return CEntityHandle(GetRefEHandleParts(pEntity).m_Index);
    return CEntityHandle();
}

// src: public Source 2 SDK CEntityHandle::GetEntryIndex, which returns a CEntityIndex (ENT_ENTRY_MASK for the invalid handle)
inline CEntityIndex HandleEntryIndex(const CEntityHandle& hEntity) {
    if (hEntity.IsValid())
        return CEntityIndex(hEntity.m_Index & CEntityHandle::ENT_ENTRY_MASK);
    return CEntityIndex(CEntityHandle::ENT_ENTRY_MASK);
}

template <typename NETWORK_CLASS>
void CEntity2NetworkClasses<NETWORK_CLASS>::SetUserData(CEntityInstance* pEntity, void* pUserData) {
    int nIndex = m_Entities.FindKey(HandleEntryIndex(EntityRefHandle(pEntity)).Get());
    if (nIndex != m_Entities.InvalidIndex())
        m_Entities[nIndex].m_pUserData = pUserData;
}
