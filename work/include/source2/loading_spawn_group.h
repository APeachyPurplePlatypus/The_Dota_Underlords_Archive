#pragma once
// src: RTTI (.?AVCLoadingSpawnGroup@@);
//      disasm server.dll:0x743020 (77 B) / 0x7430f0 (47 B), client.dll:0x702210 / 0x7022e0.
// Source 2 CLoadingSpawnGroup shared header (uses frozen tier1_containers.h CUtlString read-only).

#include <stddef.h>
#include <stdint.h>

#include "entity_spawner.h" // EntitySpawnInfo_t
#include "saverestore_file_data.h"
#include "tier1/utlscratchmemory.h"
#include "tier1/utlvector.h"
#include "tier1_containers.h"

class CUtlStringAssignable : public CUtlString {
public:
    CUtlStringAssignable& operator=(const char* src); // src: host.dll:0x2a1c70 (188B x3)
};

class CBaseEntity;

// The entities of a spawn group between their creation and their spawn. Slots: vtable server.dll:0xef2ef8 (14 slots, none of
// them a destructor). guess: slot names, from what each function does
class CLoadingSpawnGroup {
public:
    virtual int EntityCount() const;                      // slot 0, server.dll:0x742bb0
    virtual const EntitySpawnInfo_t* GetEntities() const; // slot 1, server.dll:0x296b70
    virtual bool IsEmpty();                               // slot 2, server.dll:0x743020
    virtual ISaveRestoreFileData* GetSaveRestoreData();   // slot 3, server.dll:0x743070
    virtual void SetMapAndLandmark(const char* pszMap, const char* pszLandmark); // slot 4, server.dll:0x7430f0
    virtual bool HasMapName() const;                      // slot 5, server.dll:0x743080
    virtual const char* GetMapName() const;               // slot 6, server.dll:0x7430b0
    virtual const char* GetLandmarkName() const;          // slot 7, server.dll:0x7430d0
    virtual void v08();
    virtual CBaseEntity* SpawnSingleEntity(int32_t nFlags, const matrix3x4_t* pTransform, int nCount,
                                           CEntityKeyValues* pKeyValues, int32_t nEntityIndex); // slot 9 (+0x48), server.dll:0x742780; guess: name
    virtual void SpawnEntities(); // slot 10, server.dll:0x742bc0: the entities are queued for their spawn and spawned
    // slot 11, server.dll:0x742cb0; name from its message. guess: parameter names, they are only handed on
    virtual void RestoreEntities(int nArg, void* pSource, void* pContext, void* pInfo, void* pResult);
    virtual void Release(); // slot 12, server.dll:0x742e80: the entities are queued for deletion, then the object is deleted

    CUtlVector<EntitySpawnInfo_t> m_vecEntities; // +0x08
    CUtlScratchMemoryPool m_MemoryPool;          // +0x20
    CSaveRestoreFileData m_State;                // +0x30 src: vtable server.dll:0xef3e50 stored in server.dll:0x742e80
    CUtlStringAssignable m_sMapName;             // +0x68
    CUtlStringAssignable m_sLandmarkName;        // +0x70
};
static_assert(sizeof(CLoadingSpawnGroup) == 0x78, "CLoadingSpawnGroup size");
static_assert(offsetof(CLoadingSpawnGroup, m_State) == 0x30, "CLoadingSpawnGroup::m_State");
static_assert(offsetof(CLoadingSpawnGroup, m_sMapName) == 0x68, "CLoadingSpawnGroup::m_sMapName");
static_assert(offsetof(CLoadingSpawnGroup, m_sLandmarkName) == 0x70, "CLoadingSpawnGroup::m_sLandmarkName");
