#pragma once
// src: RTTI + schema verified Source 2 entity & game-system layouts (server.dll:0x3a2e60, 0x1f7910, 0x0d2670; client.dll:0x2cf040)

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

#include "tier0_memalloc.h"
#include "tier1_containers.h"
#include "tier1/utlleanvector.h"
#include "tier1/utlscratchmemory.h"
#include "tier1/bitvec.h"
#include "tier1/utldelegate.h"
#include "tier1/utlhashtable.h"
#include "tier0_threadtools.h"
#include "entityindex.h"
#include "world_group_id.h"

class CUtlBuffer;
class Vector;
class QAngle;

// LoggingSeverity_t, LOG_GENERAL, and LoggingSystem_IsChannelEnabled are provided by tier1/utlmemory.h (via tier1_containers.h).
extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);

class CScriptComponent;

// CEntityIdentity (sizeof 0x78) is defined in tier1_containers.h (schema-verified).

struct CSchemaClassBinding;
// Entity vtables in this build start with the schema binding getter, then the (scalar deleting) destructor:
// server CBaseEntity vtable slot 0 = 0x7e67a0 (`lea rax,<class binding>; ret`), slot 1 = 0x1a4500 (deleting destructor,
// size 0x440); same head on every entity class. guess: both are declared here on the root interface (the schema
// DECLARE macro may really sit in CEntityInstance; the vtable is the same either way).
class IHandleEntity {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0
    virtual ~IHandleEntity() = 0;                         // slot 1
};
static_assert(sizeof(IHandleEntity) == 0x08, "IHandleEntity size mismatch");

class CEntityInstance : public IHandleEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0, client.dll:0xa690a0
    // src: server.dll:0xb18d20 (ENTINDEX_BYVAL — returns 4-byte non-aggregate CEntityIndex by value via hidden rdx sret)
    CEntityIndex GetEntityIndex() const;

    CEntityHandle GetRefEHandle() const {
        if (m_pEntity) {
            uint32_t nHandle = m_pEntity->m_EHandle;
            uint32_t nSerial = nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS;
            if (m_pEntity->m_flags & 1u) {
                --nSerial;
            }
            uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
                ? CBaseHandle::ENT_ENTRY_MASK
                : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
            return CEntityHandle((nSerial << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry);
        }
        return CEntityHandle();
    }

    void UpdateOnRemove(); // src: str "UpdateOnRemove", RTTI slot 10, server.dll:0xb1a540, client.dll:0xa69640
    void RunVScripts(); // public Source SDK 2013 CBaseEntity::RunVScripts. src: server.dll:0xb19b90

    CUtlSymbolLarge m_iszPrivateVScripts; // +0x08
    CEntityIdentity* m_pEntity;           // +0x10
    void* m_pEntityComponentList;         // +0x18
    uint32_t m_worldGroupId;              // +0x20
    uint32_t m_nEntityFlags;              // +0x24
    void* m_pWorldGroup;                  // +0x28
    CScriptComponent* m_CScriptComponent; // +0x30
};
static_assert(offsetof(CEntityInstance, m_pEntity) == 0x10, "CEntityInstance::m_pEntity offset mismatch");
static_assert(sizeof(CEntityInstance) == 0x38, "CEntityInstance size mismatch");

class CGameEntity : public CEntityInstance {};
static_assert(sizeof(CGameEntity) == 0x38, "CGameEntity size mismatch");

struct CEntitySpawnScope {
    void Flush();
    void* m_pScopeVTableOrData;
    void* m_pScopeLink;
};
static_assert(sizeof(CEntitySpawnScope) == 0x10, "CEntitySpawnScope size mismatch");

// src: public Source 2 SDK entity2/entitykeyvalues.h (a reference counted value that is not a plain variant, and the
// list a CEntityKeyValues keeps of them); server.dll:0xb367b1..0xb367cb.
class IEntityKeyComplex {
public:
    virtual void DeleteThis() = 0; // slot 0

    void Release() {
        if (--m_nRef == 0) {
            DeleteThis();
        }
    }

    int m_nRef; // +0x08
};

struct EntityComplexKeyListElem_t {
    IEntityKeyComplex* m_pKey;           // +0x00
    EntityComplexKeyListElem_t* m_pNext; // +0x08
};

struct CEntityKeyValueSlot {
    void* m_pKeyMeta;       // +0x00
    void* m_pTypeInfo;      // +0x08
    char* m_pszKeyString;   // +0x10
    void* m_pValueMeta;     // +0x18
    char* m_pszValueString; // +0x20
    void* m_pFlags;         // +0x28
};
static_assert(sizeof(CEntityKeyValueSlot) == 0x30, "CEntityKeyValueSlot size");

// Reconstructed from CEntityKeyValues::~CEntityKeyValues (server.dll:0xb367a0) & HasKey (0xb38060)
class CEntityKeyValues {
public:
    // One stored key value: 0x18 bytes. src: str "CUtlLeanVectorBase<struct CEntityKeyValues::KeyValueInfo_t,short>::
    // EnsureCapacity" (client.dll:0xd06c20); client.dll:0xa62d10 CEntityKeyValues::SerializeKeys (the value is read as
    // byte / dword / float / double / qword by a switch on the signed word at +0x08; entries whose pointer at +0x10 is
    // set are the ones written by the second pass, `SerializeKeys(buf, true)`).
    struct KeyValueInfo_t { // guess: member names
        ~KeyValueInfo_t() { Clear(); }

        // CVariantBase::Clear with an allocator that frees nothing: the memory belongs to m_MemoryPool.
        void Clear() {
            if (m_nFlags & 1) {
                m_nFlags &= ~1;
            }
            m_nValue64 = 0;
            m_nType = 0;
        }

        // CVariantBase's copy to another value (clears it first); guess: name. src: server.dll:0x20a020 (called for the
        // element moves of m_Values), client.dll:0x8f4f0
        void CopyTo(KeyValueInfo_t* pDest) const;
        KeyValueInfo_t& operator=(const KeyValueInfo_t& src) {
            src.CopyTo(this);
            m_pszKeyName = src.m_pszKeyName;
            return *this;
        }

        union {
            bool m_bValue;
            int32_t m_nValue;
            float m_flValue;
            double m_dblValue;
            int64_t m_nValue64;
            void* m_pValue;
        };
        int16_t m_nType;          // +0x08
        uint16_t m_nFlags;        // +0x0a (bit 0 as in CVariantBase: the payload is owned; here the pool owns it; cleared on assignment server.dll:0x1fc992)
        const char* m_pszKeyName; // +0x10
    };

    CEntityKeyValues(); // server.dll:0xb36740, client.dll:0xa61b90
    ~CEntityKeyValues();

