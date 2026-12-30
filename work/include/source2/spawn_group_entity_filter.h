#pragma once
// Filters that pick the entities of a map's entity list to create.
// src: RTTI .?AVISpawnGroupEntityFilter@@, .?AVCRespawnEntitiesFilter@@ (vtable server.dll:0xef2d70); slot 1 server.dll:0x747300,
//      client.dll:0x706440 reads the source list from r9 and the result list from the stack.

#include "entity_common.h"
#include "tier1/utlvector.h"

class ISpawnGroupEntityFilter {
public:
    virtual void* GetSchemaBinding() const; // slot 0 guess: name (server.dll:0x420ab0)
    // slot 1 guess: name, and types of the first two arguments (not read by the two known filters)
    virtual void FilterEntities(void* pSpawnGroup, void* pContext, const CUtlVector<const CEntityKeyValues*>* pSource,
                                CUtlVector<const CEntityKeyValues*>* pResult) = 0;

    // src: server.dll:0x420930, client.dll:0x1b8610; guess: name
    CEntityKeyValues* FilterSingleEntity(uint32_t hSpawnGroup, bool bFlag, CEntityKeyValues* pKeyValues);
};

// Drops the entities that survive a round restart.
class CRespawnEntitiesFilter : public ISpawnGroupEntityFilter {
public:
    void FilterEntities(void* pSpawnGroup, void* pContext, const CUtlVector<const CEntityKeyValues*>* pSource,
                        CUtlVector<const CEntityKeyValues*>* pResult) override;
};

// Keeps only physics prop entities (prop_physics_clientside, prop_physics_multiplayer, prop_physics).
// src: RTTI .?AVCPhysPropEntitySpawnFilter@@ (vtable client.dll:0xe91810 slot 1: client.dll:0x875680)
class CPhysPropEntitySpawnFilter : public ISpawnGroupEntityFilter {
public:
    void FilterEntities(void* pSpawnGroup, void* pContext, const CUtlVector<const CEntityKeyValues*>* pSource,
                        CUtlVector<const CEntityKeyValues*>* pResult) override;
};
