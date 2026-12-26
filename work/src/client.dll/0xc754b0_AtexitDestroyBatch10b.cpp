// src: Batch 10b atexit destructors in client.dll (10 RVAs / 1,172 B, tier1 domain >= 0xa44650):
//      0xc72670 (53 B), 0xc7a9f0 (69 B), 0xc7db40 (94 B), 0xc75380 (121 B),
//      0xc75630 (138 B), 0xc73710 (140 B), 0xc804e0 (158 B CMoveHelperClient),
//      0xc76b20 (167 B ClientModeShared twin of 0xc76a70), 0xc7f9a0 (205 B), 0xc7f840 (227 B).
//      Exact twins paired with work/src/server.dll/0xc3f420_AtexitDestroyBatch10b.cpp.
//      Parked drafts (0xc754b0, 0xc80b50, 0xc85d10) saved in work/nearmiss/client.dll/.
//      Reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "../../include/source2/tier0_memalloc_iface.h"

// ---- Shared tier1 raw helpers ----
struct CClientPurgedVectorRaw10b {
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

    ~CClientPurgedVectorRaw10b() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};
static_assert(sizeof(CClientPurgedVectorRaw10b) == 0x18, "CClientPurgedVectorRaw10b size");

struct CClientUtlMemoryRaw10b {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    ~CClientUtlMemoryRaw10b() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};
static_assert(sizeof(CClientUtlMemoryRaw10b) == 0x10, "CClientUtlMemoryRaw10b size");

struct CClientUtlString10b {
    char* m_pString; // +0x00
    void Clear();    // src: client.dll:0xaf4d00
    ~CClientUtlString10b() {
        if (m_pString) {
            Clear();
        }
    }
};

struct CClientLinkedListNode16_10b {
    uint64_t m_Element;  // +0x00
    uint16_t m_Previous; // +0x08
    uint16_t m_Next;     // +0x0a
};

struct CClientUtlLinkedList16_10b {
    CClientLinkedListNode16_10b* m_pMemory; // +0x00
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
                CClientLinkedListNode16_10b& internalElem = m_pMemory[i];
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