    // src: mac552 __PRETTY_FUNCTION__ "bool CEntityKeyValues::Serialize(CUtlBuffer &) const" (client.dll:0xa62be0),
    //      "bool CEntityKeyValues::SerializeKeys(CUtlBuffer &, bool) const" (client.dll:0xa62d10)
    bool Serialize(CUtlBuffer& buf) const;
    bool SerializeKeys(CUtlBuffer& buf, bool bNamedKeys) const; // guess: parameter name
    // src: mac552 __PRETTY_FUNCTION__ "bool CEntityKeyValues::Unserialize(CUtlBuffer &)" (client.dll:0xa639d0),
    //      "bool CEntityKeyValues::UnserializeKeys(CUtlBuffer &, int, bool)" (client.dll:0xa63b60)
    bool Unserialize(CUtlBuffer& buf);
    bool UnserializeKeys(CUtlBuffer& buf, int nKeys, bool bNamedKeys); // guess: parameter names
    void RemoveAllKeys(); // guess: name. client.dll:0xa62800 / server.dll:0xb38120 (no-op while locked; empties both vectors)

    void RemoveKeysOfType(int nFieldType); // guess: name. src: server.dll:0xb38220, client.dll:0xa62900 (0x733dbc passes FIELD_EHANDLE)

    void ReleaseAllComplexKeys() { // public SDK name
        for (EntityComplexKeyListElem_t* pElem = m_pComplexKeys; pElem; pElem = pElem->m_pNext) {
            pElem->m_pKey->Release();
        }
        m_pComplexKeys = nullptr;
    }

    bool HasKey(uint32_t nKeyHash) const;
    QAngle GetQAngle(uint32_t keyHash, const QAngle& defaultAngles) const; // src: guess - client.dll:0x5d5a80
    void SetEHandle(CUtlStringToken key, const CBaseHandle& handle); // src: guess - server.dll:0x1fc8a0
    void SetString(uint32_t nKeyHash, const char* pszValue);
    void SetVector(CUtlStringToken key, const Vector& value);        // src: guess - server.dll:0x208b50, client.dll:0x089570
    void SetQAngle(CUtlStringToken key, const QAngle& value);        // src: guess - server.dll:0x208d30, client.dll:0x089750
    void SetFloat(CUtlStringToken key, const float& value);          // src: guess - server.dll:0x416170, client.dll:0x088830
    void SetAttributeUInt32(const char* pszKeyName, const uint32_t& value); // src: guess - server.dll:0x6ea290, client.dll:0x5dd9e0

    // public SDK name. guess: the flag's name. src: server.dll:0xb36c80, client.dll:0xa620c0
    void CopyFrom(const CEntityKeyValues* pSource, bool bRemoveAllKeys);

    void AddRef() { // expanded in server.dll:0x1efe90
        ++m_nRefCount;
        if (m_bLogRefCounts) {
            if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_WARNING)) {
                LoggingSystem_Log(LOG_GENERAL, LS_WARNING, "kv 0x%p AddRef refcount == %d\n", this, m_nRefCount);
            }
        }
    }

    void Release() {
        if (m_bLogRefCounts) {
            if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_WARNING)) {
                LoggingSystem_Log(LOG_GENERAL, LS_WARNING, "kv 0x%p Release refcount == %d\n", this, m_nRefCount - 1);
            }
        }
        --m_nRefCount;
        if (m_nRefCount <= 0) {
            delete this;
        }
    }

    // +0x00..+0x28 guess: name; the key hashes, nine stored in place (Unserialize client.dll:0xa63af2..0xa63b01 calls
    // CUtlLeanVectorFixedGrowableBase<unsigned int,9,short>::EnsureCapacity(count + n, true) on it).
    CUtlLeanVectorFixedGrowable<uint32_t, 9, short> m_Keys;
    CUtlLeanVector<KeyValueInfo_t, short> m_Values; // +0x28..+0x38 guess: name; one entry per key (count / allocated words +0x28 / +0x2a, elements +0x30: client.dll:0xa62c70)
    CUtlScratchMemoryPool m_MemoryPool; // +0x38..+0x48 guess: name (string storage of the values; FreeAll in Unserialize)
    EntityComplexKeyListElem_t* m_pComplexKeys; // +0x48 public SDK name
    int16_t m_nRefCount;            // +0x50
    int16_t m_nLockCount;           // +0x52
    bool m_bLogRefCounts;           // +0x54
    uint8_t m_nFlags55;             // +0x55
    uint16_t m_nFlags56;            // +0x56
    CUtlVector<CEntityKeyValueSlot> m_vecValuePool; // +0x58..+0x70
};
static_assert(offsetof(CEntityKeyValues, m_Values) == 0x28, "CEntityKeyValues::m_Values offset mismatch");
static_assert(offsetof(CEntityKeyValues, m_nRefCount) == 0x50, "CEntityKeyValues::m_nRefCount offset mismatch");
static_assert(offsetof(CEntityKeyValues, m_bLogRefCounts) == 0x54, "CEntityKeyValues::m_bLogRefCounts offset mismatch");
static_assert(sizeof(CEntityKeyValues::KeyValueInfo_t) == 0x18, "CEntityKeyValues::KeyValueInfo_t size mismatch");
static_assert(sizeof(CEntityKeyValues) == 0x70, "CEntityKeyValues size mismatch");

// src: mac552 __PRETTY_FUNCTION__ "void CEntitySystem::QueuePostDataUpdates(int, PostDataUpdateInfo_t *)"; 16 bytes
// (client.dll:0xa59684..0xa596bb: block copy of n * 16 bytes, then the identity's flags get EF_IN_POST_DATA_UPDATE).
struct PostDataUpdateInfo_t {
    CEntityIdentity* m_pIdentity; // +0x00 guess: name
    int32_t m_updateType;         // +0x08 guess: name and type (DataUpdateType_t); not read by QueuePostDataUpdates
};
static_assert(sizeof(PostDataUpdateInfo_t) == 0x10, "PostDataUpdateInfo_t size mismatch");

struct CEntityClassDescriptor {
    const char* m_pszName;
};

// Public Source 2 SDK entity2/entitysystem.h notification records and enumerations used by the CEntitySystem
// virtual interface (declarations only; the records are completed when their functions are reconstructed).
struct EntitySpawnInfo_t;   // src: mac552 "virtual void CGameEntitySystem::Spawn(int, const EntitySpawnInfo_t *)"
struct EntityActivation_t;
struct EntityDeletion_t;
enum ActivateType_t {
    ACTIVATE_TYPE_INITIAL_CREATION = 0,
    ACTIVATE_TYPE_DATAUPDATE_CREATION = 1,
    ACTIVATE_TYPE_ONRESTORE = 2,
};
// public SDK name. guess: enumerators, from the use in server.dll:0xb21720 (0 also empties the string pool, 1 keeps the entities
// without a network index)
enum ClearEntityDatabaseMode_t {
    CLEAR_DATABASE_ALL = 0,
    CLEAR_DATABASE_NETWORKED_ONLY = 1,
};
// guess: names. Which entities server.dll:0xb27740 looks for and 0xb2b500 queues for deletion: bit 0 the ones with an index of
// 0x4000 and above, bit 1 the ones below
enum EntitySelection_t {
    ENTITY_SELECT_NON_NETWORKED = 1,
    ENTITY_SELECT_NETWORKED = 2,
    ENTITY_SELECT_ALL = 3,
};
class IEntityResourceManifest;
class CEntityComponentHelper;

