// src: Batch 10b atexit destructors in server.dll (9 RVAs / 1,005 B, tier1 domain >= 0xb0fe80):
//      0xc3cc00 (53 B), 0xc40410 (69 B), 0xc3f9a0 (94 B), 0xc3f2e0 (121 B),
//      0xc3f570 (138 B), 0xc3da40 (140 B), 0xc43bf0 (158 B CMoveHelperServer),
//      0xc42a90 (205 B).
//      Exact twins paired with work/src/client.dll/0xc754b0_AtexitDestroyBatch10b.cpp.
//      Parked drafts (0xc3f420, 0xc44540, 0xc462b0) saved in work/nearmiss/server.dll/.
//      Reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "../../include/source2/tier0_memalloc_iface.h"

// ---- Shared tier1 raw helpers ----
struct CServerPurgedVectorRaw10b {
    int32_t m_Size;             // +0x00
    int32_t m_Align04;          // +0x04
    void* m_pMemory;            // +0x08
    int32_t m_nAllocationCount; // +0x10
    int32_t m_nGrowSize;        // +0x14

    void ReleaseMemory() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CServerPurgedVectorRaw10b() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};
static_assert(sizeof(CServerPurgedVectorRaw10b) == 0x18, "CServerPurgedVectorRaw10b size");

struct CServerUtlMemoryRaw10b {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    ~CServerUtlMemoryRaw10b() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};
static_assert(sizeof(CServerUtlMemoryRaw10b) == 0x10, "CServerUtlMemoryRaw10b size");

struct CServerUtlString10b {
    char* m_pString; // +0x00
    void Clear();    // src: server.dll:0xbdd1b0
    ~CServerUtlString10b() {
        if (m_pString) {
            Clear();
        }
    }
};

struct CServerLinkedListNode16_10b {
    uint64_t m_Element;  // +0x00
    uint16_t m_Previous; // +0x08
    uint16_t m_Next;     // +0x0a
};

struct CServerUtlLinkedList16_10b {
    CServerLinkedListNode16_10b* m_pMemory; // +0x00
    int32_t m_nAllocationCount;             // +0x08
    int32_t m_nGrowSize;                    // +0x0c
    uint16_t m_Head;                        // +0x10
    uint16_t m_Tail;                        // +0x12
    uint16_t m_FirstFree;                   // +0x14
    uint16_t m_ElementCount;                // +0x16
    uint16_t m_NumAlloc;                    // +0x18
    uint16_t m_LastAlloc;                   // +0x1a

    void RemoveAll() {
        if (m_LastAlloc == 0xffff) {
            return;
        }
        uint16_t i = m_Head;
        if (i != 0xffff) {
            while (i != 0xffff) {
                uint16_t next = m_pMemory[i].m_Next;
                CServerLinkedListNode16_10b& internalElem = m_pMemory[i];
                internalElem.m_Previous = i;
                internalElem.m_Next = (next == 0xffff) ? m_FirstFree : next;
                i = next;
            }
            if (m_Head != 0xffff) {
                m_FirstFree = m_Head;
            }
        }
        m_Head = 0xffff;
        m_Tail = 0xffff;
        m_ElementCount = 0;
    }

