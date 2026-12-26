#pragma once
// src: RTTI .?AV?$CEntitySpawner@VCBaseEntity@@@@ : .?AV?$CEntitySpawnerBase@VCBaseEntity@@@@ (server.dll, client.dll);
//      str "CEntitySpawner<class CBaseEntity>::Spawn" (__FUNCTION__ of the member template), "Server Simulation" /
//      "Client Simulation"; server.dll:0x1f7910 and its 39 instances.
// Sources of client.dll define CLIENT_DLL before including this header.

#include <stddef.h>
#include <stdint.h>

// Game code: the vector classes in their SDK form, as in the entity headers (this header may be read before them).
#ifndef SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#endif
#if !defined(SOURCE2_MATHLIB_SDK_VECTOR_CTORS) && !defined(SOURCE2_MATHLIB_NO_SDK_VECTOR_CTORS)
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#endif

#include "source2/entity_common.h"
#include "source2/game_resource_service.h"
#include "source2/game_vector_element_types.h"
#include "source2/interfaces/iapplication.h"

// src: mac552 "virtual void CGameEntitySystem::Spawn(int, const EntitySpawnInfo_t *)"; layout server.dll:0x1f7a79..0x1f7a8e
struct EntitySpawnInfo_t {
    CEntityIdentity* m_pEntity;          // +0x00 public SDK
    const CEntityKeyValues* m_pKeyValues; // +0x08 public SDK
    CEntityHandle m_hParent;             // +0x10 guess: name; default constructed (0xffffffff) by the spawner
};
static_assert(offsetof(EntitySpawnInfo_t, m_hParent) == 0x10, "EntitySpawnInfo_t::m_hParent offset");