struct CEntityClassInfo {
    const char* m_pszClassname;           // +0x00
    const char* m_pszCPPClassname;        // +0x08
    const char* m_pszDescription;         // +0x10
    void* m_pFactory;                     // +0x18
    void* m_pSchemaBinding;               // +0x20
    void* m_pBaseClass;                   // +0x28
    CEntityClassDescriptor* m_pDescriptor; // +0x30
};
static_assert(offsetof(CEntityClassInfo, m_pDescriptor) == 0x30, "CEntityClassInfo::m_pDescriptor offset mismatch");

// The 16-byte identifier of an entity (the schema atomic "V_uuid_t"; mac552 signature of
// CEntitySystem::AllocateEntityIdentity takes `const V_uuid_t *`). Only pointers to it are used here.
struct V_uuid_t;

// Public Source 2 SDK entity2/concreteentitylist.h constants; this build: 64 chunks of 512 identities
// (server.dll:0xb1f9d0..0xb1f9f4 rounds a limit up to chunks of 0x200; chunk index bound 0x3f at 0xb1fcc1).
enum {
    MAX_ENTITIES_IN_LIST = 512,
    MAX_ENTITY_LISTS = 64,
    MAX_TOTAL_ENTITIES = MAX_ENTITIES_IN_LIST * MAX_ENTITY_LISTS,
};

// Layout of this build (size 0xc60 at CEntitySystem+0x10), member names from the public Source 2 SDK
// entity2/concreteentitylist.h where the SDK has the member. Evidence: the inline constructor in
// CEntitySystem::CEntitySystem (server.dll:0xb1c030..0xb1c19c: zeroes +0x008..+0x208 and +0x210..+0x410 with two
// 0x200-byte fills, the pointer at +0x208, the eight list pointers at +0x410..+0x450, the count at +0x458 and the
// 0x800 bytes at +0x45c; stores the two limits read from the "Engine2" key values at +0x450 / +0x454 and allocates
// one chunk of each kind), CConcreteEntityList::AllocEntityChunk (server.dll:0xb1f9a0, name: mac552; chunk
// pointers at +0x008 + 8 * n, the per-chunk array of 16-byte identifiers at +0x210 + 8 * n, free lists at +0x430 /
// +0x440 selected by the networkable flag), CConcreteEntityList::PreservePlayerNetworkables (server.dll:0x3d6120,
// name: its own log text; stores its argument at +0x458 and unlinks identities from the list at +0x430) and the
// reset function server.dll:0xb2ac40 (walks the lists at +0x420 and +0x410, clears +0x208 and +0x430..+0x450).
// The lists are head / tail pairs in this build (no count member: four pairs fill +0x410..+0x450 exactly).
class CConcreteEntityList {
public:
    struct CList {
        CEntityIdentity* m_pHead;
        CEntityIdentity* m_pTail;
    };

    // src: mac552 __PRETTY_FUNCTION__ "void CConcreteEntityList::AllocEntityChunk(bool)" (server.dll:0xb1f9a0,
    //      client.dll:0xa4da80). guess: parameter name (true selects the networkable limit and free list).
    void AllocEntityChunk(bool bNetworkable);
    // src: str "CConcreteEntityList::PreservePlayerNetworkables" (server.dll:0x3d6120); mac552 signature (int).
    void PreservePlayerNetworkables(int nMaxPlayers);

    // guess: name and type. Eight bytes that the constructor, the reset function, AllocEntityChunk and
    // PreservePlayerNetworkables never touch; no reader found yet (the chunk table starts at +0x008: every handle
    // lookup indexes it from there).
    void* m_pUnusedListHead;                                // +0x000
    CEntityIdentity* m_pIdentityChunks[MAX_ENTITY_LISTS];   // +0x008 first 32 networkable, last 32 non-networkable
    CEntityIdentity* m_pFirstActiveEntity;                  // +0x208
    V_uuid_t* m_pIdentityIdChunks[MAX_ENTITY_LISTS];        // +0x210 guess: name (each identity's m_pId points into its chunk's array)
    CList m_usedList;                                       // +0x410 guess: which of the two is the used list (SDK order)
    CList m_dormantList;                                    // +0x420
    CList m_freeNetworkableList;                            // +0x430
    CList m_freeNonNetworkableList;                         // +0x440
    uint32_t m_nNetworkableEntityLimit;                     // +0x450 key value "MaxNetworkableEntities"
    uint32_t m_nNonNetworkableEntityLimit;                  // +0x454 key value "MaxNonNetworkableEntities"
    uint32_t m_nMaxPlayers;                                 // +0x458
    CBitVec<MAX_TOTAL_ENTITIES / 2> m_PVSBits;              // +0x45c (0x800 bytes: one bit per networkable index)

    // guess: name and parameter. client.dll:0xa54cc0 (returns the identity's storage; isolated / anonymous
    // allocations (flags 0x4800) are freed outright).
    void FreeIdentity(CEntityIdentity* pIdentity, bool bFlag);
};
static_assert(offsetof(CConcreteEntityList, m_pIdentityChunks) == 0x008, "CConcreteEntityList::m_pIdentityChunks offset mismatch");
static_assert(offsetof(CConcreteEntityList, m_pFirstActiveEntity) == 0x208, "CConcreteEntityList::m_pFirstActiveEntity offset mismatch");
static_assert(offsetof(CConcreteEntityList, m_pIdentityIdChunks) == 0x210, "CConcreteEntityList::m_pIdentityIdChunks offset mismatch");
static_assert(offsetof(CConcreteEntityList, m_usedList) == 0x410, "CConcreteEntityList::m_usedList offset mismatch");
static_assert(offsetof(CConcreteEntityList, m_freeNetworkableList) == 0x430, "CConcreteEntityList::m_freeNetworkableList offset mismatch");
static_assert(offsetof(CConcreteEntityList, m_nNetworkableEntityLimit) == 0x450, "CConcreteEntityList::m_nNetworkableEntityLimit offset mismatch");
static_assert(offsetof(CConcreteEntityList, m_PVSBits) == 0x45c, "CConcreteEntityList::m_PVSBits offset mismatch");
static_assert(sizeof(CConcreteEntityList) == 0xc60, "CConcreteEntityList size mismatch");

// Reconstructed from CEntitySystem::CEntitySystem (server.dll:0xb1c3b1..0xb1c53b, str `"CUtlSymbolTableLargeBase"`) & ~CEntitySystem (0xb1ce80)
struct CEntitySystemMutex { // src: imp:tier0.dll!??0CThreadMutex@@QEAA@PEBD@Z (sizeof == 0x38 at CEntitySystem+0x1eb8)
    void* m_pDebugInfo;      // +0x00
    int32_t m_LockCount;     // +0x08
    int32_t m_RecursionCount;// +0x0c
    void* m_OwningThread;    // +0x10
    void* m_LockSemaphore;   // +0x18
    uint64_t m_SpinCount;    // +0x20
    const char* m_pszName;   // +0x28
    uint64_t m_nFlags;       // +0x30
};
static_assert(sizeof(CEntitySystemMutex) == 0x38, "CEntitySystemMutex size mismatch");

