// src: atexit destructors (batch 11) in server.dll (tier1 domain >= 0xb0fe80);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

// ---- Shared raw tier1 container helpers ----
struct CServerPurgedVectorRaw11 {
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

    ~CServerPurgedVectorRaw11() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};
static_assert(sizeof(CServerPurgedVectorRaw11) == 0x18, "CServerPurgedVectorRaw11 size");

struct CServerUtlMemoryRaw11 {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    ~CServerUtlMemoryRaw11() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};
static_assert(sizeof(CServerUtlMemoryRaw11) == 0x10, "CServerUtlMemoryRaw11 size");

// ---- Shared tier0/server helpers ----
class CThreadMutex {
public:
    __declspec(dllimport) ~CThreadMutex();
    uint8_t m_opaque[0x38];
};
static_assert(sizeof(CThreadMutex) == 0x38, "CThreadMutex size");

void ServerCleanup_bdfac0(void* pObj); // src: server.dll:0xbdfac0
void ServerCleanup_bdfb80(void* pObj); // src: server.dll:0xbdfb80
void ServerCleanup_414e90(void* pObj); // src: server.dll:0x414e90
void ServerCleanup_bdd1b0(void* pObj); // src: server.dll:0xbdd1b0
void ServerCleanup_ad3390(void* pObj); // src: server.dll:0xad3390
void ServerDelete_b7f090(void* pMem, size_t nBytes); // src: server.dll:0xb7f090

// ---- 1. server.dll:0xc3cc00 (53 B): short-capacity heap buffer (fixed layout) ----
struct CServerShortCapHolder11 {
    uint16_t m_nLen;      // +0x00
    uint16_t m_nCapacity; // +0x02
    uint32_t m_nFlags;    // +0x04
    void* m_pData;        // +0x08

    ~CServerShortCapHolder11() {
        if (m_nCapacity > 1) {
            g_pMemAlloc->Free(m_pData);
        }
        m_pData = nullptr;
    }
};
static_assert(offsetof(CServerShortCapHolder11, m_nCapacity) == 0x02, "m_nCapacity offset");
static_assert(offsetof(CServerShortCapHolder11, m_pData) == 0x08, "m_pData offset");
extern CServerShortCapHolder11 g_ShortCapBuf_1277348; // src: guess - global buffer at 0x1277348

// src: guess - atexit destructor for global short-capacity buffer
void __cdecl AtexitDestroyShortCapBuf11_1277348() {
    g_ShortCapBuf_1277348.~CServerShortCapHolder11();
}

// ---- 2. server.dll:0xc44cc0 (116 B): CPostProcessSystem ----
class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CAutoGameSystem : public IGameSystem {
public:
    virtual ~CAutoGameSystem() {}
    const char* m_pszName; // +0x08
};
static_assert(sizeof(CAutoGameSystem) == 0x10, "CAutoGameSystem size");

class IGameEventManager2_11 {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void RemoveListener(void* pListener) = 0;
};
extern IGameEventManager2_11* g_pGameEventManager_12b3870; // src: guess - server.dll:0x12b3870

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class CGameEventListener : public IGameEventListener2 {
public:
    virtual ~CGameEventListener() {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManager_12b3870) {
                g_pGameEventManager_12b3870->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }
    bool m_bRegisteredForEvents; // +0x08
};

class CPostProcessSystem : public CAutoGameSystem, public CGameEventListener {
public:
    virtual ~CPostProcessSystem() {
        m_nHandle = -1;
    }
    int32_t m_nFlags20; // +0x20
    int32_t m_nHandle;  // +0x24
};
static_assert(offsetof(CPostProcessSystem, m_nHandle) == 0x24, "CPostProcessSystem::m_nHandle");
extern CPostProcessSystem g_PostProcessSystem_11f9ef0; // src: RTTI .?AVCPostProcessSystem@@

// src: RTTI .?AVCPostProcessSystem@@
void __cdecl AtexitDestroyPostProcessSystem11() {
    g_PostProcessSystem_11f9ef0.~CPostProcessSystem();
}

// ---- 3. server.dll:0xc3a440 (186 B): CGameConfiguration ----
class IAppSystem {
public:
    virtual void AppSystemSlot() = 0;
};

class ISource2ClientConfig : public IAppSystem {
public:
};

class ISource2ServerConfig : public IAppSystem {
public:
};

class IGameConfiguration : public ISource2ClientConfig, public ISource2ServerConfig {
public:
};

class CGameConfiguration : public IGameConfiguration {
public:
    virtual void AppSystemSlot() override {}

    virtual ~CGameConfiguration() {
        void* pData = m_pConfigData;
        if (pData) {
            ServerCleanup_bdfac0(pData);
            ServerCleanup_bdfb80(pData);
        }
        m_pConfigData = nullptr;
    }
    CServerPurgedVectorRaw11 m_vecEntries; // +0x10
    uint64_t m_nReserved28;                // +0x28
    uint64_t m_nReserved30;                // +0x30
    void* m_pConfigData;                   // +0x38
};
static_assert(offsetof(CGameConfiguration, m_vecEntries) == 0x10, "m_vecEntries");
static_assert(offsetof(CGameConfiguration, m_pConfigData) == 0x38, "m_pConfigData");
extern CGameConfiguration g_GameConfiguration_11ef240; // src: RTTI .?AVCGameConfiguration@@