// src: public Source 2 SDK CEntityIdentity::GetRefEHandle (the serial number minus the EF_IS_INVALID_EHANDLE bit) under
//      CEntityInstance::GetRefEHandle; server.dll:0x1f7a34..0x1f7a5f. The signed subtraction keeps the shipped
//      shr / sub / shl; CEntityInstance::GetRefEHandle of entity_common.h has the conditional form.
inline CEntityHandle GetEntityRefEHandle(const CEntityInstance* pInstance) {
    const CEntityIdentity* pIdentity = pInstance->m_pEntity;
    if (pIdentity) {
        uint32_t nHandle = pIdentity->m_EHandle;
        int32_t nSerial = static_cast<int32_t>(nHandle >> CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS) - static_cast<int32_t>(pIdentity->m_flags & 1u);
        uint32_t nEntry = (nHandle == CEntityHandle::INVALID_EHANDLE_INDEX) ? CEntityHandle::ENT_ENTRY_MASK : (nHandle & CEntityHandle::ENT_ENTRY_MASK);
        return CEntityHandle((static_cast<uint32_t>(nSerial) << CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry);
    }
    return CEntityHandle();
}

// guess: names. An { object, function } pair that is called when either half is set (server.dll:0x1f7ae0..0x1f7b01).
struct EntitySpawnedDelegate_t {
    void* m_pObject;
    void (*m_pfnSpawned)(void* pObject, CEntityInstance* pEntity, CEntityKeyValues* pKeyValues);

    bool IsBound() const { return m_pObject || m_pfnSpawned; }
};

// guess: names. One prepared set of key values; CEntityKeyValues::CopyFrom (client.dll:0xa620c0) merges it into the spawner's.
struct EntitySpawnerKeyValuesNode_t {
    CEntityKeyValues m_KeyValues;           // +0x00
    EntitySpawnerKeyValuesNode_t* m_pNext;  // +0x70
    void* m_pOwner;                         // +0x78 guess: not read by Spawn
    EntitySpawnedDelegate_t m_OnSpawned;    // +0x80
};
static_assert(offsetof(EntitySpawnerKeyValuesNode_t, m_pNext) == 0x70, "EntitySpawnerKeyValuesNode_t::m_pNext offset");
static_assert(offsetof(EntitySpawnerKeyValuesNode_t, m_OnSpawned) == 0x80, "EntitySpawnerKeyValuesNode_t::m_OnSpawned offset");

// guess: names. Makes the memory pool of the key values the current one and restores the one before.
// src: server.dll:0xb36c20 / 0xb380f0 (client.dll:0xa62070); the destructor of the spawner calls Clear, and so does the destructor of
//      the member (server.dll:0x3a2e60)
class CEntityKeyValuesArenaScope {
public:
    explicit CEntityKeyValuesArenaScope(CEntityKeyValues* pKeyValues = nullptr) // client.dll:0x074880 with key values, the spawner without
        : m_pKeyValues(nullptr), m_pPreviousArena(nullptr), m_pArena(nullptr)
    {
        Set(pKeyValues);
    }
    ~CEntityKeyValuesArenaScope() { Clear(); }
    void Set(CEntityKeyValues* pKeyValues); // src: server.dll:0xb36c20, client.dll:0xa62070
    void Clear();                           // src: server.dll:0xb380f0, client.dll:0xa627d0

    CEntityKeyValues* m_pKeyValues;
    void* m_pPreviousArena;
    void* m_pArena;
};
static_assert(sizeof(CEntityKeyValuesArenaScope) == 0x18, "CEntityKeyValuesArenaScope size");

// The spawner that game code builds on the stack. guess: member names, from what the constructor, slot 0 and Spawn do with them.
// - The vtable has two slots and neither is a destructor: server.dll:0xcc9150 (base) / 0xcc9380 (CEntitySpawner<CBaseEntity>),
//   RTTI .?AV?$CEntitySpawnerBase@VCBaseEntity@@@@. So the destructor is not virtual.
//   All 19 base classes of server.dll share slot 0 (0x1efe90) and the empty slot 1; so do the 22 of client.dll (0x086790).
// - +0x08 is padding: the first member of a class with a 16-byte aligned member (+0x50) is aligned as well, and no function writes
//   there (the constructor expanded in server.dll:0x85c680).
// - The members from +0x90 on belong to the base: its own slot 0 (server.dll:0x1efe90) walks the list at +0x90.
template <typename T>
class CEntitySpawnerBase {
public:
    CEntitySpawnerBase()
        : m_bUnk81(false), m_pKeyValuesNodes(nullptr), m_pDeferredCreation(nullptr), m_nForcedEntityIndex(-1)
    {
    }
    ~CEntitySpawnerBase(); // body: source2/entity_spawner_dtor.h

    virtual void CreateKeyValues();                         // slot 0: server.dll:0x1efe90, client.dll:0x086790
    virtual void OnEntitySpawned(CEntityInstance* pEntity); // slot 1: server.dll:0x95180 (empty)

    CEntityKeyValues* m_pEntityKeyValues;            // +0x10
    CEntityKeyValuesArenaScope m_ArenaScope;         // +0x18
    CEntityClassInfo* m_pClassInfo;                  // +0x30
    CUtlString m_sEntityName;                        // +0x38
    int32_t m_nNetworkMode;                          // +0x40
    uint32_t m_hSpawnGroup;                          // +0x44
    matrix3x4a_t m_mWorldOffset;                     // +0x50
    bool m_bInTools;                                 // +0x80
    bool m_bUnk81;                                   // +0x81
    CEntitySpawnScope* m_pPrevScope;                 // +0x88
    EntitySpawnerKeyValuesNode_t* m_pKeyValuesNodes; // +0x90
    void* m_pReserved98;                             // +0x98 not read by Spawn
    void* m_pDeferredCreation;                       // +0xa0 the queued creation is run at once when null
    int32_t m_nForcedEntityIndex;                    // +0xa8
};
static_assert(offsetof(CEntitySpawnerBase<CEntityInstance>, m_pEntityKeyValues) == 0x10, "CEntitySpawnerBase::m_pEntityKeyValues offset");
static_assert(offsetof(CEntitySpawnerBase<CEntityInstance>, m_sEntityName) == 0x38, "CEntitySpawnerBase::m_sEntityName offset");
static_assert(offsetof(CEntitySpawnerBase<CEntityInstance>, m_mWorldOffset) == 0x50, "CEntitySpawnerBase::m_mWorldOffset offset");
static_assert(offsetof(CEntitySpawnerBase<CEntityInstance>, m_pPrevScope) == 0x88, "CEntitySpawnerBase::m_pPrevScope offset");
static_assert(offsetof(CEntitySpawnerBase<CEntityInstance>, m_pKeyValuesNodes) == 0x90, "CEntitySpawnerBase::m_pKeyValuesNodes offset");
static_assert(offsetof(CEntitySpawnerBase<CEntityInstance>, m_nForcedEntityIndex) == 0xa8, "CEntitySpawnerBase::m_nForcedEntityIndex offset");
static_assert(sizeof(CEntitySpawnerBase<CEntityInstance>) == 0xb0, "CEntitySpawnerBase size");

// guess: names. Spawn group that new entities go to, and its transform
uint32_t GetActiveSpawnGroup(CEntitySystem* pEntitySystem);            // src: server.dll:0xb27530 (+0x1f24)
const matrix3x4a_t& GetSpawnGroupOffset(CEntitySystem* pEntitySystem); // src: server.dll:0xb27720, client.dll:0xa55200

// guess: names. The destructor of the spawner has the counterparts: it puts the previous scope back and counts the default scope down
inline CEntitySpawnScope* AcquireDefaultSpawnScope(CEntitySystem* pEntitySystem)
{
    ++pEntitySystem->m_nDefaultScopeRefCount;
    return &pEntitySystem->m_DefaultScope;
}
inline CEntitySpawnScope* SetCurrentSpawnScope(CEntitySpawnScope* pScope)
{
    CEntitySpawnScope* pPrevious = g_pCurrentSpawnScope;
    g_pCurrentSpawnScope = pScope;
    return pPrevious;
}

template <typename T>
class CEntitySpawner : public CEntitySpawnerBase<T> {
public:
    CEntitySpawner() { Init(); } // expanded in server.dll:0x85c680

    // guess: name, and that this is a function of its own: slot 0 is called through the vtable, which a call written in the
    // constructor itself does not do
    void Init()
    {
        CEntitySystem* pEntitySystem = g_pEntitySystem;
        this->m_pPrevScope = SetCurrentSpawnScope(AcquireDefaultSpawnScope(pEntitySystem));
        this->m_hSpawnGroup = GetActiveSpawnGroup(pEntitySystem);
        this->m_mWorldOffset = GetSpawnGroupOffset(g_pEntitySystem);
        this->m_pClassInfo = s_pClassInfo;
        this->m_pEntityKeyValues = nullptr;
        this->m_bInTools = g_pApplication && g_pApplication->IsAppInToolsOrConsoleMode();
        this->m_nNetworkMode = 0;
        this->CreateKeyValues();
    }

    CHandle<T> Spawn(); // body: source2/entity_spawner_spawn.h

    // guess: name. The class pointer that the registration of T fills (ServerEntityClassInit::g_pEntityClass_<T>)
    static CEntityClassInfo* s_pClassInfo;
};
