// src: atexit destructors (batch 12) in server.dll (tier1 domain >= 0xb0fe80);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

// ---- Shared raw tier1 container helpers ----
struct CServerUtlMemoryRaw12 {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CServerUtlMemoryRaw12() {
        Purge();
    }
};
static_assert(sizeof(CServerUtlMemoryRaw12) == 0x10, "CServerUtlMemoryRaw12 size");

struct CServerPurgedVectorRaw12 {
    int32_t m_Size;                 // +0x00
    int32_t m_Align04;              // +0x04
    CServerUtlMemoryRaw12 m_Memory; // +0x08

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~CServerPurgedVectorRaw12() {
        Purge();
    }
};
static_assert(sizeof(CServerPurgedVectorRaw12) == 0x18, "CServerPurgedVectorRaw12 size");

// ---- Shared server helpers ----
void ServerCleanup_bdd1b0(void* pObj); // src: server.dll:0xbdd1b0
void ServerCleanup_ad3390(void* pObj); // src: server.dll:0xad3390
void ServerDelete_b7f090(void* pMem, size_t nBytes); // src: server.dll:0xb7f090
void ServerCleanup_414e90(void* pObj); // src: server.dll:0x414e90

// ---- 1. server.dll:0xc3c200 (188 B): CServerCrashSentinel static dtor ----
namespace google {
namespace protobuf {
class MessageLite {
public:
    virtual ~MessageLite() {}
};
} // namespace protobuf
} // namespace google

struct CServerCrashString12 {
    char* m_pData; // +0x00

    ~CServerCrashString12() {
        if (m_pData) {
            ServerCleanup_bdd1b0(this);
        }
    }
};

struct CServerUnknownFieldSet12 {
    void* m_pFields; // +0x00
    void* m_pArena;  // +0x08

    ~CServerUnknownFieldSet12() {
        if (m_pFields) {
            ServerCleanup_ad3390(this);
        }
    }

    static void operator delete(void* pMem, size_t nBytes) {
        ServerDelete_b7f090(pMem, nBytes);
    }
};
static_assert(sizeof(CServerUnknownFieldSet12) == 0x10, "CServerUnknownFieldSet12 size");

struct CServerInternalMetadata12 {
    uintptr_t m_ptr; // +0x00

    bool have_unknown_fields() const { return (m_ptr & 1) != 0; }
    CServerUnknownFieldSet12* container() const {
        return reinterpret_cast<CServerUnknownFieldSet12*>(m_ptr & ~uintptr_t(1));
    }

    void DoClear() {
        if (container()->m_pArena == nullptr) {
            CServerUnknownFieldSet12* pContainer = container();
            delete pContainer;
        }
    }

    ~CServerInternalMetadata12() {
        if (have_unknown_fields()) {
            DoClear();
        }
    }
};

class CMsgServerCrashSentinelFile;
extern CMsgServerCrashSentinelFile _CMsgServerCrashSentinelFile_default_instance_;

class CMsgServerCrashSentinelFile : public google::protobuf::MessageLite {
public:
    virtual ~CMsgServerCrashSentinelFile() {
        if (this != &_CMsgServerCrashSentinelFile_default_instance_ && m_pSubMessage) {
            delete m_pSubMessage;
        }
        m_InternalMetadata.~CServerInternalMetadata12();
        m_InternalMetadata.m_ptr = 0;
    }

    CServerInternalMetadata12 m_InternalMetadata; // +0x08
    uint64_t m_nHasBits;                          // +0x10
    google::protobuf::MessageLite* m_pSubMessage; // +0x18
};
static_assert(sizeof(CMsgServerCrashSentinelFile) == 0x20, "CMsgServerCrashSentinelFile size");

class CServerCrashSentinel {
public:
    virtual ~CServerCrashSentinel() {}

    CServerCrashString12 m_strPath;      // +0x08
    CMsgServerCrashSentinelFile m_msg;   // +0x10
};
static_assert(sizeof(CServerCrashSentinel) == 0x30, "CServerCrashSentinel size");

extern CServerCrashSentinel g_ServerCrashSentinel;

// src: guess - atexit destructor for CServerCrashSentinel (server.dll:0xc3c200)
void __cdecl AteExit_ServerCrashSentinel_11eff50() {
    g_ServerCrashSentinel.~CServerCrashSentinel();
}

// ---- 2. server.dll:0xc3dc70 (223 B): 8-vector array + linked block pool dtor ----
struct CServerPoolNode12 {
    CServerPoolNode12* m_pNext; // +0x00
};

struct CServerVectorArrayAndPool12 {
    CServerPurgedVectorRaw12 m_Vecs[8]; // +0x00
    CServerPoolNode12* m_pHead;         // +0xc0
    int32_t m_nCount;                   // +0xc8
    int32_t m_nPad;                     // +0xcc

