#pragma once
// src: public Source 2 SDK entity2/entitysystem.h (EntityInstanceIter_t family). Layout of this build from
//      server.dll:0xb2a3f0 / client.dll:0xa58020, which walks the entities of a class, or all entities with a class
//      name, through an optional filter; server.dll:0xb1ca70, 0xb1cc50 (constructors) and 0xb26d30.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "entity_common.h"
#include "entity_class_init.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

// src: RTTI .?AVIEntityFindFilter@@
class IEntityFindFilter {
public:
    virtual bool ShouldFindEntity(CEntityInstance* pEntity) = 0;
};

// public SDK name; this build has the active and the dormant list
enum EntityIterType_t {
    ENTITY_ITER_OVER_ACTIVE = 0,
    ENTITY_ITER_OVER_DORMANT = 1, // guess: name (the SDK calls the second list the dormant one)
};

bool EntityClassMatches(CEntityIdentity* pIdentity, const char* pszClassname); // src: server.dll:0xb152f0

// The two lookups behind the by-name iterator. guess: that they are written as members; the table's name is the SDK's.
struct CEntityNameSymbolTable : public CUtlSymbolTableLargeStorage {
    struct HashEntry_t {
        int32_t m_nHash;
        int32_t m_nVal;
    };

    CUtlSymbolLarge Find(const char* pString, int nLength) const; // src: server.dll:0xb26b00
    // src: public Source 2 SDK public/tier1/utlsymbollarge.h:261; expanded in CEntitySystem::ClearStringPool (server.dll:0xb26fe0)
    void RemoveAll();
};
class CEntitySystemNameLookup : public CEntitySystem {
public:
    CUtlVector<CEntityHandle>* GetEntityHandlesByName(const CUtlSymbolLarge& iszName); // src: server.dll:0xb26690, guess: name

    // The class of that name, or a null pointer; an error text is left in pError. guess: name
    CEntityClass* FindClassByName(const char* pszClassName, CUtlString* pError);    // src: server.dll:0xb25fe0, client.dll:0xa53b50
    CEntityClass* FindClassByCPPName(const char* pszClassName, CUtlString* pError); // src: server.dll:0xb261a0, client.dll:0xa53d10

    CUtlSymbolLarge FindPooledString(const char* pString) const {
        if (pString && pString[0] == '\0') {
            return CUtlSymbolLarge();
        }
        CUtlSymbolLarge iszFound = static_cast<const CEntityNameSymbolTable&>(m_SymbolTable).Find(pString, pString ? static_cast<int>(strlen(pString)) : 0);
        return iszFound;
    }
};

// src: str "CEntitySystem::BuildComponentRecursive" (work/src/server.dll/0xb20480_CEntitySystem_BuildComponentRecursive.cpp)
//      and CEntitySystem::BuildComponentsFromDataMap (server.dll:0xb24010 / client.dll:0xa51b80, 737 B x2).
struct CEntitySystemBuild : public CEntitySystem {
    bool BuildComponentRecursive(
        CEntityClass* pClass,
        bool* pSeenComponents,
        const char* pszComponentName,
        size_t nOffset,
        int* pHelperCount,
        CEntityClass::ComponentHelper_t* pHelpers,
        const bool* pDerivedContained,
        int nComponentIndex);

    void BuildComponentsFromDataMap(
        CEntityClass* pClass,
        bool* pSeenComponents,
        const datamap_t* pDataMap,
        size_t nBaseOffset,
        int* pHelperCount,
        CEntityClass::ComponentHelper_t* pHelpers);
};

class EntityInstanceIter_t {
public:
    EntityInstanceIter_t(IEntityFindFilter* pFilter = nullptr, EntityIterType_t eIterType = ENTITY_ITER_OVER_ACTIVE)
        : m_pFilter(pFilter), m_eIterType(eIterType), m_hSpawnGroup(0) {
        m_pCurrentEntity = nullptr;
    }
    EntityInstanceIter_t(CEntityInstance* pStart, IEntityFindFilter* pFilter, EntityIterType_t eIterType)
        : m_pCurrentEntity(pStart ? pStart->m_pEntity : nullptr), m_pFilter(pFilter), m_eIterType(eIterType), m_hSpawnGroup(0) {}

    // public SDK name; the member below is the SDK's m_hWorldGroupId (compared with CEntityInstance::m_worldGroupId)
    void SetWorldGroupId(uint32_t hWorldGroupId) { m_hSpawnGroup = hWorldGroupId; }

protected:
    static const uint32_t k_nFlagDeleteInProgress = 0x200; // public SDK EF_DELETE_IN_PROGRESS

    static bool IsBeingDeleted(const CEntityIdentity* pIdentity) { return (pIdentity->m_flags & k_nFlagDeleteInProgress) != 0; }
    CEntityInstance* GetCurrentInstance() const {
        if (!m_pCurrentEntity) {
            return nullptr;
        }
        return reinterpret_cast<CEntityInstance*>(m_pCurrentEntity->m_pInstance);
    }
    // guess: name. The tests that every kind of iterator ends with
    bool PassesFilters() const {
        if (m_pFilter && !m_pFilter->ShouldFindEntity(GetCurrentInstance())) {
            return false;
        }
        return m_hSpawnGroup == 0 || m_hSpawnGroup == GetCurrentInstance()->m_worldGroupId;
    }