struct CUtlSymbolTableLargeStorage { // src: server.dll:0xb1c3b1..0xb1c460 (`"CUtlSymbolTableLargeBase"`, sizeof == 0xb0 at +0x1e70)
    // src: server.dll:0xb1ed60 / client twin (this = table, hidden result, text, length); public Source 2 SDK
    //      tier1/utlsymbollarge.h CUtlSymbolTableLargeBase::AddString. guess: the length parameter.
    CUtlSymbolLarge AddString(const char* pString, int nLength);
    // src: guess - server 0xb26b00 / client 0xa545f0, look up a string without inserting it.
    CUtlSymbolLarge Find(const char* pString, int nLength);
    void* m_pHashTable;              // +0x00 (+0x1e70)
    int32_t m_nHashBuckets;          // +0x08 (+0x1e78)
    int32_t m_nHashGrow;             // +0x0c (+0x1e7c)
    int32_t m_nHashElements;         // +0x10 (+0x1e80)
    int32_t m_nHashMinSize;          // +0x14 (+0x1e84 = 0x20)
    bool m_bHashFlag;                // +0x18 (+0x1e88)
    int64_t m_nKeyOffset;            // +0x20 (+0x1e90 = -0x20)
    int64_t m_nValueOffset;          // +0x28 (+0x1e98 = -0x28)
    CUtlVectorRaw m_vecStrings;      // +0x30 (+0x1ea0..+0x1eb8)
    CEntitySystemMutex m_Mutex;      // +0x48 (+0x1eb8..+0x1ef0)
    void* m_pPoolHead;               // +0x80 (+0x1ef0, ctor 0xbecd50)
    void* m_pPoolBlocks;             // +0x88 (+0x1ef8)
    int32_t m_nPoolBlockSize;        // +0x90 (+0x1f00)
    int32_t m_nPoolBlocksPerBlob;    // +0x94 (+0x1f04)
    int32_t m_nPoolGrowMode;         // +0x98 (+0x1f08)
    int32_t m_nPoolAllocated;        // +0x9c (+0x1f0c)
    void* m_pPoolPeakAlloc;          // +0xa0 (+0x1f10)
    void* m_pPoolFreeList;           // +0xa8 (+0x1f18)
};
static_assert(sizeof(CUtlSymbolTableLargeStorage) == 0xb0, "CUtlSymbolTableLargeStorage size mismatch");

struct CEntitySpawnGroupRegistry { // src: server.dll:0xb1c509 (ctor 0xb8e9b0, sizeof == 0x30 at +0x1f30)
    void* m_pLessFunc;
    CUtlMemoryRaw m_Elements;
    int32_t m_Root;
    int32_t m_NumElements;
    int32_t m_FirstFree;
    int32_t m_LastAlloc;
    void* m_pElements;
};
static_assert(sizeof(CEntitySpawnGroupRegistry) == 0x30, "CEntitySpawnGroupRegistry size mismatch");

class INetworkFieldScratchData;
class IFieldChangeLimitSpew;

// src: guess - per-priority callback bucket in CEntityUpdateContext (0x38 B, server.dll:0xb1c540 / 0xb28d90).
struct EntityUpdateOrderList_t {
    EntityUpdateOrderList_t() : m_nReserved18(0), m_nReserved20(0), m_nReserved28(0), m_nReserved30(0) {}

    CUtlVector<int> m_vecEntries; // +0x00
    uint64_t m_nReserved18;       // +0x18
    uint64_t m_nReserved20;       // +0x20
    uint64_t m_nReserved28;       // +0x28
    uint64_t m_nReserved30;       // +0x30
};
static_assert(sizeof(EntityUpdateOrderList_t) == 0x38, "EntityUpdateOrderList_t size mismatch");

// src: guess - server.dll:0xb1c540 (ctor, 586 B), 0xb292e0 (BeginPhase), 0xb2ec24 (dtor, sizeof 0xe8);
//      marks update phases and tracks field-change callback orders.
class CEntityUpdateContext {
public:
    CEntityUpdateContext(INetworkFieldScratchData* pScratchData, IFieldChangeLimitSpew* pLimitSpew);
    void BeginPhase(uint32_t flags, float time); // server.dll:0xb292e0

    CUtlVector<EntityUpdateOrderList_t> m_vecOrderLists; // +0x00..+0x18
    CUtlVectorFixedGrowable<int, 32> m_vecPriorities;    // +0x18..+0xb0
    CUtlString m_sNameA;                                 // +0xb0
    CUtlString m_sNameB;                                 // +0xb8
    INetworkFieldScratchData* m_pScratchData;            // +0xc0
    IFieldChangeLimitSpew* m_pLimitSpew;                 // +0xc8
    int32_t m_nCurrentOrder;                             // +0xd0
    bool m_bActive;                                      // +0xd4
    bool m_bDeferred;                                    // +0xd5
    bool m_bDirty;                                       // +0xd6
    void* m_pFieldD8;                                    // +0xd8
    void* m_pFieldE0;                                    // +0xe0
};
static_assert(offsetof(CEntityUpdateContext, m_vecPriorities) == 0x18, "CEntityUpdateContext::m_vecPriorities offset");
static_assert(offsetof(CEntityUpdateContext, m_pScratchData) == 0xc0, "CEntityUpdateContext::m_pScratchData offset");
static_assert(offsetof(CEntityUpdateContext, m_nCurrentOrder) == 0xd0, "CEntityUpdateContext::m_nCurrentOrder offset");
static_assert(sizeof(CEntityUpdateContext) == 0xe8, "CEntityUpdateContext size mismatch");

#include "entity_event.h"

// A change of dormancy that waits in the entity system while its queues run (server.dll:0xb2e980, 0xb25c40). guess: names
struct QueuedDormancyChange_t {
    CEntityHandle m_hEntity; // +0x00
    bool m_bActive;          // +0x04
};
static_assert(sizeof(QueuedDormancyChange_t) == 0x08, "QueuedDormancyChange_t size");

