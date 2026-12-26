// src: atexit destructors (batch 11) in client.dll (tier1 domain >= 0xb0fe80);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

// ---- Shared raw tier1 container helpers ----
struct CClientPurgedVectorRaw11 {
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

    ~CClientPurgedVectorRaw11() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};
static_assert(sizeof(CClientPurgedVectorRaw11) == 0x18, "CClientPurgedVectorRaw11 size");

struct CClientUtlMemoryRaw11 {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    ~CClientUtlMemoryRaw11() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};
static_assert(sizeof(CClientUtlMemoryRaw11) == 0x10, "CClientUtlMemoryRaw11 size");

// ---- Shared tier0/client helpers ----
class CThreadMutex {
public:
    __declspec(dllimport) ~CThreadMutex();
    uint8_t m_opaque[0x38];
};
static_assert(sizeof(CThreadMutex) == 0x38, "CThreadMutex size");

void ClientCleanup_bfc840(void* pObj); // src: client.dll:0xbfc840
void ClientCleanup_bfc900(void* pObj); // src: client.dll:0xbfc900
void ClientCleanup_2d81c0(void* pObj); // src: client.dll:0x2d81c0
void ClientCleanup_af4d00(void* pObj); // src: client.dll:0xaf4d00
void ClientCleanup_bfadb0(void* pObj); // src: client.dll:0xbfadb0
void ClientCleanup_bf97a0(void* pObj); // src: client.dll:0xbf97a0

// ---- 1. client.dll:0xc72670 (53 B): short-capacity heap buffer (fixed layout) ----
struct CClientShortCapHolder11 {
    uint16_t m_nLen;      // +0x00
    uint16_t m_nCapacity; // +0x02
    uint32_t m_nFlags;    // +0x04
    void* m_pData;        // +0x08

    ~CClientShortCapHolder11() {
        if (m_nCapacity > 1) {
            g_pMemAlloc->Free(m_pData);
        }
        m_pData = nullptr;
    }
};
static_assert(offsetof(CClientShortCapHolder11, m_nCapacity) == 0x02, "m_nCapacity offset");
static_assert(offsetof(CClientShortCapHolder11, m_pData) == 0x08, "m_pData offset");
extern CClientShortCapHolder11 g_ClientShortCapBuf_11499c8; // src: guess - client.dll:0x11499c8

// src: guess - atexit destructor for client short-capacity buffer
void __cdecl AtexitDestroyClientShortCapBuf11() {
    g_ClientShortCapBuf_11499c8.~CClientShortCapHolder11();
}

// ---- 2. client.dll:0xc80a60 (151 B): CPerfVisualBenchmark (fixed layout) ----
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

class CPerfVisualBenchmark : public CAutoGameSystem {
public:
    virtual ~CPerfVisualBenchmark() {}
    uint64_t m_nState10;             // +0x10
    CClientPurgedVectorRaw11 m_vec;  // +0x18
};
static_assert(offsetof(CPerfVisualBenchmark, m_vec) == 0x18, "m_vec offset");
extern CPerfVisualBenchmark g_PerfVisualBenchmark_10bed20; // src: RTTI .?AVCPerfVisualBenchmark@@

// src: RTTI .?AVCPerfVisualBenchmark@@
void __cdecl AtexitDestroyPerfVisualBenchmark11() {
    g_PerfVisualBenchmark_10bed20.~CPerfVisualBenchmark();
}

// ---- 3. client.dll:0xc804e0 (158 B): CMoveHelperClient (fixed layout) ----
extern void* g_pClientSystemOwner_118ea80; // src: guess - client.dll:0x118ea80

class IMoveHelper {
public:
    virtual ~IMoveHelper() {}
};

class CMoveHelperClient : public IMoveHelper {
public:
    virtual ~CMoveHelperClient() {
        g_pClientSystemOwner_118ea80 = nullptr;
    }
    CClientPurgedVectorRaw11 m_vec; // +0x08
};
static_assert(offsetof(CMoveHelperClient, m_vec) == 0x08, "m_vec offset");
extern CMoveHelperClient g_MoveHelperClient_10beba0; // src: RTTI .?AVCMoveHelperClient@@

// src: RTTI .?AVCMoveHelperClient@@
void __cdecl AtexitDestroyMoveHelperClient11() {
    g_MoveHelperClient_10beba0.~CMoveHelperClient();
}