    CEntityIdentity* m_pCurrentEntity; // +0x00
    IEntityFindFilter* m_pFilter;   // +0x08
    EntityIterType_t m_eIterType;   // +0x10
    uint32_t m_hSpawnGroup;         // +0x14
};
static_assert(sizeof(EntityInstanceIter_t) == 0x18, "EntityInstanceIter_t size");

class EntityInstanceByNameIter_t : public EntityInstanceIter_t {
public:
    EntityInstanceByNameIter_t(const char* pszName, CEntityInstance* pSearchingEntity, CEntityInstance* pActivator,
                               CEntityInstance* pCaller, IEntityFindFilter* pFilter, EntityIterType_t eIterType);
    EntityInstanceByNameIter_t(const CUtlSymbolLarge& iszName, CEntityInstance* pSearchingEntity, CEntityInstance* pActivator,
                               CEntityInstance* pCaller, IEntityFindFilter* pFilter, EntityIterType_t eIterType);
    // Goes on from pStart. src: server.dll:0xb1ca70, whose callers go straight on to Next (0xb2a500)
    EntityInstanceByNameIter_t(CEntityInstance* pStart, const char* pszName, CEntityInstance* pSearchingEntity,
                               CEntityInstance* pActivator, CEntityInstance* pCaller, IEntityFindFilter* pFilter,
                               EntityIterType_t eIterType); // src: client.dll:0xa4af20
    EntityInstanceByNameIter_t(CEntityInstance* pStart, const CUtlSymbolLarge& iszName, CEntityInstance* pSearchingEntity,
                               CEntityInstance* pActivator, CEntityInstance* pCaller, IEntityFindFilter* pFilter,
                               EntityIterType_t eIterType);
    CEntityInstance* First(); // src: server.dll:0xb26d30 (forgets the current entity first)
    CEntityInstance* Next();  // src: server.dll:0xb2a500 (goes on from the current entity)

private:
    // guess: name. The part the two constructors share
    void StartWithHandles(const CUtlSymbolLarge& iszName) {
        m_pszEntityName = nullptr;
        CUtlSymbolLarge iszLookup = iszName;
        m_pEntityHandles = static_cast<CEntitySystemNameLookup*>(g_pEntitySystem)->GetEntityHandlesByName(iszLookup);
        m_nCurEntHandle = 0;
        m_nNumEntHandles = m_pEntityHandles ? m_pEntityHandles->Count() : 0;
        if (m_nNumEntHandles == 0) {
            m_pEntityHandles = nullptr;
        }
    }

    // src: public Source 2 SDK entity2/concreteentitylist.h LookupEntity (identity form); expanded in
    //      EntityInstanceByNameIter_t::First (server.dll:0xb26d30) & Next (server.dll:0xb2a500).
    static CEntityIdentity* LookupHandleIdentity(const CEntityHandle& hEnt) {
        uint32_t h = hEnt.m_Index;
        if (h == 0xFFFFFFFFu || h == 0xFFFFFFFEu) {
            return nullptr;
        }
        int idx = static_cast<int>(h & CBaseHandle::ENT_ENTRY_MASK);
        int chunk = idx >> 9;
        if (static_cast<uint32_t>(chunk) >= static_cast<uint32_t>(MAX_ENTITY_LISTS)) {
            return nullptr;
        }
        CEntityIdentity* pChunk = g_pEntityList->m_pChunks[chunk];
        if (!pChunk) {
            return nullptr;
        }
        CEntityIdentity* p = &pChunk[idx & (MAX_ENTITIES_IN_LIST - 1)];
        if (p && p->m_EHandle == h) {
            return p;
        }
        return nullptr;
    }

    const char* m_pszEntityName;                 // +0x18 set when the names have to be compared one by one
    CUtlVector<CEntityHandle>* m_pEntityHandles; // +0x20
    int m_nCurEntHandle;                         // +0x28
    int m_nNumEntHandles;                        // +0x2c
    CEntityInstance* m_pProceduralEnt;           // +0x30
};
static_assert(sizeof(EntityInstanceByNameIter_t) == 0x38, "EntityInstanceByNameIter_t size");

// The size is 0x28: 0xb1c920 and Next use nothing beyond +0x20, and server.dll:0x915690 has room for no more on its stack.
class EntityInstanceByClassIter_t : public EntityInstanceIter_t {
public:
    EntityInstanceByClassIter_t(const char* szClassName, IEntityFindFilter* pFilter = nullptr,
                                EntityIterType_t eIterType = ENTITY_ITER_OVER_ACTIVE); // src: server.dll:0xb1c920
    EntityInstanceByClassIter_t(CEntityInstance* pStart, const char* szClassName, IEntityFindFilter* pFilter = nullptr,
                                EntityIterType_t eIterType = ENTITY_ITER_OVER_ACTIVE); // src: client.dll:0xa4aef0
    CEntityInstance* Next(); // src: server.dll:0xb2a3f0, client.dll:0xa58020

private:
    const char* m_szClassName;    // +0x18 set when the class names have to be compared one by one
    CEntityClass* m_pEntityClass; // +0x20
};
static_assert(sizeof(EntityInstanceByClassIter_t) == 0x28, "EntityInstanceByClassIter_t size");