// Reconstructed from CEntitySystem::CEntitySystem (server.dll:0xb1c020), ~CEntitySystem (0xb1d080),
// CEntitySystem::ReleaseKeyValues (0xb2c840), & CEntitySpawner::Spawn (0x1f7910)
class CEntitySystem {
public:
    virtual void VSlot0();
    // src: guess - IEntityResourceManifestBuilder slot 1 (+0x08), client.dll:0xa4ed60, server.dll:0xb20c80;
    //      CGameEntitySystem override checks V_stricmp_fast(pszManifestName, "GameSessionManifest.vrgrp")
    //      (client.dll:0x7004c0, server.dll:0x7412f0). Distinct name avoids MSVC virtual-overload vtable reordering with slot 3.
    virtual void BuildResourceManifestForGroup(const char* pszManifestName, const void* pContext, IEntityResourceManifest* pResourceManifest);
    virtual void VSlot2();
    virtual void BuildResourceManifest(uint32_t hSpawnGroup, int nEntities, const CEntityKeyValues* const* ppKeyValues,
                                       const char* pFilterName, IEntityResourceManifest* pResourceManifest); // slot 3 (+0x18) server.dll:0xb206c0 guess: name of pFilterName
    virtual void VFunc4(void* a, void* b, void* c, void* d, void* e, void* f); // slot 4 (+0x20) src: server.dll:0xb20c00
    virtual void VSlot5(); virtual void VSlot6(); virtual void VSlot7(); virtual void VSlot8();
    virtual void VSlot9();
    virtual ~CEntitySystem(); // slot 10 (+0x50) src: client.dll:0xa5222a (`delete` of the system in DestroyEntitySystem: edx = 1, call [vtable+0x50])
    // Slots 11..21: public Source 2 SDK entity2/entitysystem.h names; positions proven in this binary through the
    // CGameEntitySystem overrides (vtable server.dll:0xef2f70; 22 slots, mac552 declaration order identical):
    // 12 = 0x745680 (compares the name with "!player" ...), 13 = 0x745df0 (calls IEntityListener slot 3 on every
    // listener), 14 = 0x745e60 / 15 = 0x745f00 (entity + handle; called by server.dll:0xb2a82f / 0xb2a8b5 with the
    // instance and its handle), 17 = 0x746d80 (mac552 "virtual void CGameEntitySystem::Spawn(int, const
    // EntitySpawnInfo_t *)"), 20 = OnSetDormant (the slot recorded as VFunc20: count, array, flag).
    // Slots 0..9 are the IEntityResourceManifestBuilder interface (RTTI base of CEntitySystem; slot 4 = the
    // six-argument BuildResourceManifest overload, slot 7 = AddRefKeyValues server.dll:0xb1ed00, slot 8 =
    // ReleaseKeyValues server.dll:0xb2c840, recorded as a non-virtual member below).
    virtual void ClearEntityDatabase(ClearEntityDatabaseMode_t eMode); // slot 11 public SDK name and place (after the destructor). src: server.dll:0xb21720
    virtual CEntityInstance* FindEntityProcedural(const char* szName, CEntityInstance* pSearchingEntity = nullptr, CEntityInstance* pActivator = nullptr, CEntityInstance* pCaller = nullptr); // slot 12
    virtual void OnEntityParentChanged(CEntityInstance* pEntity, CEntityInstance* pNewParent); // slot 13
    virtual void OnAddEntity(CEntityInstance* pEnt, CEntityHandle handle);                      // slot 14
    virtual void OnRemoveEntity(CEntityInstance* pEnt, CEntityHandle handle);                   // slot 15
    virtual WorldGroupId_t GetSpawnGroupWorldId(uint32_t hSpawnGroup); // slot 16, public SDK name. src: server.dll:0x746cc0
    virtual void Spawn(int nCount, const EntitySpawnInfo_t* pInfo);                             // slot 17
    // guess: the names of slots 18, 19 and 21 follow the SDK declaration order between Spawn (17) and
    // OnSetDormant (20); parameter lists as in the SDK (the bodies are not reconstructed yet).
    virtual void Activate(int nCount, const EntityActivation_t* pActivates, ActivateType_t activateType); // slot 18
    virtual void PostDataUpdate(int nCount, const PostDataUpdateInfo_t* pInfo);                 // slot 19
    virtual void VFunc20(int a, void* b, bool bFlag); // slot 20 (+0xa0) src: server.dll:0xb2a8e0
    virtual void UpdateOnRemove(int nCount, const EntityDeletion_t* pDeletion);                 // slot 21 guess: see above

    void ReleaseKeyValues(CEntityKeyValues* pKV); // src: server.dll:0xb2c840, client.dll:0xa5a680 (122B)
    // src: guess - server 0xb26690 / client 0xa54200, search m_entityNames by pooled name.
    CUtlVector<CEntityHandle>* FindEntityListByName(const CUtlSymbolLarge& name);
    // src: public Source 2 SDK entity2/entitysystem.h; server.dll:0xb1fe70, client.dll:0xa4df50 (86 B, returned through a hidden pointer)
    CUtlSymbolLarge AllocPooledString(const char* pszString);
    class CEntityClass* FirstEntityClass(int* pIterator) const; // guess: name; server.dll:0xb298e0, client.dll:0xa57510
    class CEntityClass* NextEntityClass(int* pIterator) const;  // guess: name; server.dll:0xb297d0, client.dll:0xa57400
    void SetFieldChangeLimitSpew(class IFieldChangeLimitSpew* pSpew); // client.dll:0xa5c260 stores it at +0xe88; guess: name
    CEntityInstance* CreateEntityByName(
        int32_t nForceEdictIndex,
        CEntityClassInfo* pClassInfo,
        const char* pszEntityName,
        int32_t nSpawnGroupHandle,
        int32_t nFlags,
        int32_t nReserved,
        void* pExtra,
        bool bForce);
    void AddEntityToSpawnQueue(CEntityInstance* pEntity, CEntityKeyValues* pKV);
    // src: mac552 __PRETTY_FUNCTION__ "void CEntitySystem::QueueDestroyEntityDeferred(CEntityIdentity *)" (client.dll:0xa59530)
    void QueueDestroyEntityDeferred(CEntityIdentity* pIdentity);
    // guess: names. client.dll:0xa593c0 / server.dll (marks the identity EF_MARKED_FOR_DELETE and appends it to the
    // deletion queue; an identity without an instance is released at once, an isolated one goes to 0xa51f60),
    // client.dll:0xa51f60 (destroys at once), client.dll:0xa52e50 (runs the deletion queue; public SDK name).
    // src: mac552 __PRETTY_FUNCTION__ "void CEntitySystem::QueuePostDataUpdates(int, PostDataUpdateInfo_t *)" (client.dll:0xa59630)
    // src: mac552 __PRETTY_FUNCTION__ "static void CEntitySystem::DestroyEntitySystem()" (client.dll:0xa52130)
    static void DestroyEntitySystem();
    void Shutdown(); // guess: name. client.dll:0xa5c510, called by DestroyEntitySystem before the delete
    void QueuePostDataUpdates(int nCount, PostDataUpdateInfo_t* pInfo);
    void QueueDestroyEntity(CEntityIdentity* pIdentity);
    // guess: name (Source SDK 2013 `g_EventQueue.CancelEvents( this )` in CLogicRelay::InputCancelPending; the pending
    // entity I/O events hang off the entity system here: +0xd88 under the mutex at +0xd18). server.dll:0xb21020 /
    // client.dll:0xa4f100, called with g_pEntitySystem by CLogicRelay::InputCancelPending (server.dll:0x75ca30,
    // client.dll:0x736fd0).
    void CancelEvents(CEntityInstance* pCaller);
    void RemoveEvent(EventQueuePrioritizedEvent_t* pEvent); // public SDK CEventQueue::RemoveEvent, expanded in server.dll:0xb21020
    // guess: name. Replaces the delegate of a field type. src: server.dll:0xb291b0, client.dll:0xa56de0
    void SetFieldTypeCallback(uint8_t nFieldType, const CUtlAbstractDelegate& callback);
    // src: guess - entity I/O events use this system's symbol table and pending queue.
    void AddEvent(CEntityInstance* target, const char* input, CEntityInstance* activator,
                  CEntityInstance* caller, float delay, int outputID); // server.dll:0xb1dda0
    void AddEvent(EventQueuePrioritizedEvent_t* event); // server.dll:0xb1da40
    void DestroyEntityImmediate(CEntityIdentity* pIdentity);
    void ExecuteQueuedDeletion(bool bPerformDeallocation = false);
    void ExecuteQueuedCreation();
    // public SDK CEventQueue::Clear for the queue of the system. src: server.dll:0xb217b0. guess: name
    void ClearEventQueue();
    // guess: names. The component destructors, the destructor (unless skipped) and the release of the memory (server.dll:0xb24900);
    // the same and the release of the identity (0xb24300); the entities whose release was put off (0xb25190); an entity
    // leaves the name and class lists of the system (0xb2a860)
    void DestructEntity(CEntityInstance* pEntity, bool bSkipDestructor);
    void FreeEntity(CEntityInstance* pEntity);
    CEntityInstance* CreateEntityForPrecache(CEntityKeyValues* pKeyValues); // src: server.dll:0xb201c0, client.dll:0xa4e2a0 guess: name
    void BuildResourceManifestForClass(const char* pszClassName, class IEntityPrecacheConfiguration* pConfig, IEntityResourceManifest* pManifest); // src: server.dll:0xb20cb0, client.dll:0xa4ed90 guess: name
    void ExecuteDeferredDeletes();
    void NotifyEntityRemoved(CEntityIdentity* pIdentity);
    void ExecuteQueuedDeletionAndCreation(bool bPerformDeallocation); // src: server.dll:0xb25770. guess: name
    void QueueDestroyEntities(int nSelection);     // src: server.dll:0xb2b500. guess: name
    bool HasEntities(int nSelection) const;        // src: server.dll:0xb27740. guess: name
    void ClearStringPool();                        // src: server.dll:0xb26fe0. guess: name
    CEntityHandle FindFirstEntityHandleByName(const char* pszName, uint32_t hWorldGroupId = 0); // public SDK name. src: server.dll:0xb26a40
    void RemoveEntityName(CEntityIdentity* pIdentity); // src: server.dll:0xb2c9c0. guess: name
    // public Source 2 SDK name. src: server.dll:0xb2bb30 (flag 0x800 of the identity is tested, then the queue at +0xdd8 grows)
    void QueueSpawnEntity(CEntityIdentity* pEntity, const CEntityKeyValues* pKeyValues);

