#pragma once
// src: public Source 2 SDK entityhandle.h: CEntityHandle is a union of m_Index and the m_Parts bit-fields
//      { m_EntityIndex : 15; m_Serial : 17; }, Init(iEntry, iSerialNumber) writes the two parts, and
//      Set(const CEntityInstance*) takes the entity's reference handle or the invalid index.
//      server.dll:0x8138e0..0x813928 (handle assignment inside CNetworkHandleBase<T, Changer>::Set).
// The shared CBaseHandle (tier1_containers.h) has m_Index only. Writing the two parts and the shift/or arithmetic of
// GetEntityRefEHandle (entity_spawner.h) give the same instructions but not the same register choice; this is the
// form of the networked handle setters.

#include "entity_common.h"

// guess: name (the SDK's union is part of CEntityHandle itself)
struct EntityHandleParts_t {
    EntityHandleParts_t() : m_Index(CEntityHandle::INVALID_EHANDLE_INDEX) {}
    EntityHandleParts_t(int iEntry, int iSerialNumber) {
        m_Parts.m_EntityIndex = iEntry;
        m_Parts.m_Serial = iSerialNumber;
    }

    union {
        uint32_t m_Index;
        struct {
            uint32_t m_EntityIndex : 15;
            uint32_t m_Serial : 17;
        } m_Parts;
    };
};
static_assert(sizeof(EntityHandleParts_t) == sizeof(CEntityHandle), "EntityHandleParts_t size");

// src: public SDK CEntityHandle::GetEntryIndex (ENT_ENTRY_MASK for the invalid handle)
inline int EntityHandleEntryIndex(const CEntityHandle& hEntity) {
    if (!hEntity.IsValid()) {
        return CEntityHandle::ENT_ENTRY_MASK;
    }
    return hEntity.m_Index & CEntityHandle::ENT_ENTRY_MASK;
}

// src: public SDK GetRefEHandle (serial number minus the EF_IS_INVALID_EHANDLE bit). The identity is read through the
//      entity each time: holding it in a local, or splitting off an identity member, swaps the setters' registers.
inline EntityHandleParts_t GetRefEHandleParts(const CEntityInstance* pEntity) {
    if (pEntity->m_pEntity) {
        return EntityHandleParts_t(
            EntityHandleEntryIndex(CEntityHandle(pEntity->m_pEntity->m_EHandle)),
            static_cast<int>(pEntity->m_pEntity->m_EHandle >> CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS) - static_cast<int>(pEntity->m_pEntity->m_flags & 1u));
    }
    return EntityHandleParts_t();
}

// src: public SDK CEntityHandle::Set(const CEntityInstance*)
inline void SetHandlePartsFromEntity(CEntityHandle& hEntity, const CEntityInstance* pEntity) {
    if (pEntity && pEntity->m_pEntity) {
        hEntity.m_Index = GetRefEHandleParts(pEntity).m_Index;
    } else {
        hEntity.m_Index = CEntityHandle::INVALID_EHANDLE_INDEX;
    }
}

// The same handle by shift and or. Which form a caller has is read from its code: SetHandlePartsFromEntity gives server.dll:0x9939b0
// (StopProvidingTo), HandleFromEntity gives 0x993b70 (AddProvider); neither gives both.
// src: public Source 2 SDK CEntityInstance::GetRefEHandle; guess: name
inline CBaseHandle HandleFromEntity(const CEntityInstance* pEnt) {
    if (!pEnt || !pEnt->m_pEntity)
        return CBaseHandle();
    CEntityIdentity* pId = pEnt->m_pEntity;
    uint32_t nHandle = pId->m_EHandle;
    int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) - static_cast<int32_t>(pId->m_flags & 1u);
    uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX) ? CBaseHandle::ENT_ENTRY_MASK : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
    return CBaseHandle((static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry);
}