// src: RTTI .?AVCGameConfiguration@@
void __cdecl AtexitDestroyGameConfiguration11() {
    g_GameConfiguration_11ef240.~CGameConfiguration();
}

// ---- 4. server.dll:0xc3ccd0 (219 B): CUtlLinkedList<Elem16, uint16_t> + CThreadMutex ----
struct CLinkedElem16_11 {
    uint64_t m_data;     // +0x00
    uint16_t m_Previous; // +0x08
    uint16_t m_Next;     // +0x0a
    uint32_t m_nFlags;   // +0x0c
};
static_assert(sizeof(CLinkedElem16_11) == 0x10, "CLinkedElem16_11 size");

struct CUtlLinkedListU16_11 {
    CServerUtlMemoryRaw11 m_Memory; // +0x00
    uint16_t m_Head;                // +0x10
    uint16_t m_Tail;                // +0x12
    uint16_t m_FirstFree;           // +0x14
    uint16_t m_ElementCount;        // +0x16
    uint16_t m_TotalElements;       // +0x18
    uint16_t m_LastAlloc;           // +0x1a

    void RemoveAll() {
        static const uint16_t kInvalid = 0xffff;
        if (m_LastAlloc == kInvalid) {
            return;
        }
        uint16_t i = m_Head;
        while (i != kInvalid) {
            CLinkedElem16_11* e = &static_cast<CLinkedElem16_11*>(m_Memory.m_pMemory)[i];
            uint16_t next = e->m_Next;
            e->m_Previous = i;
            e->m_Next = (next != kInvalid) ? next : m_FirstFree;
            i = next;
        }
        if (m_Head != kInvalid) {
            m_FirstFree = m_Head;
        }
        m_Head = kInvalid;
        m_Tail = kInvalid;
        m_ElementCount = 0;
    }

    ~CUtlLinkedListU16_11() {
        RemoveAll();
    }
};
static_assert(offsetof(CUtlLinkedListU16_11, m_Head) == 0x10, "m_Head");
static_assert(offsetof(CUtlLinkedListU16_11, m_LastAlloc) == 0x1a, "m_LastAlloc");

struct CGuardedLinkedListU16_11 {
    CThreadMutex m_Mutex;         // +0x00
    CUtlLinkedListU16_11 m_List;  // +0x38
};
static_assert(offsetof(CGuardedLinkedListU16_11, m_List) == 0x38, "m_List");
extern CGuardedLinkedListU16_11 g_GuardedLinkedList_11f1c38; // src: guess - server.dll:0x11f1c38

// src: guess - atexit destructor for mutex-guarded uint16 CUtlLinkedList
void __cdecl AtexitDestroyGuardedLinkedList11_11f1c38() {
    g_GuardedLinkedList_11f1c38.~CGuardedLinkedListU16_11();
}

// ---- 5. server.dll:0xc3dc70 (223 B): CUtlVector[8] + linked block pool ----
struct CPoolBlock11 {
    CPoolBlock11* m_pNext;
};

struct CBlockPool11 {
    CPoolBlock11* m_pHead; // +0x00
    int32_t m_nCount;      // +0x08
    int32_t m_nPad;        // +0x0c

    ~CBlockPool11() {
        ServerCleanup_414e90(this);
        CPoolBlock11* cur = m_pHead;
        if (cur) {
            do {
                CPoolBlock11* next = cur->m_pNext;
                g_pMemAlloc->Free(cur);
                cur = next;
            } while (cur);
        }
        m_pHead = nullptr;
        m_nCount = 0;
    }
};

struct CVectorArrayAndPool11 {
    CServerPurgedVectorRaw11 m_vecs[8]; // +0x00..+0xc0
    CBlockPool11 m_pool;                // +0xc0..+0xd0
};
static_assert(offsetof(CVectorArrayAndPool11, m_pool) == 0xc0, "m_pool");
extern CVectorArrayAndPool11 g_VectorPool_12799f0; // src: guess - server.dll:0x12799f0

// src: guess - atexit destructor for 8 CUtlVectors and linked block pool
void __cdecl AtexitDestroyVectorPool11_12799f0() {
    g_VectorPool_12799f0.~CVectorArrayAndPool11();
}

// ---- 6. server.dll:0xc47620 (151 B): CUtlHashtable (12-byte bucket entries) ----
struct CHashBucket12_11 {
    int32_t m_nHashCode; // +0x00 (< 0 means unused, 0x80000000 tombstone/free)
    uint32_t m_nKey;     // +0x04
    uint32_t m_nValue;   // +0x08
};
static_assert(sizeof(CHashBucket12_11) == 0x0c, "CHashBucket12_11 size");