    // +0x008: SDK name and type (first member of CEntitySystem, before the list). Cleared in the constructor body
    // (server.dll:0xb1c482). guess: that this pointer is the SDK's current manifest.
    IEntityResourceManifest* m_pCurrentManifest; // +0x008
    CConcreteEntityList m_EntityList;         // +0x010..+0xc70
    void* m_pEntityListAlloc;                 // +0xc70
    // +0xc78..+0xd18: four unsigned-short-indexed maps (SDK names and order). The constructor gives the fourth its
    // less function in the initialiser (server.dll:0xb1c1a8, 0xb29940) and sets the caseless string less
    // (0x209ba0) on the first three in its body (0xb1c46b..0xb1c502). Element types: RegisterEntityClass
    // (server.dll:0xb2c360) and RegisterAliasEntityClass (0xb2bd30) insert into +0xc78 and +0xca0 through
    // CUtlMap<const char*, CEntityClass*, unsigned short>::NewNode (0xb29a40); RegisterComponentType (0xb2c0f0)
    // inserts into +0xcc8 through the CEntityComponentHelper* instantiation (0xb29cb0); +0xcf0 is the
    // CUtlMap<CUtlSymbolLarge, CUtlVector<CEntityHandle>*> whose NewNode is 0xb2a180.
    // All four keep the layout stand-in for now (names only; see work/cal/cl3/NOTES.md):
    //  - the value type of the two class maps is the global `class CEntityClass`, which cannot be declared here
    //    while work/include/source2/entity_class_init.h defines the class as EntityClassInit::CEntityClass (31
    //    sources `using namespace EntityClassInit`);
    //  - including tier1/utlmap.h here collides with the private CUtlMap of
    //    work/src/server.dll/0x416c40_CUtlRBTree_NewNode_Part3.cpp (6 units of the other team; one of them does
    //    not rebuild identically on the shared CUtlMap: checked in the mirror, work/cal/cl3/s2/result.tsv).
    CUtlRBTreeRaw m_entClassesByCPPClassname; // +0xc78..+0xca0 CUtlMap<const char*, CEntityClass*, unsigned short>; guess: which class map is keyed by which name
    CUtlRBTreeRaw m_entClassesByClassname;    // +0xca0..+0xcc8 CUtlMap<const char*, CEntityClass*, unsigned short>
    CUtlRBTreeRaw m_entityComponentHelpers;   // +0xcc8..+0xcf0 CUtlMap<const char*, CEntityComponentHelper*, unsigned short>
    CUtlRBTreeRaw m_entityNames;              // +0xcf0..+0xd18 CUtlMap<CUtlSymbolLarge, CUtlVector<CEntityHandle>*, unsigned short>
    // The event queue. src: server.dll:0xb21020 locks +0xd18 with CThreadMutex::Lock and walks the list from +0xd88,
    // which is m_Events.m_pNext; public Source SDK 2013 CEventQueue::m_Events (the head is an event of its own).
    CThreadMutex m_EventQueueMutex;           // +0xd18..+0xd48 guess: name
    void* m_pEventQueueMutexName;             // +0xd48 guess: last word of the mutex (0x38 bytes at +0x1eb8 as well)
    EventQueuePrioritizedEvent_t m_Events;    // +0xd50..+0xd98
    void* m_pDefaultFactory;                  // +0xd98
    void* m_pWorldEntity;                     // +0xda0
    // +0xda8..+0xdab: four flags. guess: names. ExecuteQueuedDeletion (client.dll:0xa52e76..0xa52ea8) called while
    // entities are locked sets the first and ors its argument into the second; the third is named by the assert of
    // QueuePostDataUpdates (client.dll:0xa5963f, expression text "m_bInvokePostDataUpdates"); a queued deletion runs
    // the queue at once only when the fourth is set (0xa5944a).
    bool m_bDeletionQueueExecutePending;      // +0xda8
    bool m_bDeletionQueueDeallocatePending;   // +0xda9
    bool m_bInvokePostDataUpdates;            // +0xdaa
    bool m_bExecuteDeletionWhenQueued;        // +0xdab
    bool m_bTraceEvents;                      // +0xdac
    uint8_t m_nTraceFlags;                    // +0xdad
    uint16_t m_nTraceReserved;                // +0xdae
    int32_t m_nCurrentTick;                   // +0xdb0
    int32_t m_nReservedDB4;                   // +0xdb4
    int32_t m_nExecuteDepth;                  // +0xdb8
    int32_t m_nQueueState;                    // +0xdbc
    // guess: names. While the first is positive an isolated identity is queued instead of destroyed at once
    // (client.dll:0xa52069); the second is counted up around an immediate destruction (0xa52083 / 0xa520e8) and
    // around the queue run (0xa59086); queued deletions run at once only while it is zero (0xa59441).
    int32_t m_nDeferDestroyCount;             // +0xdc0
    int32_t m_nDestroyInProgressCount;        // +0xdc4
    int32_t m_nDefaultScopeRefCount;          // +0xdc8
    float m_flUpdateTime;                     // +0xdcc
    bool m_bLoadingSaveGame;                  // +0xdd0 guess: name; client.dll:0x73b965 stores is_loadsavegame of the session configuration; cleared at server.dll:0xb1c4d8, read at 0xb25b82
    CUtlVectorRaw m_vecPendingCreation;       // +0xdd8..+0xdf0
    CUtlVector<PostDataUpdateInfo_t> m_vecPostDataUpdates; // +0xdf0..+0xe08 guess: name (QueuePostDataUpdates appends here, client.dll:0xa5966d)
    CUtlVector<CEntityIdentity*> m_vecPendingDestruction; // +0xe08..+0xe20 the deletion queue (client.dll:0xa59424..0xa5943d)
    CUtlVector<CEntityIdentity*> m_vecDeferredDestroyQueue; // +0xe20..+0xe38 guess: name (was the guess m_vecPendingListeners); QueueDestroyEntityDeferred appends the identity here (client.dll:0xa59549)
    CUtlVector<CEntityIdentity*> m_vecDeferredDeletes; // +0xe38..+0xe50 (elements: server.dll:0xb251e0)
    CUtlVector<QueuedDormancyChange_t> m_vecDormancyChanges; // +0xe50..+0xe68 guess: name; filled by server.dll:0xb2e980, emptied by 0xb25c40
    // src: server.dll:0xb2f2fe..0xb2f318 / client.dll:0xa5cc0e..0xa5cc28 (invoked after CEntitySystem::Spawn loop);
    //      zeroed at server.dll:0xb1c342, 0xb1c349; guess: member name.
    CUtlDelegate<void(int, const EntitySpawnInfo_t*)> m_OnPostSpawn; // +0xe68..+0xe78
    CEntityUpdateContext* m_pUpdateContext;  // +0xe78
    void* m_pSpawnGroupTable;                 // +0xe80
    void* m_pSpawnGroupMeta;                  // +0xe88
    // One delegate per field type. src: server.dll:0xb291b0; 0x7488ee..0x748931 registers static functions (0x7acea0, 0x7aced0)
    // for the types 0x28 and 0x36, both with the invoker 0x76fdb0.
    CUtlHashtable<uint8_t, CUtlAbstractDelegate> m_FieldTypeCallbacks; // +0xe90..+0xeb0 guess: name
    CEntitySpawnScope m_SecondaryScope;       // +0xeb0..+0xec0
    CEntitySpawnScope m_DefaultScope;         // +0xec0..+0xed0
    char m_DefaultScopeFixedStorage[0xfa0];   // +0xed0..+0x1e70 src: server.dll:0xb1c382 (`CUtlBuffer` 4000B fixed storage)
    CUtlSymbolTableLargeStorage m_SymbolTable;// +0x1e70..+0x1f20 src: server.dll:0xb1c41c (`"CUtlSymbolTableLargeBase"`)
    bool m_bSymbolTableInitialized;           // +0x1f20 src: server.dll:0xb1c4d0
    int32_t m_nEntityAllocCounter;            // +0x1f24 src: server.dll:0xb1c510
    void* m_pReserved1f28;                    // +0x1f28 src: alignment before m_SpawnGroupRegistry
    CEntitySpawnGroupRegistry m_SpawnGroupRegistry; // +0x1f30..+0x1f60 src: server.dll:0xb1c509
    void* m_aComponentFactories[32];          // +0x1f60..+0x2060 src: server.dll:0xb1c51c (`memset(..., 0, 0x100)`)
};
static_assert(offsetof(CEntitySystem, m_EntityList) == 0x10, "CEntitySystem::m_EntityList offset mismatch");
static_assert(offsetof(CEntitySystem, m_entClassesByCPPClassname) == 0xc78, "CEntitySystem::m_entClassesByCPPClassname offset mismatch");
static_assert(offsetof(CEntitySystem, m_entityComponentHelpers) == 0xcc8, "CEntitySystem::m_entityComponentHelpers offset mismatch");
static_assert(offsetof(CEntitySystem, m_entityNames) == 0xcf0, "CEntitySystem::m_entityNames offset mismatch");
static_assert(offsetof(CEntitySystem, m_EventQueueMutex) == 0xd18, "CEntitySystem::m_EventQueueMutex offset mismatch");
static_assert(offsetof(CEntitySystem, m_Events) == 0xd50, "CEntitySystem::m_Events offset mismatch");
static_assert(offsetof(CEntitySystem, m_FieldTypeCallbacks) == 0xe90, "CEntitySystem::m_FieldTypeCallbacks offset mismatch");
static_assert(offsetof(CEntitySystem, m_bTraceEvents) == 0xdac, "CEntitySystem::m_bTraceEvents offset mismatch");
static_assert(offsetof(CEntitySystem, m_nExecuteDepth) == 0xdb8, "CEntitySystem::m_nExecuteDepth offset mismatch");
static_assert(offsetof(CEntitySystem, m_nDefaultScopeRefCount) == 0xdc8, "CEntitySystem::m_nDefaultScopeRefCount offset mismatch");
static_assert(offsetof(CEntitySystem, m_DefaultScope) == 0xec0, "CEntitySystem::m_DefaultScope offset mismatch");
static_assert(offsetof(CEntitySystem, m_SymbolTable) == 0x1e70, "CEntitySystem::m_SymbolTable offset mismatch");
static_assert(offsetof(CEntitySystem, m_SpawnGroupRegistry) == 0x1f30, "CEntitySystem::m_SpawnGroupRegistry offset mismatch");
static_assert(offsetof(CEntitySystem, m_aComponentFactories) == 0x1f60, "CEntitySystem::m_aComponentFactories offset mismatch");
static_assert(sizeof(CEntitySystem) == 0x2060, "CEntitySystem size mismatch");