    ~CClientUtlLinkedList16_10b() {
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
extern IGameEventManager2* g_pClientGameEventManager; // src: client.dll:0x118d6a0

class CGameEventListener : public IGameEventListener2 {
public:
    ~CGameEventListener() override {
        if (m_bRegistered) {
            if (g_pClientGameEventManager) {
                g_pClientGameEventManager->RemoveListener(this);
            }
            m_bRegistered = false;
        }
    }
    bool m_bRegistered; // +0x08
};

class IClientMode {
public:
    virtual ~IClientMode() {}
};

// ---- 1. client.dll:0xc72670 (53 B) ----
struct CClientShortCapBuffer10b {
    uint16_t m_nCapacity;
    uint32_t m_nAlign04;
    void* m_pData;

    ~CClientShortCapBuffer10b() {
        if (m_nCapacity > 1) {
            g_pMemAlloc->Free(m_pData);
        }
        m_pData = nullptr;
    }
};
struct CClientShortCapHolder10b {
    uint16_t m_nLen;
    CClientShortCapBuffer10b m_buf;
};
extern CClientShortCapHolder10b g_ClientShortCapBuf; // src: guess - twin of server.dll:0xc3cc00

// src: guess - atexit destructor for client short-capacity buffer
void __cdecl AtexitDestroyClientShortCapBuf() {
    g_ClientShortCapBuf.~CClientShortCapHolder10b();
}

// ---- 2. client.dll:0xc7a9f0 (69 B) ----
struct CClientNamedSlotEntry10b {
    CClientUtlString10b m_str;
    uint64_t m_nWords[7];
};
static_assert(sizeof(CClientNamedSlotEntry10b) == 0x40, "CClientNamedSlotEntry10b size");
extern CClientNamedSlotEntry10b g_ClientNamedSlots[4]; // src: guess - twin of server.dll:0xc40410

// src: guess - atexit destructor for 4-element client CUtlString slot array
void __cdecl AtexitDestroyClientNamedSlots() {
    size_t n = 4;
    CClientNamedSlotEntry10b* p = &g_ClientNamedSlots[4];
    do {
        --p;
        --n;
        p->~CClientNamedSlotEntry10b();
    } while (n != 0);
}

// ---- 3. client.dll:0xc7db40 (94 B) ----
void ClientCleanup_6b0b70(void* pObj); // src: client.dll:0x6b0b70
void ClientCleanup_126d30(void* pObj); // src: client.dll:0x126d30

struct CClientPairInner10b {
    int32_t m_Size;
    int32_t m_Align04;
    CClientUtlMemoryRaw10b m_mem;
    ~CClientPairInner10b() { ClientCleanup_126d30(this); }
};
struct CClientPairOuter10b {
    CClientPairInner10b m_inner;
    ~CClientPairOuter10b() { ClientCleanup_6b0b70(this); }
};
extern CClientPairOuter10b g_ClientPairOuter; // src: guess - twin of server.dll:0xc3f9a0

// src: guess - atexit destructor for client CUtlMemory wrapper
void __cdecl AtexitDestroyClientPairOuter() {
    g_ClientPairOuter.~CClientPairOuter10b();
}

// ---- 4. client.dll:0xc80b50 (115 B) ----
class IClientRegistryItem10b {
public:
    virtual void Slot0() = 0;
    virtual void Release() = 0; // +0x08
};
struct CClientRegistryNode10b {
    uint64_t m_nKey;
    IClientRegistryItem10b* m_pItem; // +0x08
};
struct CClientRegistryPool10b {
    uint64_t m_nWords[8];
    void FreeNode(CClientRegistryNode10b* pNode); // src: client.dll:0x2f65f0
};
struct CClientRegistry10b {
    uint64_t m_aHead[6];
    CClientRegistryPool10b m_pool;
    uint64_t m_nBucketCount;
    uint16_t m_nFlags;
    uint8_t m_bLocked;
    bool m_bInitialized;

    void BeginIteration(void* pState);  // src: client.dll:0x2d01d0
    CClientRegistryNode10b* PopNext();  // src: client.dll:0x2d0370
    void Shutdown();                    // src: client.dll:0x2d0010

    ~CClientRegistry10b() {
        void* pState = nullptr;
        BeginIteration(&pState);
        CClientRegistryNode10b* pNode;
        while ((pNode = PopNext()) != nullptr) {
            IClientRegistryItem10b* pItem = pNode->m_pItem;
            m_pool.FreeNode(pNode);
            if (pItem) {
                pItem->Release();
            }
        }
        m_bInitialized = false;
        Shutdown();
    }
};
extern CClientRegistry10b g_ClientRegistry; // src: guess - twin of server.dll:0xc44540

// src: guess - atexit destructor for client global registry
void __cdecl AtexitDestroyClientRegistry() {
    g_ClientRegistry.~CClientRegistry10b();
}

// ---- 5. client.dll:0xc75380 (121 B) ----
class IClientOwnedCleanup10b {
public:
    virtual ~IClientOwnedCleanup10b() {}
};
struct CClientOwnedList10b {
    void* m_pHead;
    void* m_pBuffer;
    uint64_t m_nReserve;
    IClientOwnedCleanup10b* m_pObj;

    void ClearItems(); // src: client.dll:0x27f300

    ~CClientOwnedList10b() {
        ClearItems();
        if (m_pBuffer) {
            g_pMemAlloc->Free(m_pBuffer);
            m_pBuffer = nullptr;
        }
        m_pHead = nullptr;
    }
};
struct CClientOwnedHolder10b {
    bool m_bActive;
    CClientOwnedList10b m_list;

    ~CClientOwnedHolder10b() {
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
extern CClientOwnedHolder10b g_ClientOwnedHolder; // src: guess - twin of server.dll:0xc3f2e0

// src: guess - atexit destructor for client flag-guarded owned holder
void __cdecl AtexitDestroyClientOwnedHolder() {
    g_ClientOwnedHolder.~CClientOwnedHolder10b();
}

// ---- 6. client.dll:0xc75630 (138 B) ----
void ClientCleanup_60d490(void* pObj); // src: client.dll:0x60d490
void ClientCleanup_610030(void* pObj); // src: client.dll:0x610030

struct CClientVecEntryBody10b {
    int32_t m_Size;
    int32_t m_Align04;
    CClientUtlMemoryRaw10b m_mem;
    uint64_t m_nFirstLink;
    uint64_t m_nLastLink;
    uint64_t m_nEntryCount;
    ~CClientVecEntryBody10b() { ClientCleanup_610030(this); }
};
struct CClientVecEntry10b {
    CClientVecEntryBody10b m_body;
    ~CClientVecEntry10b() { ClientCleanup_60d490(this); }
};
static_assert(sizeof(CClientVecEntry10b) == 0x30, "CClientVecEntry10b size");
extern CClientVecEntry10b g_ClientVecEntries[2]; // src: guess - twin of server.dll:0xc3f570

// src: guess - atexit destructor for 2-element client vector wrapper array
void __cdecl AtexitDestroyClientVecEntries() {
    size_t n = 2;
    CClientVecEntry10b* p = &g_ClientVecEntries[2];
    do {
        --p;
        --n;
        p->~CClientVecEntry10b();
    } while (n != 0);
}

// ---- 7. client.dll:0xc73710 (140 B) ----
struct CClientIntHashEntry10b {
    int32_t m_nKey;
    int32_t m_nValue;
};
struct CClientIntHashTable10b {
    CClientIntHashEntry10b* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
    int32_t m_nCount;

    void RemoveAll() {
        int32_t nCount = m_nCount;
        CClientIntHashEntry10b* pMem = m_pMemory;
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

    ~CClientIntHashTable10b() {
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
extern CClientIntHashTable10b g_ClientIntHashTable; // src: guess - twin of server.dll:0xc3da40

// src: guess - atexit destructor for client int-key hash table
void __cdecl AtexitDestroyClientIntHashTable() {
    g_ClientIntHashTable.~CClientIntHashTable10b();
}

// ---- 8. client.dll:0xc804e0 (158 B): CMoveHelperClient : public IMoveHelper ----
extern void* g_pClientSystemOwner; // src: guess - twin of server.dll:0xc43bf0

class IMoveHelper {
public:
    virtual ~IMoveHelper() {}
};

class CMoveHelperClient : public IMoveHelper {
public:
    virtual ~CMoveHelperClient() {
        g_pClientSystemOwner = nullptr;
    }
    uint64_t m_nHostEnt;             // +0x08
    CClientPurgedVectorRaw10b m_vec; // +0x10
};
extern CMoveHelperClient g_MoveHelperClient; // src: RTTI .?AVCMoveHelperClient@@

// src: RTTI .?AVCMoveHelperClient@@
void __cdecl AtexitDestroyClientSystemWithVec() {
    g_MoveHelperClient.~CMoveHelperClient();
}

// ---- 9. client.dll:0xc76b20 (167 B): ClientModeShared twin of 0xc76a70 ----
void ClientCleanup_70d160(void* pObj); // src: client.dll:0x70d160

struct CClientModeHelper10b {
    uint64_t m_nVal00;
    uint64_t m_nVal08;
    uint64_t m_nVal10;
    uint64_t m_nVal18;
    ~CClientModeHelper10b() { ClientCleanup_70d160(this); }
};
static_assert(sizeof(CClientModeHelper10b) == 0x20, "CClientModeHelper10b size");
class ClientModeShared : public IClientMode, public CGameEventListener {
public:
    virtual ~ClientModeShared() {
        CClientModeHelper10b* p = m_pHelper;
        m_pHelper = nullptr;
        if (p) {
            delete p;
        }
    }
    uint64_t m_nField18;
    uint64_t m_nField20;
    uint64_t m_nField28;
    uint64_t m_nField30;
    CClientModeHelper10b* m_pHelper; // +0x38
};
extern ClientModeShared g_ClientModeShared_10aec50; // src: RTTI ClientModeShared

void __cdecl AtexitDestroyClientModeShared_10aec50() {
    g_ClientModeShared_10aec50.~ClientModeShared();
}

// ---- 10. client.dll:0xc85d10 (189 B): CEconItemSystem with CDACItemSchema and CGameEventListener ----
class CDACItemSchema {
public:
    virtual void Slot000() {}
    virtual void ClearOwnedAt200();
    void* m_pFields[0x31];
    void* m_pOwned;

    void DestroyBaseA(); // src: client.dll:0x666330
    void DestroyBaseB(); // src: client.dll:0x667150
    void ReleaseOwned(); // src: client.dll:0x9079b0

    ~CDACItemSchema() {
        if (m_pOwned) {
            ClearOwnedAt200();
            m_pOwned = nullptr;
        }
        DestroyBaseB();
    }
};
struct CClientEconTailMember10b {
    uint64_t m_nVal;
    ~CClientEconTailMember10b(); // src: client.dll:0x0b8940
};
class CEconItemSystem {
public:
    virtual ~CEconItemSystem() {
        m_schema.ReleaseOwned();
    }
    CDACItemSchema m_schema;
    uint64_t m_aSchemaBody[0x9f];
    CClientEconTailMember10b m_tail;
    uint64_t m_aTailBody[12];
};
struct CClientEconItemSystemHolder10b {
    CEconItemSystem m_system;
    CGameEventListener m_listener;
};
extern CClientEconItemSystemHolder10b g_ClientEconItemSchema; // src: RTTI .?AVCEconItemSystem@@

// src: RTTI .?AVCEconItemSystem@@
void __cdecl AtexitDestroyClientEconItemSchema() {
    g_ClientEconItemSchema.m_listener.~CGameEventListener();
    g_ClientEconItemSchema.m_system.~CEconItemSystem();
}

// ---- 11. client.dll:0xc7f9a0 (205 B): CUtlLinkedList<uint64_t, uint16_t> ----
extern CClientUtlLinkedList16_10b g_ClientLinkedList16; // src: guess - twin of server.dll:0xc42a90

// src: guess - atexit destructor for client global linked list
void __cdecl AtexitDestroyClientLinkedList16() {
    g_ClientLinkedList16.~CClientUtlLinkedList16_10b();
}

// ---- 12. client.dll:0xc754b0 (214 B) ----
class IClientRefTarget10b {
public:
    virtual void DeleteThis(int nFlags) = 0; // +0x00
    virtual bool OnZeroRefs() = 0;           // +0x08
};
struct CClientRefCounted10b {
    void* m_pVtbl;
    IClientRefTarget10b* m_pTarget;
    // volatile: atomic reference count modified via _InterlockedExchangeAdd
    volatile long m_nRefCount;

    IClientRefTarget10b* GetTarget() {
        return reinterpret_cast<IClientRefTarget10b*>(&m_pTarget);
    }
};
struct CClientOwned16_10b {
    uint64_t m_aData[2];
    ~CClientOwned16_10b(); // src: client.dll:0xbf5240
};
static_assert(sizeof(CClientOwned16_10b) == 0x10, "CClientOwned16_10b size");
struct CClientInnerMember10b {
    uint64_t m_aData[6];
    ~CClientInnerMember10b(); // src: client.dll:0x2d3860
};
class IClientSecondaryBase10b {
public:
    virtual ~IClientSecondaryBase10b() {}
};
class CClientRefGameSystem10b : public CAutoGameSystem, public IClientSecondaryBase10b {
public:
    virtual ~CClientRefGameSystem10b() {
        CClientRefCounted10b* pRef = m_pRef;
        if (pRef) {
            if (_InterlockedExchangeAdd(&pRef->m_nRefCount, -1) == 1) {
                if (pRef->GetTarget()->OnZeroRefs()) {
                    pRef->GetTarget()->DeleteThis(1);
                }
            }
            m_pRef = nullptr;
        }
        CClientOwned16_10b* p = m_pOwned;
        if (p) {
            delete p;
        }
        m_pOwned = nullptr;
    }
    uint64_t m_nField18;
    uint64_t m_nField20;
    CClientInnerMember10b m_inner;
    CClientOwned16_10b* m_pOwned;
    CClientUtlString10b m_str;
    CClientRefCounted10b* m_pRef;
};
extern CClientRefGameSystem10b g_ClientRefGameSystem; // src: guess - twin of server.dll:0xc3f420

// src: guess - atexit destructor for client refcounted dual-base game system
void __cdecl AtexitDestroyClientRefGameSystem() {
    g_ClientRefGameSystem.~CClientRefGameSystem10b();
}

// ---- 13. client.dll:0xc7f840 (227 B) ----
void ClientCleanup_c09ec0(void* pObj); // src: client.dll:0xc09ec0
void ClientCleanup_851f50(void* pObj); // src: client.dll:0x851f50
void ClientCleanup_664ff0(void* pObj); // src: client.dll:0x664ff0

struct CClientSysTail10b {
    uint64_t m_nVal;
    ~CClientSysTail10b() { ClientCleanup_c09ec0(this); }
};
struct CClientSysMidBody10b {
    int32_t m_Size;
    int32_t m_Align04;
    CClientUtlMemoryRaw10b m_mem;
    uint64_t m_nFirstLink;
    uint64_t m_nLastLink;
    uint64_t m_nEntryCount;
    ~CClientSysMidBody10b() { ClientCleanup_664ff0(this); }
};
struct CClientSysMid10b {
    CClientSysMidBody10b m_body;
    ~CClientSysMid10b() { ClientCleanup_851f50(this); }
};
class CClientComplexSystem10b : public CAutoGameSystem {
public:
    uint64_t m_nField10;
    CClientPurgedVectorRaw10b m_vec;
    CClientSysMid10b m_mid;
    CClientSysTail10b m_tail;
};
extern CClientComplexSystem10b g_ClientComplexSystem; // src: guess - twin of server.dll:0xc427e0

// src: guess - atexit destructor for client global complex game system
void __cdecl AtexitDestroyClientComplexSystem() {
    g_ClientComplexSystem.~CClientComplexSystem10b();
}