// ---- 4. client.dll:0xc775f0 (186 B): CGameConfiguration ----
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
            ClientCleanup_bfc840(pData);
            ClientCleanup_bfc900(pData);
        }
        m_pConfigData = nullptr;
    }
    CClientPurgedVectorRaw11 m_vecEntries; // +0x10
    uint64_t m_nReserved28;                // +0x28
    uint64_t m_nReserved30;                // +0x30
    void* m_pConfigData;                   // +0x38
};
static_assert(offsetof(CGameConfiguration, m_vecEntries) == 0x10, "m_vecEntries");
static_assert(offsetof(CGameConfiguration, m_pConfigData) == 0x38, "m_pConfigData");
extern CGameConfiguration g_GameConfiguration_10aee10; // src: RTTI .?AVCGameConfiguration@@

// src: RTTI .?AVCGameConfiguration@@
void __cdecl AtexitDestroyClientGameConfiguration11() {
    g_GameConfiguration_10aee10.~CGameConfiguration();
}

// ---- 5. client.dll:0xc72740 (219 B): CUtlLinkedList<Elem16, uint16_t> + CThreadMutex ----
struct CLinkedElem16_11 {
    uint64_t m_data;     // +0x00
    uint16_t m_Previous; // +0x08
    uint16_t m_Next;     // +0x0a
    uint32_t m_nFlags;   // +0x0c
};
static_assert(sizeof(CLinkedElem16_11) == 0x10, "CLinkedElem16_11 size");

struct CUtlLinkedListU16_11 {
    CClientUtlMemoryRaw11 m_Memory; // +0x00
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

struct CGuardedLinkedListU16_11 {
    CThreadMutex m_Mutex;         // +0x00
    CUtlLinkedListU16_11 m_List;  // +0x38
};
static_assert(offsetof(CGuardedLinkedListU16_11, m_List) == 0x38, "m_List");
extern CGuardedLinkedListU16_11 g_ClientGuardedLinkedList_10a9b98; // src: guess - client.dll:0x10a9b98

// src: guess - atexit destructor for client mutex-guarded uint16 CUtlLinkedList
void __cdecl AtexitDestroyClientGuardedLinkedList11() {
    g_ClientGuardedLinkedList_10a9b98.~CGuardedLinkedListU16_11();
}

// ---- 6. client.dll:0xc73930 (223 B): CUtlVector[8] + linked block pool ----
struct CPoolBlock11 {
    CPoolBlock11* m_pNext;
};

struct CBlockPool11 {
    CPoolBlock11* m_pHead; // +0x00
    int32_t m_nCount;      // +0x08
    int32_t m_nPad;        // +0x0c

    ~CBlockPool11() {
        ClientCleanup_2d81c0(this);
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
    CClientPurgedVectorRaw11 m_vecs[8]; // +0x00..+0xc0
    CBlockPool11 m_pool;                // +0xc0..+0xd0
};
extern CVectorArrayAndPool11 g_ClientVectorPool_1150720; // src: guess - client.dll:0x1150720

// src: guess - atexit destructor for client 8 CUtlVectors and linked block pool
void __cdecl AtexitDestroyClientVectorPool11() {
    g_ClientVectorPool_1150720.~CVectorArrayAndPool11();
}

// ---- 7. client.dll:0xc786c0 (151 B): CUtlHashtable (12-byte bucket entries) ----
struct CHashBucket12_11 {
    int32_t m_nHashCode;
    uint32_t m_nKey;
    uint32_t m_nValue;
};
static_assert(sizeof(CHashBucket12_11) == 0x0c, "CHashBucket12_11 size");

struct CUtlHashTable11 {
    CClientUtlMemoryRaw11 m_Memory; // +0x00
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
extern CUtlHashTable11 g_ClientHashTable_10b2d00; // src: guess - client.dll:0x10b2d00

// src: guess - atexit destructor for client 12-byte-bucket CUtlHashtable
void __cdecl AtexitDestroyClientHashTable11() {
    g_ClientHashTable_10b2d00.~CUtlHashTable11();
}

// ---- 8. client.dll:0xc78a30 (259 B): string + 2 CUtlVectors ----
struct CClientUtlString11 {
    char* m_pString;
    ~CClientUtlString11() {
        if (m_pString) {
            ClientCleanup_af4d00(this);
        }
    }
};

struct CStringAndTwoVecs11 {
    CClientUtlString11 m_str;         // +0x00
    uint64_t m_nField08;              // +0x08
    CClientPurgedVectorRaw11 m_vecA;  // +0x10
    CClientPurgedVectorRaw11 m_vecB;  // +0x28
};
extern CStringAndTwoVecs11 g_ClientStringTwoVecs_10b2ee0; // src: guess - client.dll:0x10b2ee0

// src: guess - atexit destructor for client string + 2 CUtlVectors
void __cdecl AtexitDestroyClientStringTwoVecs11() {
    g_ClientStringTwoVecs_10b2ee0.~CStringAndTwoVecs11();
}

// ---- 9. client.dll:0xc7d520 (188 B): CUtlLinkedList<Elem16, int32_t> ----
struct CLinkedElemI32_11 {
    uint64_t m_data;    // +0x00
    int32_t m_Previous; // +0x08
    int32_t m_Next;     // +0x0c
};
static_assert(sizeof(CLinkedElemI32_11) == 0x10, "CLinkedElemI32_11 size");

struct CUtlLinkedListI32_11 {
    CClientUtlMemoryRaw11 m_Memory; // +0x00
    int32_t m_Head;                 // +0x10
    int32_t m_Tail;                 // +0x14
    int32_t m_FirstFree;            // +0x18
    int32_t m_ElementCount;         // +0x1c
    int32_t m_TotalElements;        // +0x20
    int32_t m_LastAlloc;            // +0x24