extern CEntitySystem* g_pEntitySystem;
extern CEntitySpawnScope* g_pCurrentSpawnScope;

// Slots 3 to 18 of IGameSystem: names, order and one event argument each from the public hl2sdk, game/shared/igamesystem.h (branches cs2
// and dota). Its slot 11, ClientRestoreServerState, is newer than this build. The names that the shipped overrides log agree with the
// order at slots 3, 4, 8, 11, 12, 14, 15, 17 and 18 (CPhysicsGameSystem::GameActivate server.dll:0x3f79e0 is slot 8, GameDeactivate
// 0x3f7cf0 is slot 11); slots 5, 6, 7, 9, 10, 13 and 16 rest on the SDK alone. guess: a reference; the SDK now passes a pointer.
struct EventGameInit_t;
struct EventGameShutdown_t;
struct EventGamePostInit_t;
struct EventGamePreShutdown_t;
struct EventBuildGameSessionManifest_t;
struct EventGameActivate_t;
struct EventClientFullySignedOn_t;
struct EventClientDisconnect_t;
struct EventGameDeactivate_t;
struct EventSpawnGroupPrecache_t;
struct EventSpawnGroupUncache_t;
struct EventPreSpawnGroupLoad_t;
struct EventPostSpawnGroupLoad_t;
struct EventPreSpawnGroupUnload_t;
struct EventPostSpawnGroupUnload_t;
struct EventActiveSpawnGroupChanged_t;