    ~CServerUtlLinkedList16_10b() {
        RemoveAll();
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

// ---- Base interfaces ----
class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CAutoGameSystem : public IGameSystem {
public:
    const char* m_pName; // +0x08
};

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class IGameEventManager2 {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void RemoveListener(IGameEventListener2* pListener) = 0; // +0x28
};
extern IGameEventManager2* g_pGameEventManager; // src: server.dll:0x12b3870

class CGameEventListener : public IGameEventListener2 {
public:
    ~CGameEventListener() override {
        if (m_bRegistered) {
            if (g_pGameEventManager) {
                g_pGameEventManager->RemoveListener(this);
            }
            m_bRegistered = false;
        }
    }
    bool m_bRegistered; // +0x08
};

// ---- 1. server.dll:0xc3cc00 (53 B): CUtlBuffer/CBufferString-like short-capacity buffer ----
struct CServerShortCapBuffer10b {
    uint16_t m_nCapacity; // +0x02 (offset from base struct)
    uint32_t m_nAlign04;
    void* m_pData;        // +0x08

    ~CServerShortCapBuffer10b() {
        if (m_nCapacity > 1) {
            g_pMemAlloc->Free(m_pData);
        }
        m_pData = nullptr;
    }
};
struct CServerShortCapHolder10b {
    uint16_t m_nLen;
    CServerShortCapBuffer10b m_buf;
};
extern CServerShortCapHolder10b g_ShortCapBuf_1277348; // src: guess - global buffer at 0x1277348

// src: guess - atexit destructor for global short-capacity buffer
void __cdecl AtexitDestroyShortCapBuf_1277348() {
    g_ShortCapBuf_1277348.~CServerShortCapHolder10b();
}

// ---- 2. server.dll:0xc40410 (69 B): 4-element array of 0x40-byte entries starting with CUtlString ----
struct CServerNamedSlotEntry10b {
    CServerUtlString10b m_str;
    uint64_t m_nWords[7];
};
static_assert(sizeof(CServerNamedSlotEntry10b) == 0x40, "CServerNamedSlotEntry10b size");
extern CServerNamedSlotEntry10b g_NamedSlots_12d9550[4]; // src: guess - global slot array at 0x12d9550

// src: guess - atexit destructor for 4-element CUtlString slot array
void __cdecl AtexitDestroyNamedSlots_12d9550() {
    size_t n = 4;
    CServerNamedSlotEntry10b* p = &g_NamedSlots_12d9550[4];
    do {
        --p;
        --n;
        p->~CServerNamedSlotEntry10b();
    } while (n != 0);
}

// ---- 3. server.dll:0xc3f9a0 (94 B): CFlexScene-like inner/outer member + CUtlMemory ----
void ServerCleanup_297ee0(void* pObj); // src: server.dll:0x297ee0
void ServerCleanup_1f9ec0(void* pObj); // src: server.dll:0x1f9ec0

struct CServerPairInner10b {
    int32_t m_Size;               // +0x00
    int32_t m_Align04;            // +0x04
    CServerUtlMemoryRaw10b m_mem; // +0x08..+0x18
    ~CServerPairInner10b() { ServerCleanup_1f9ec0(this); }
};
struct CServerPairOuter10b {
    CServerPairInner10b m_inner;
    ~CServerPairOuter10b() { ServerCleanup_297ee0(this); }
};
extern CServerPairOuter10b g_PairOuter_11f6998; // src: guess - global object at 0x11f6998

// src: guess - atexit destructor for global CUtlMemory wrapper
void __cdecl AtexitDestroyPairOuter_11f6998() {
    g_PairOuter_11f6998.~CServerPairOuter10b();
}

// ---- 4. server.dll:0xc44540 (115 B): Intrusive registry cleanup loop ----
class IRegistryItem10b {
public:
    virtual void Slot0() = 0;
    virtual void Release() = 0; // +0x08
};
struct CServerRegistryNode10b {
    uint64_t m_nKey;
    IRegistryItem10b* m_pItem; // +0x08
};
struct CServerRegistryPool10b {
    uint64_t m_nWords[8];
    void FreeNode(CServerRegistryNode10b* pNode); // src: server.dll:0x781b30
};
struct CServerRegistry10b {
    uint64_t m_aHead[6];                // +0x00..+0x30
    CServerRegistryPool10b m_pool;      // +0x30
    uint64_t m_nBucketCount;
    uint16_t m_nFlags;
    uint8_t m_bLocked;
    bool m_bInitialized;                // +0x4b (0x1288b3b - 0x1288af0)

    void BeginIteration(void* pState);  // src: server.dll:0x76b690
    CServerRegistryNode10b* PopNext();  // src: server.dll:0x76b830
    void Shutdown();                    // src: server.dll:0x76b420

    ~CServerRegistry10b() {
        void* pState = nullptr;
        BeginIteration(&pState);
        CServerRegistryNode10b* pNode;
        while ((pNode = PopNext()) != nullptr) {
            IRegistryItem10b* pItem = pNode->m_pItem;
            m_pool.FreeNode(pNode);
            if (pItem) {
                pItem->Release();
            }
        }
        m_bInitialized = false;
        Shutdown();
    }
};
extern CServerRegistry10b g_Registry_1288af0; // src: guess - global registry at 0x1288af0

// src: guess - atexit destructor for global registry
void __cdecl AtexitDestroyRegistry_1288af0() {
    g_Registry_1288af0.~CServerRegistry10b();
}

// ---- 5. server.dll:0xc3f2e0 (121 B): Flag-guarded owned object container ----
class IOwnedCleanup10b {
public:
    virtual ~IOwnedCleanup10b() {}
};
struct CServerOwnedList10b {
    void* m_pHead;            // +0x00
    void* m_pBuffer;          // +0x08
    uint64_t m_nReserve;      // +0x10
    IOwnedCleanup10b* m_pObj; // +0x18

    void ClearItems(); // src: server.dll:0x3c0dd0

    ~CServerOwnedList10b() {
        ClearItems();
        if (m_pBuffer) {
            g_pMemAlloc->Free(m_pBuffer);
            m_pBuffer = nullptr;
        }
        m_pHead = nullptr;
    }
};
struct CServerOwnedHolder10b {
    bool m_bActive;              // +0x00
    CServerOwnedList10b m_list;  // +0x08

    ~CServerOwnedHolder10b() {
        if (m_bActive) {
            m_bActive = false;
            m_list.ClearItems();
            if (m_list.m_pObj) {
                delete m_list.m_pObj;
            }
            m_list.m_pObj = nullptr;
        }
    }
};
extern CServerOwnedHolder10b g_OwnedHolder_127a9d8; // src: guess - global owned holder at 0x127a9d8

// src: guess - atexit destructor for flag-guarded owned holder
void __cdecl AtexitDestroyOwnedHolder_127a9d8() {
    g_OwnedHolder_127a9d8.~CServerOwnedHolder10b();
}

// ---- 6. server.dll:0xc3f570 (138 B): 2-element array of 0x30-byte vector wrappers ----
void ServerCleanup_71ced0(void* pObj); // src: server.dll:0x71ced0
void ServerCleanup_71faa0(void* pObj); // src: server.dll:0x71faa0

struct CServerVecEntryBody10b {
    int32_t m_Size;               // +0x00
    int32_t m_Align04;            // +0x04
    CServerUtlMemoryRaw10b m_mem; // +0x08..+0x18
    uint64_t m_nFirstLink;        // +0x18
    uint64_t m_nLastLink;         // +0x20
    uint64_t m_nEntryCount;       // +0x28
    ~CServerVecEntryBody10b() { ServerCleanup_71faa0(this); }
};
struct CServerVecEntry10b {
    CServerVecEntryBody10b m_body;
    ~CServerVecEntry10b() { ServerCleanup_71ced0(this); }
};
static_assert(sizeof(CServerVecEntry10b) == 0x30, "CServerVecEntry10b size");
extern CServerVecEntry10b g_VecEntries_127b650[2]; // src: guess - global 2-element array at 0x127b650

// src: guess - atexit destructor for 2-element vector wrapper array
void __cdecl AtexitDestroyVecEntries_127b650() {
    size_t n = 2;
    CServerVecEntry10b* p = &g_VecEntries_127b650[2];
    do {
        --p;
        --n;
        p->~CServerVecEntry10b();
    } while (n != 0);
}

// ---- 7. server.dll:0xc3da40 (140 B): CUtlMap / CUtlRBTree-like int-key hash table ----
struct CServerIntHashEntry10b {
    int32_t m_nKey;   // +0x00
    int32_t m_nValue; // +0x04
};
struct CServerIntHashTable10b {
    CServerIntHashEntry10b* m_pMemory; // +0x00
    int32_t m_nAllocationCount;        // +0x08
    int32_t m_nGrowSize;               // +0x0c
    int32_t m_nCount;                  // +0x10

    void RemoveAll() {
        int32_t nCount = m_nCount;
        CServerIntHashEntry10b* pMem = m_pMemory;
        if (nCount != 0) {
            for (int32_t i = m_nAllocationCount - 1; i >= 0; --i) {
                if (pMem[i].m_nKey >= 0) {
                    pMem[i].m_nKey = static_cast<int32_t>(0x80000000);
                    if (--nCount == 0) {
                        pMem = m_pMemory;
                        break;
                    }
                }
            }
            m_nCount = 0;
        }
    }

    ~CServerIntHashTable10b() {
        RemoveAll();
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};
extern CServerIntHashTable10b g_IntHashTable_11f3f78; // src: guess - global int hash table at 0x11f3f78

// src: guess - atexit destructor for int-key hash table
void __cdecl AtexitDestroyIntHashTable_11f3f78() {
    g_IntHashTable_11f3f78.~CServerIntHashTable10b();
}

// ---- 8. server.dll:0xc43bf0 (158 B): CMoveHelperServer : public IMoveHelper ----
extern void* g_pSystemOwner_12b8b50; // src: guess - global owner pointer cleared on dtor

class IMoveHelper {
public:
    virtual ~IMoveHelper() {}
};

class CMoveHelperServer : public IMoveHelper {
public:
    virtual ~CMoveHelperServer() {
        g_pSystemOwner_12b8b50 = nullptr;
    }
    uint64_t m_nHostEnt;             // +0x08
    CServerPurgedVectorRaw10b m_vec; // +0x10
};
extern CMoveHelperServer g_MoveHelperServer; // src: RTTI .?AVCMoveHelperServer@@

// src: RTTI .?AVCMoveHelperServer@@
void __cdecl AtexitDestroySystemWithVec_11f9520() {
    g_MoveHelperServer.~CMoveHelperServer();
}

// ---- 9. server.dll:0xc462b0 (189 B): CEconItemSystem with CDACItemSchema and CGameEventListener ----
class CDACItemSchemaBase {
public:
    virtual void Slot000() {}
    virtual void ClearOwnedAt200(void* pOwned);
};
class CDACItemSchema : public CDACItemSchemaBase {
public:
    void* m_pFields[0x31]; // +0x08..+0x190
    void* m_pOwned;        // +0x190 (0x1308938 - 0x13087a8)

    void DestroyBaseA(); // src: server.dll:0x2981c0
    void DestroyBaseB(); // src: server.dll:0x296db0
    void ReleaseOwned(); // src: server.dll:0x9af270

    ~CDACItemSchema() {
        if (m_pOwned) {
            ClearOwnedAt200(m_pOwned);
            m_pOwned = nullptr;
        }
        DestroyBaseB();
    }
};
struct CServerEconTailMember10b {
    uint64_t m_nVal;
    ~CServerEconTailMember10b(); // src: server.dll:0x1dd410
};
class CEconItemSystem {
public:
    virtual ~CEconItemSystem() {
        m_schema.ReleaseOwned();
    }
    CDACItemSchema m_schema;           // +0x08 (0x13087a8)
    uint64_t m_aSchemaBody[0x9f];      // +0x198..+0x690
    CServerEconTailMember10b m_tail;   // +0x698 (0x1308e38 - 0x13087a0)
    uint64_t m_aTailBody[12];          // +0x6a0..+0x700
};
struct CEconItemSystemHolder10b {
    CEconItemSystem m_system;          // +0x00 (0x13087a0)
    CGameEventListener m_listener;     // +0x700 (0x1308ea0)
};
extern CEconItemSystemHolder10b g_EconItemSchema_13087a0; // src: RTTI .?AVCEconItemSystem@@

// src: RTTI .?AVCEconItemSystem@@
void __cdecl AtexitDestroyEconItemSchema_13087a0() {
    g_EconItemSchema_13087a0.m_listener.~CGameEventListener();
    g_EconItemSchema_13087a0.m_system.~CEconItemSystem();
}

// ---- 10. server.dll:0xc42a90 (205 B): CUtlLinkedList<uint64_t, uint16_t> ----
extern CServerUtlLinkedList16_10b g_LinkedList16_11f8888; // src: guess - global linked list at 0x11f8888

// src: guess - atexit destructor for global linked list
void __cdecl AtexitDestroyLinkedList16_11f8888() {
    g_LinkedList16_11f8888.~CServerUtlLinkedList16_10b();
}

// ---- 11. server.dll:0xc3f420 (214 B): Dual-base CAutoGameSystem + refcounted ptr + owned 0x10 ptr ----
class IRefTarget10b {
public:
    virtual void DeleteThis(int nFlags) = 0; // +0x00
    virtual bool OnZeroRefs() = 0;           // +0x08
};
struct CServerRefCounted10b {
    void* m_pVtbl;
    IRefTarget10b* m_pTarget; // +0x08 (actually embedded interface)
    // volatile: atomic reference count modified via _InterlockedExchangeAdd
    volatile long m_nRefCount; // +0x10

    IRefTarget10b* GetTarget() {
        return reinterpret_cast<IRefTarget10b*>(&m_pTarget);
    }
};
struct CServerOwned16_10b {
    uint64_t m_aData[2];
    ~CServerOwned16_10b(); // src: server.dll:0xbd8380
};
static_assert(sizeof(CServerOwned16_10b) == 0x10, "CServerOwned16_10b size");
struct CServerInnerMember10b {
    uint64_t m_aData[6];
    ~CServerInnerMember10b(); // src: server.dll:0x1f2750
};
class ISecondaryBase10b {
public:
    virtual ~ISecondaryBase10b() {}
};
class CServerRefGameSystem10b : public CAutoGameSystem, public ISecondaryBase10b {
public:
    virtual ~CServerRefGameSystem10b() {
        CServerRefCounted10b* pRef = m_pRef;
        if (pRef) {
            if (_InterlockedExchangeAdd(&pRef->m_nRefCount, -1) == 1) {
                if (pRef->GetTarget()->OnZeroRefs()) {
                    pRef->GetTarget()->DeleteThis(1);
                }
            }
            m_pRef = nullptr;
        }
        CServerOwned16_10b* p = m_pOwned;
        if (p) {
            delete p;
        }
        m_pOwned = nullptr;
    }
    uint64_t m_nField18;
    uint64_t m_nField20;
    CServerInnerMember10b m_inner; // +0x28..+0x58
    CServerOwned16_10b* m_pOwned;  // +0x58
    CServerUtlString10b m_str;     // +0x60
    CServerRefCounted10b* m_pRef;  // +0x68
};
extern CServerRefGameSystem10b g_RefGameSystem_11f6680; // src: guess - global system at 0x11f6680

// src: guess - atexit destructor for refcounted dual-base game system
void __cdecl AtexitDestroyRefGameSystem_11f6680() {
    g_RefGameSystem_11f6680.~CServerRefGameSystem10b();
}
