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
class CBaseEntity;
class CLoadingSpawnGroup;
class ISpawnGroupEntityFilter;
template <typename Signature>
class CUtlDelegate;

extern void SetIdentityMatrix(matrix3x4_t& mat); // src: server.dll:0xb8e9b0, client.dll:0xadc700

template <typename T>
class CEntitySpawnerBase {
public:
    CEntitySpawnerBase()
        : m_bUnk81(false), m_pKeyValuesNodes(nullptr)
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
};
static_assert(offsetof(CEntitySpawnerBase<CEntityInstance>, m_pEntityKeyValues) == 0x10, "CEntitySpawnerBase::m_pEntityKeyValues offset");
static_assert(offsetof(CEntitySpawnerBase<CEntityInstance>, m_sEntityName) == 0x38, "CEntitySpawnerBase::m_sEntityName offset");
static_assert(offsetof(CEntitySpawnerBase<CEntityInstance>, m_mWorldOffset) == 0x50, "CEntitySpawnerBase::m_mWorldOffset offset");
static_assert(offsetof(CEntitySpawnerBase<CEntityInstance>, m_pPrevScope) == 0x88, "CEntitySpawnerBase::m_pPrevScope offset");
static_assert(offsetof(CEntitySpawnerBase<CEntityInstance>, m_pKeyValuesNodes) == 0x90, "CEntitySpawnerBase::m_pKeyValuesNodes offset");
static_assert(sizeof(CEntitySpawnerBase<CEntityInstance>) == 0xa0, "CEntitySpawnerBase size");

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
    CEntitySpawner() : m_pDeferredCreation(nullptr), m_nForcedEntityIndex(-1) { Init(); } // expanded in server.dll:0x85c680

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

    void* m_pDeferredCreation;                       // +0xa0 the queued creation is run at once when null
    int32_t m_nForcedEntityIndex;                    // +0xa8
};
static_assert(offsetof(CEntitySpawner<CEntityInstance>, m_nForcedEntityIndex) == 0xa8, "CEntitySpawner::m_nForcedEntityIndex offset");
static_assert(sizeof(CEntitySpawner<CEntityInstance>) == 0xb0, "CEntitySpawner size");

// src: RTTI .?AV?$CEntitySpawnerAsyncBase@VCBaseEntity@@@@ / .?AV?$CEntitySpawnerAsync@VCBaseEntity@@@@ (server.dll:0xe35050);
//      client.dll RTTI .?AV?$CEntitySpawnerAsync@VC_ParticleSystem@@@@, VC_DAC_Banner, VC_DAC_Reward_Preview;
//      disasm server.dll:0x418870, client.dll:0x1b70a0 (482 B, 3 chunks).
template <typename T>
class CEntitySpawnerAsyncBase : public CEntitySpawnerBase<T> {
public:
    int32_t m_nAsyncMode;                           // +0xa0 guess: name (compared to 2 before FilterSingleEntity)
    int32_t m_nSpawnFlags;                          // +0xa4 guess: name (passed to CLoadingSpawnGroup::SpawnSingleEntity)
    CLoadingSpawnGroup* m_pLoadingSpawnGroup;       // +0xa8
    ISpawnGroupEntityFilter* m_pEntityFilter;       // +0xb0
};
static_assert(offsetof(CEntitySpawnerAsyncBase<CEntityInstance>, m_nAsyncMode) == 0xa0, "CEntitySpawnerAsyncBase::m_nAsyncMode offset");
static_assert(offsetof(CEntitySpawnerAsyncBase<CEntityInstance>, m_pLoadingSpawnGroup) == 0xa8, "CEntitySpawnerAsyncBase::m_pLoadingSpawnGroup offset");
static_assert(offsetof(CEntitySpawnerAsyncBase<CEntityInstance>, m_pEntityFilter) == 0xb0, "CEntitySpawnerAsyncBase::m_pEntityFilter offset");
static_assert(sizeof(CEntitySpawnerAsyncBase<CEntityInstance>) == 0xc0, "CEntitySpawnerAsyncBase size");

template <typename T>
class CEntitySpawnerAsync : public CEntitySpawnerAsyncBase<T> {
public:
    uint32_t SpawnAsync(CEntityInstance* pOwner, const CUtlDelegate<void(CBaseEntity*, CEntityKeyValues*)>& callback);
};
static_assert(sizeof(CEntitySpawnerAsync<CEntityInstance>) == 0xc0, "CEntitySpawnerAsync size");