// Reconstructed from CGameSystemReallocatingFactory (client.dll:0x2cf040 & server.dll twins)
class IGameSystem {
public:
    // slot 0 returns bool: public SDK `virtual bool Init() = 0`; mac552 "static bool IGameSystem::InitAllSystems()" and
    // its Windows body client.dll:0x2944d0 test the result (0x294814 `call [rax]; test al,al; je`); the shared base body
    // is `mov al,1; ret` on Windows and returns 1 on mac / Linux (work/cal/g6/align_server_IGameSystem_mac.json).
    virtual bool Init() = 0;
    virtual void PostInit() = 0;
    virtual void Shutdown() = 0;
    virtual void GameInit(const EventGameInit_t& msg) = 0;
    virtual void GameShutdown(const EventGameShutdown_t& msg) = 0;
    virtual void GamePostInit(const EventGamePostInit_t& msg) = 0;
    virtual void GamePreShutdown(const EventGamePreShutdown_t& msg) = 0;
    virtual void BuildGameSessionManifest(const EventBuildGameSessionManifest_t& msg) = 0;
    virtual void GameActivate(const EventGameActivate_t& msg) = 0;
    virtual void ClientFullySignedOn(const EventClientFullySignedOn_t& msg) = 0;
    virtual void ClientDisconnect(const EventClientDisconnect_t& msg) = 0;
    virtual void GameDeactivate(const EventGameDeactivate_t& msg) = 0;
    virtual void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) = 0;
    virtual void SpawnGroupUncache(const EventSpawnGroupUncache_t& msg) = 0;
    virtual void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) = 0;
    virtual void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) = 0;
    virtual void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) = 0;
    virtual void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) = 0;
    virtual void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) = 0;
    virtual void v19() = 0; virtual void v20() = 0; virtual void v21() = 0;
    virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0; virtual void v25() = 0;
    virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual const char* GetName() = 0;                                     // slot 34 (+0x110): public SDK name; CAutoGameSystem's body is the shared `mov rax,[rcx+8]; ret` (server.dll:0x951a0)
    virtual void SetGameSystemGlobal(IGameSystem* pSystem) = 0; // slot 35 (+0x118)
    // slot 36 (+0x120): public SDK SetName(const char*); CAutoGameSystem's body server.dll:0x9bcf0 is
    // `mov [rcx+8],rdx; ret`, called by every static-factory initialiser with the class name (server.dll:0x62460).
    // slot 37 (+0x128): public SDK DoesGameSystemReallocate (per-class body asking the class's factory, 0x722450).
    // The three keep their placeholder spelling until every private override list in work/src is converted.
    virtual void v36() = 0; virtual void v37() = 0;
    virtual ~IGameSystem() {}                                   // slot 38 (+0x130)

    // The name belongs to the interface: classes with IGameSystem as their only RTTI base (CNavGameSystem, C_SoundscapeSystem,
    // CBodyGameSystem) keep it at +0x08 too, and further bases start at +0x10.
    const char* m_pName; // +0x08 public SDK name; written by slot 36
};
static_assert(sizeof(IGameSystem) == 0x10, "IGameSystem size");

// ---- CAutoGameSystem: the one shipped base of the game systems (0x10 bytes: vtable + name) ----
// src: RTTI `.?AVCAutoGameSystem@@` is the direct base of 70 server.dll and 77 client.dll classes (class hierarchy
//      descriptors, work/cal/hs3/rtti_server.json / rtti_client.json); no `.?AVCBaseGameSystem@@` exists in either
//      module (only CBaseGameSystemFactory, the factories' base). Size: the second base of every multiply-inheriting
//      system sits at +0x10 (client.dll CFlexSceneFileManager : CAutoGameSystem, IFlexSceneFileManager +0x10; mac552
//      typeinfo, work/cal/g6/vmi_client.tsv: CEnvCubemapFogSystem, CCharacterDecalSystem, CNotifyManager ... all
//      `CAutoGameSystem@0x0 ; <second base>@0x10`). Member: slot 36 server.dll:0x9bcf0 `mov [rcx+8],rdx` stores the
//      name each static-factory initialiser passes (0x62460: "CGameParticleManagerSystem"), slot 34 returns it.
// The class implements every IGameSystem virtual (the shared empty stubs fill the vtable of each static game system,
// e.g. CDAC_AttackRecordManager server.dll:0x11ef1c0, CGameParticleManagerSystem vtable 0xef4210: slots 1, 2, 5.. =
// 0x95180), so classes derived from it can be instantiated. Declarations only; names and order are IGameSystem's.
class CAutoGameSystem : public IGameSystem {
public:
    bool Init() override;
    void PostInit() override;
    void Shutdown() override;
    void GameInit(const EventGameInit_t& msg) override;
    void GameShutdown(const EventGameShutdown_t& msg) override;
    void GamePostInit(const EventGamePostInit_t& msg) override;
    void GamePreShutdown(const EventGamePreShutdown_t& msg) override;
    void BuildGameSessionManifest(const EventBuildGameSessionManifest_t& msg) override;
    void GameActivate(const EventGameActivate_t& msg) override;
    void ClientFullySignedOn(const EventClientFullySignedOn_t& msg) override;
    void ClientDisconnect(const EventClientDisconnect_t& msg) override;
    void GameDeactivate(const EventGameDeactivate_t& msg) override;
    void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) override;
    void SpawnGroupUncache(const EventSpawnGroupUncache_t& msg) override;
    void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override;
    void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override;
    void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override;
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;
    void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) override;
    void v19() override; void v20() override; void v21() override;
    void v22() override; void v23() override; void v24() override; void v25() override;
    void v26() override; void v27() override; void v28() override; void v29() override;
    void v30() override; void v31() override; void v32() override; void v33() override;
    const char* GetName() override;
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    void v36() override; void v37() override;
};
static_assert(sizeof(CAutoGameSystem) == 0x10, "CAutoGameSystem size");

// ---- CBaseGameSystem: NOT a shipped class (hs3 2026-11-29). ----
// The older headers of this tree derive their systems from this 0x18-byte stand-in: it is CAutoGameSystem plus the
// first 8 bytes of the deriving class (what that word is differs per class). Do not derive new classes from it: use
// CAutoGameSystem and declare the class's own member at +0x10; convert a user when its +0x10 member is known.
class CBaseGameSystem : public CAutoGameSystem {
public:
    void* m_pState; // +0x10 the deriving class's first member, see above
};
static_assert(sizeof(CBaseGameSystem) == 0x18, "CBaseGameSystem size mismatch");

#include "gamesystem_factory.h"

template <typename T, typename TBase>
inline TBase* CGameSystemReallocatingFactory<T, TBase>::CreateGameSystem()
{
    T* pSystem = static_cast<T*>(g_pMemAlloc->Alloc(sizeof(T)));
    if (pSystem) {
        memset(pSystem, 0, sizeof(T));
    }
    ::new (pSystem) T;
    pSystem->SetGameSystemGlobal(pSystem);
    return pSystem;
}

template <typename T, typename TBase>
inline void CGameSystemReallocatingFactory<T, TBase>::DestroyGameSystem(IGameSystem* pSystem)
{
    pSystem->SetGameSystemGlobal(nullptr);
    pSystem->~IGameSystem();
    g_pMemAlloc->Free(pSystem);
}