    void RemoveAll() {
        static const int32_t kInvalid = -1;
        if (m_LastAlloc == kInvalid) {
            return;
        }
        int32_t i = m_Head;
        while (i != kInvalid) {
            CLinkedElemI32_11* e = &static_cast<CLinkedElemI32_11*>(m_Memory.m_pMemory)[i];
            int32_t next = e->m_Next;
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

    ~CUtlLinkedListI32_11() {
        RemoveAll();
    }
};
static_assert(offsetof(CUtlLinkedListI32_11, m_LastAlloc) == 0x24, "m_LastAlloc");
extern CUtlLinkedListI32_11 g_ClientLinkedListI32_10b9958; // src: guess - client.dll:0x10b9958

// src: guess - atexit destructor for client int32 CUtlLinkedList
void __cdecl AtexitDestroyClientLinkedListI32_11() {
    g_ClientLinkedListI32_10b9958.~CUtlLinkedListI32_11();
}

// ---- 10. client.dll:0xc7d230 (188 B): CConCommandMemberAccessor<C_Peer2PeerGenericMessages> ----
class C_Peer2PeerGenericMessages;

class ConCommandBase {
public:
    virtual void Slot0() = 0;
    uint8_t m_baseFields[0x58]; // +0x08..+0x60
};

class ConCommand : public ConCommandBase {
public:
};

class ICommandCallback {
public:
    virtual void InvokeCallback() = 0;
};

class ICommandCompletionCallback {
public:
    virtual void InvokeCompletion() = 0;
};

template <typename T>
class CConCommandMemberAccessor : public ConCommand, public ICommandCallback, public ICommandCompletionCallback {
public:
    virtual void Slot0() override {}
    virtual void InvokeCallback() override {}
    virtual void InvokeCompletion() override {}

    ~CConCommandMemberAccessor() {
        ClientCleanup_bfadb0(this);
        ClientCleanup_bf97a0(this);
    }

    uint64_t m_nField70;
    uint64_t m_nField78;
    uint64_t m_nField80;
};
static_assert(sizeof(CConCommandMemberAccessor<C_Peer2PeerGenericMessages>) == 0x88, "CConCommandMemberAccessor size");

struct CPeer2PeerCmdHolder11 {
    CConCommandMemberAccessor<C_Peer2PeerGenericMessages> m_cmd; // +0x00
    CClientPurgedVectorRaw11 m_vecArgs;                          // +0x88
};
static_assert(offsetof(CPeer2PeerCmdHolder11, m_vecArgs) == 0x88, "m_vecArgs");
extern CPeer2PeerCmdHolder11 g_Peer2PeerCmd_1167f70; // src: RTTI .?AV?$CConCommandMemberAccessor@VC_Peer2PeerGenericMessages@@@@

// src: RTTI .?AV?$CConCommandMemberAccessor@VC_Peer2PeerGenericMessages@@@@
void __cdecl AtexitDestroyPeer2PeerCmd11() {
    g_Peer2PeerCmd_1167f70.~CPeer2PeerCmdHolder11();
}