struct CUtlHashTable11 {
    CServerUtlMemoryRaw11 m_Memory; // +0x00
    int32_t m_nUsed;                // +0x10
    int32_t m_nPad;                 // +0x14

    void RemoveAll() {
        if (m_nUsed == 0) {
            return;
        }
        int32_t remaining = m_nUsed;
        CHashBucket12_11* p = static_cast<CHashBucket12_11*>(m_Memory.m_pMemory);
        for (int32_t i = m_Memory.m_nAllocationCount - 1; i >= 0; --i) {
            if (p[i].m_nHashCode >= 0) {
                p[i].m_nHashCode = static_cast<int32_t>(0x80000000u);
                if (--remaining == 0) {
                    break;
                }
            }
        }
        m_nUsed = 0;
    }

    ~CUtlHashTable11() {
        RemoveAll();
    }
};
static_assert(offsetof(CUtlHashTable11, m_nUsed) == 0x10, "m_nUsed");
extern CUtlHashTable11 g_HashTable_11faf58; // src: guess - server.dll:0x11faf58

// src: guess - atexit destructor for 12-byte-bucket CUtlHashtable
void __cdecl AtexitDestroyHashTable11_11faf58() {
    g_HashTable_11faf58.~CUtlHashTable11();
}

// ---- 7. server.dll:0xc3fa00 (259 B): string + 2 CUtlVectors ----
struct CServerUtlString11 {
    char* m_pString;
    ~CServerUtlString11() {
        if (m_pString) {
            ServerCleanup_bdd1b0(this);
        }
    }
};

struct CStringAndTwoVecs11 {
    CServerUtlString11 m_str;         // +0x00
    uint64_t m_nField08;              // +0x08
    CServerPurgedVectorRaw11 m_vecA;  // +0x10
    CServerPurgedVectorRaw11 m_vecB;  // +0x28
};
static_assert(offsetof(CStringAndTwoVecs11, m_vecA) == 0x10, "m_vecA");
static_assert(offsetof(CStringAndTwoVecs11, m_vecB) == 0x28, "m_vecB");
extern CStringAndTwoVecs11 g_StringTwoVecs_11f69d8; // src: guess - server.dll:0x11f69d8

// src: guess - atexit destructor for string + 2 CUtlVectors
void __cdecl AtexitDestroyStringTwoVecs11_11f69d8() {
    g_StringTwoVecs_11f69d8.~CStringAndTwoVecs11();
}

// ---- 8. server.dll:0xc3c200 (188 B): CServerCrashSentinel ----
struct CMsgSentinelUnknownFields11 {
    void* m_pFields;
    void* m_pArena;

    ~CMsgSentinelUnknownFields11() {
        if (m_pFields != nullptr) {
            ServerCleanup_ad3390(this);
        }
    }

    static void operator delete(void* p, size_t nBytes) {
        ServerDelete_b7f090(p, nBytes);
    }
};

struct CMsgSentinelMetadata11 {
    uintptr_t m_ptr;
    ~CMsgSentinelMetadata11() {
        if (m_ptr & 1) {
            CMsgSentinelUnknownFields11* pContainer =
                reinterpret_cast<CMsgSentinelUnknownFields11*>(m_ptr & ~static_cast<uintptr_t>(1));
            if (pContainer->m_pArena == nullptr) {
                delete pContainer;
            }
        }
    }
};

class IMessageLite11 {
public:
    virtual ~IMessageLite11() {}
};

class CMsgServerCrashSentinelFile;
extern CMsgServerCrashSentinelFile _CMsgServerCrashSentinelFile_default_instance_12653a0; // src: guess - protobuf default instance

class CMsgServerCrashSentinelFile : public IMessageLite11 {
public:
    virtual ~CMsgServerCrashSentinelFile() {
        if (this != &_CMsgServerCrashSentinelFile_default_instance_12653a0) {
            if (m_pSubMsg) {
                delete m_pSubMsg;
            }
        }
        m_metadata.~CMsgSentinelMetadata11();
        m_metadata.m_ptr = 0;
    }
    CMsgSentinelMetadata11 m_metadata; // +0x08
    uint64_t m_nHasBits;               // +0x10
    IMessageLite11* m_pSubMsg;         // +0x18
};

class CServerCrashSentinel {
public:
    virtual ~CServerCrashSentinel() {}
    CServerUtlString11 m_str;         // +0x08
    CMsgServerCrashSentinelFile m_msg;// +0x10
};
static_assert(offsetof(CServerCrashSentinel, m_msg) == 0x10, "m_msg");
extern CServerCrashSentinel g_ServerCrashSentinel_11eff50; // src: RTTI .?AVCServerCrashSentinel@@

// src: RTTI .?AVCServerCrashSentinel@@
void __cdecl AtexitDestroyServerCrashSentinel11() {
    g_ServerCrashSentinel_11eff50.~CServerCrashSentinel();
}