    ~CServerVectorArrayAndPool12() {
        ServerCleanup_414e90(&m_pHead);
        CServerPoolNode12* pNode = m_pHead;
        if (pNode) {
            CServerPoolNode12* pCur;
            do {
                pCur = pNode;
                pNode = pNode->m_pNext;
                g_pMemAlloc->Free(pCur);
            } while (pNode);
            m_pHead = nullptr;
            m_nCount = 0;
        }
    }
};
static_assert(sizeof(CServerVectorArrayAndPool12) == 0xd0, "CServerVectorArrayAndPool12 size");

extern CServerVectorArrayAndPool12 g_ServerVectorArrayAndPool_12799f0;

// src: guess - atexit destructor for 8-element CUtlVector array and block pool (server.dll:0xc3dc70)
void __cdecl AteExit_VectorArrayAndPool_12799f0() {
    g_ServerVectorArrayAndPool_12799f0.~CServerVectorArrayAndPool12();
}

// ---- 3. server.dll:0xc455c0 (247 B, twin client.dll:0xc81ff0): IGameSystem + 2 CUtlVector dtor ----
struct CServerPurgedVectorFlat12 {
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

    ~CServerPurgedVectorFlat12() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};
static_assert(sizeof(CServerPurgedVectorFlat12) == 0x18, "CServerPurgedVectorFlat12 size");

class IGameSystem {
public:
    virtual ~IGameSystem() {}
    uint64_t m_IfaceData; // +0x08
};

class CServerTwoVecHolder12 : public IGameSystem {
public:
    uint8_t m_Header[0x08];            // +0x10
    CServerPurgedVectorFlat12 m_Vec0;  // +0x18
    CServerPurgedVectorFlat12 m_Vec1;  // +0x30
};
static_assert(sizeof(CServerTwoVecHolder12) == 0x48, "CServerTwoVecHolder12 size");

extern CServerTwoVecHolder12 g_ServerTwoVecHolder_11fa6a8;

// src: guess - atexit destructor for IGameSystem-derived two-vector object (server.dll:0xc455c0)
void __cdecl AteExit_TwoVecHolder_11fa6a8() {
    g_ServerTwoVecHolder_11fa6a8.~CServerTwoVecHolder12();
}

// ---- 4. server.dll:0xc457d0 (62 B, twin client.dll:0xc82100): CTakeDamageInfo dtor ----
class CServerReleaseManager12 {
public:
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual void Slot3() {}
    virtual void Slot4() {}
    virtual void Slot5() {}
    virtual void Slot6() {}
    virtual void Slot7() {}
    virtual void Slot8() {}
    virtual void Slot9() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void ReleaseHandle(void* pHandle) = 0; // +0x88
};

extern CServerReleaseManager12* g_pServerReleaseMgr12;

class CTakeDamageInfo {
public:
    virtual ~CTakeDamageInfo() {
        if (m_pHandle) {
            g_pServerReleaseMgr12->ReleaseHandle(m_pHandle);
            m_pHandle = nullptr;
        }
    }

    uint8_t m_Fields[0x88]; // +0x08
    void* m_pHandle;        // +0x90
};
static_assert(sizeof(CTakeDamageInfo) == 0x98, "CTakeDamageInfo size");

extern CTakeDamageInfo g_TakeDamageInfo_11fa880;

// src: RTTI - atexit destructor for CTakeDamageInfo (server.dll:0xc457d0)
void __cdecl AteExit_CTakeDamageInfo_11fa880() {
    g_TakeDamageInfo_11fa880.~CTakeDamageInfo();
}

// ---- 5. server.dll:0xc45f50 (80 B, twin client.dll:0xc85450): 20-element optional-free array dtor ----
struct CServerOptFreeEntry12 {
    void* m_pData;        // +0x00
    int32_t m_nCount;     // +0x08
    int32_t m_nCapacity;  // +0x0c
    int32_t m_nFlags;     // +0x10
    uint8_t m_bAllocated; // +0x14
    uint8_t m_bFlag15;    // +0x15
    uint8_t m_bFlag16;    // +0x16
    uint8_t m_bFlag17;    // +0x17

    ~CServerOptFreeEntry12() {
        if (m_bAllocated) {
            g_pMemAlloc->Free(m_pData);
        }
    }
};
static_assert(sizeof(CServerOptFreeEntry12) == 0x18, "CServerOptFreeEntry12 size");

struct CServerOptFreeArray12 {
    CServerOptFreeEntry12 m_Entries[20]; // +0x00
};

extern CServerOptFreeArray12 g_ServerOptFreeArray_11fab10;

// src: guess - atexit destructor for 20-element optional-free buffer array (server.dll:0xc45f50)
void __cdecl AteExit_OptFreeArray_11fab10() {
    g_ServerOptFreeArray_11fab10.~CServerOptFreeArray12();
}

// ---- 6. server.dll:0xc3d140 (87 B, twin client.dll:0xc78660): CAmmoDef dtor ----
struct CServerTableEntry12 {
    void* m_pData;        // +0x00
    uint8_t m_Rest[0x40]; // +0x08
};
static_assert(sizeof(CServerTableEntry12) == 0x48, "CServerTableEntry12 size");

