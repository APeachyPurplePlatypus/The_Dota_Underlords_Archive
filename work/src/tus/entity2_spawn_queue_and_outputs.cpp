// Entity spawn queueing and script native output descriptor registration.
// src: server.dll:0xb2bb30 / client.dll:0xa59970 (494 B x2, 6 chunks, CEntitySystem::QueueSpawnEntity)
//      server.dll:0xb3c0e0 / client.dll:0xa6d890 (345 B x2, 1 chunk, CScriptNativeOutputs::AddOutput)
// Canonical recipe: tier1 --toolset 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/entity_common.h"
#include "source2/entity_script_component.h"
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"

// Pending creation record stored in CEntitySystem::m_vecPendingCreation (+0xdd8).
// src: server.dll:0xb2bb30; guess: struct and member names.
struct PendingEntityCreation_t {
    PendingEntityCreation_t() : m_hEntity(CBaseHandle::INVALID_EHANDLE_INDEX) {}

    CEntityHandle m_hEntity;              // +0x00
    CBaseEntity* m_pEntity;               // +0x08
    const CEntityKeyValues* m_pKeyValues; // +0x10
    bool m_bNeedsKeyValues;               // +0x18
};

// src: server.dll:0xb2fd80 / client.dll:0xa5d690 (promotes an isolated identity with flag 0x800); guess: name.
extern CEntityIdentity* CEntitySystem_PromoteIsolatedIdentity(CEntitySystem* pSys, CEntityIdentity* pIdent);

void CEntitySystem::QueueSpawnEntity(CEntityIdentity* pEntity, const CEntityKeyValues* pKeyValues) {
    if (pEntity->m_flags & 0x800u) {
        pEntity = CEntitySystem_PromoteIsolatedIdentity(this, pEntity);
        if (!pEntity) {
            return;
        }
    }

    PendingEntityCreation_t& entry = (*reinterpret_cast<CUtlVector<PendingEntityCreation_t>*>(&m_vecPendingCreation))[
        reinterpret_cast<CUtlVector<PendingEntityCreation_t>*>(&m_vecPendingCreation)->AddToTail()];
    entry.m_bNeedsKeyValues = true;
    if (pEntity->m_flags & 0x1000u) {
        entry.m_bNeedsKeyValues = false;
    }
    if (pEntity->m_flags & 0x4000u) {
        entry.m_pEntity = pEntity->m_pInstance;
        entry.m_hEntity = CEntityHandle();
    } else {
        entry.m_pEntity = nullptr;
        uint32_t nHandle = pEntity->m_EHandle;
        int32_t nSerial = static_cast<int32_t>(nHandle >> CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS) -
                          static_cast<int32_t>(pEntity->m_flags & 1u);
        uint32_t nEntry = (nHandle == CEntityHandle::INVALID_EHANDLE_INDEX)
                              ? CEntityHandle::ENT_ENTRY_MASK
                              : (nHandle & CEntityHandle::ENT_ENTRY_MASK);
        entry.m_hEntity =
            CEntityHandle((static_cast<uint32_t>(nSerial) << CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry);
    }
    entry.m_pKeyValues = pKeyValues;
    if (pKeyValues) {
        const_cast<CEntityKeyValues*>(pKeyValues)->AddRef();
        const_cast<CEntityKeyValues*>(pKeyValues)->m_nLockCount++;
    }
}

// src: server.dll:0xb3c0e0 / client.dll:0xa6d890 (matches 0x18-byte EntityIOOutputDesc_t in
//      0xb3c8e0_CScriptComponent_FindOutputs.cpp; plain const char* at +0x10 reflects the
//      trivial default constructor of shipped CUtlSymbolLarge).
struct EntityIOOutputDesc_t {
    const char* m_pName;         // +0x00
    uint32_t m_nFlags;           // +0x08
    uint32_t m_nOutputOffset;    // +0x0c
    const char* m_pszSymName;    // +0x10
};
static_assert(sizeof(EntityIOOutputDesc_t) == 0x18, "EntityIOOutputDesc_t size");

void CScriptNativeOutputs::AddOutput(const char* pszName, const char* pszDescription) {
    int nIndex = m_vecOutputs.Count();
    char* pCopy;
    if (!pszName) {
        pCopy = nullptr;
    } else {
        size_t nLen = static_cast<int>(strlen(pszName));
        pCopy = static_cast<char*>(g_pMemAlloc->Alloc(nLen + 1));
        strcpy(pCopy, pszName);
    }
    EntityIOOutputDesc_t entry;
    entry.m_pName = pCopy;
    entry.m_nFlags = 0;
    entry.m_nOutputOffset = nIndex;
    EntityIOOutputDesc_t& dst = m_vecOutputs[m_vecOutputs.AddToTail()];
    dst = entry;
    dst.m_pszSymName = nullptr;
}