class CAmmoDef {
public:
    virtual ~CAmmoDef() {
        for (int i = 0; i < 31; ++i) {
            g_pMemAlloc->Free(m_Entries[i].m_pData);
        }
    }

    int64_t m_Header08;                // +0x08
    int64_t m_Header10;                // +0x10
    int64_t m_Header18;                // +0x18
    int64_t m_Header20;                // +0x20
    int64_t m_Header28;                // +0x28
    int64_t m_Header30;                // +0x30
    int64_t m_Header38;                // +0x38
    int64_t m_Header40;                // +0x40
    int64_t m_Header48;                // +0x48
    int64_t m_Header50;                // +0x50
    CServerTableEntry12 m_Entries[31]; // +0x58
};
static_assert(sizeof(CAmmoDef) == 0x910, "CAmmoDef size");

extern CAmmoDef g_AmmoDef_11f2680;

// src: RTTI - atexit destructor for CAmmoDef (server.dll:0xc3d140)
void __cdecl AteExit_CAmmoDef_11f2680() {
    g_AmmoDef_11f2680.~CAmmoDef();
}

// ---- 7. server.dll:0xc47ad0 (51 B): inline-or-heap object holder dtor ----
class IServerInlineableObj12 {
public:
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual void Slot3() {}
    virtual void Release(bool bDelete) = 0; // +0x20
};

struct CServerInlineableHolder12 {
    uint8_t m_InlineStorage[0x38];  // +0x00
    IServerInlineableObj12* m_pObj; // +0x38

    ~CServerInlineableHolder12() {
        if (m_pObj) {
            m_pObj->Release(m_pObj != reinterpret_cast<IServerInlineableObj12*>(m_InlineStorage));
            m_pObj = nullptr;
        }
    }
};
static_assert(sizeof(CServerInlineableHolder12) == 0x40, "CServerInlineableHolder12 size");

extern CServerInlineableHolder12 g_ServerInlineableHolder_1297250;

// src: guess - atexit destructor releasing inline-or-heap object via vslot 0x20 (server.dll:0xc47ad0)
void __cdecl AteExit_InlineableHolder_1297250() {
    g_ServerInlineableHolder_1297250.~CServerInlineableHolder12();
}

// ---- 8. server.dll:0xc43440 (94 B): two-step cleanup + CUtlMemory purge dtor ----
void ServerCleanup_868370(void* pObj); // src: server.dll:0x868370
void ServerCleanup_868e20(void* pObj); // src: server.dll:0x868e20

struct CServerTwoStepMem12 {
    uint64_t m_Header;              // +0x00
    CServerUtlMemoryRaw12 m_Memory; // +0x08

    ~CServerTwoStepMem12() {
        ServerCleanup_868370(this);
        ServerCleanup_868e20(this);
    }
};
static_assert(sizeof(CServerTwoStepMem12) == 0x18, "CServerTwoStepMem12 size");

extern CServerTwoStepMem12 g_ServerTwoStepMem_11f8d38;

// src: guess - atexit destructor with two cleanup calls and CUtlMemory purge (server.dll:0xc43440)
void __cdecl AteExit_TwoStepMem_11f8d38() {
    g_ServerTwoStepMem_11f8d38.~CServerTwoStepMem12();
}

// ---- 9. server.dll:0xc43760 (160 B): CHLTVDirector dtor ----
void ServerCleanup_2d8e00(void* pObj); // src: server.dll:0x2d8e00

class CServerSysRegistry12 {
public:
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual void Slot3() {}
    virtual void Slot4() {}
    virtual void Unregister(void* pSys) = 0; // +0x28
};

extern CServerSysRegistry12* g_pServerSysRegistry_12b3870;

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class CGameEventListener : public IGameEventListener2 {
public:
    virtual ~CGameEventListener() {
        if (m_bRegistered) {
            if (g_pServerSysRegistry_12b3870) {
                g_pServerSysRegistry_12b3870->Unregister(this);
            }
            m_bRegistered = false;
        }
    }

    bool m_bRegistered; // +0x08
};

class IHLTVDirector {
public:
    virtual ~IHLTVDirector() {}
};

struct CServerSysSubObj12 {
    void* m_pOwner;

    ~CServerSysSubObj12() {
        ServerCleanup_2d8e00(this);
    }
};

class CHLTVDirector : public CGameEventListener, public IGameSystem, public IHLTVDirector {
public:
    virtual ~CHLTVDirector() {}

    uint8_t m_Body[0x360];       // +0x28
    CServerSysSubObj12 m_SubObj; // +0x388
};
static_assert(offsetof(CHLTVDirector, m_SubObj) == 0x388, "CHLTVDirector::m_SubObj offset");

extern CHLTVDirector g_HLTVDirector_11f8f50;

// src: RTTI - atexit destructor for CHLTVDirector (server.dll:0xc43760)
void __cdecl AteExit_CHLTVDirector_11f8f50() {
    g_HLTVDirector_11f8f50.~CHLTVDirector();
}
