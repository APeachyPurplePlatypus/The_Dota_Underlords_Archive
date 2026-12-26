// src: atexit destructors (batch 13) in server.dll (tier1 domain >= 0xb0fe80);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

// ---- Shared raw tier1 container helpers ----
struct CServerUtlMemoryRaw13 {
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

    ~CServerUtlMemoryRaw13() {
        Purge();
    }
};
static_assert(sizeof(CServerUtlMemoryRaw13) == 0x10, "CServerUtlMemoryRaw13 size");

struct CServerPurgedVectorFlat13 {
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

    ~CServerPurgedVectorFlat13() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};
static_assert(sizeof(CServerPurgedVectorFlat13) == 0x18, "CServerPurgedVectorFlat13 size");

// ---- Shared server helpers ----
void ServerCleanup_bdd1b0(void* pObj); // src: server.dll:0xbdd1b0
void ServerCleanup_3c0dd0(void* pObj); // src: server.dll:0x3c0dd0
void ServerCleanup_1f0280(void* pObj); // src: server.dll:0x1f0280

// ---- 1. server.dll:0xc3be10 (247 B): IGameSystem + 2 CUtlVector dtor ----
class IGameSystem {
public:
    virtual ~IGameSystem() {}
    uint64_t m_IfaceData; // +0x08
};

class CServerTwoVecHolder13 : public IGameSystem {
public:
    uint8_t m_Header[0x08];            // +0x10
    CServerPurgedVectorFlat13 m_Vec0;  // +0x18
    CServerPurgedVectorFlat13 m_Vec1;  // +0x30
};
static_assert(sizeof(CServerTwoVecHolder13) == 0x48, "CServerTwoVecHolder13 size");

extern CServerTwoVecHolder13 g_ServerTwoVecHolder_11f0cd0;

// src: guess - atexit destructor for IGameSystem-derived two-vector object (server.dll:0xc3be10)
void __cdecl AteExit_TwoVecHolder_11f0cd0() {
    g_ServerTwoVecHolder_11f0cd0.~CServerTwoVecHolder13();
}

// ---- 2. server.dll:0xc4a0d0 (57 B, twin client.dll:0xc881c0, host.dll:0x2cc7b0): 2 CUtlString dtor ----
struct CServerUtlString13 {
    char* m_pData; // +0x00

    ~CServerUtlString13() {
        if (m_pData) {
            ServerCleanup_bdd1b0(this);
        }
    }
};

struct CServerTwoUtlStrings13 {
    CServerUtlString13 m_Str0; // +0x00
    CServerUtlString13 m_Str1; // +0x08
};
static_assert(sizeof(CServerTwoUtlStrings13) == 0x10, "CServerTwoUtlStrings13 size");

extern CServerTwoUtlStrings13 g_ServerTwoUtlStrings_1259ad8;

// src: guess - atexit destructor for pair of CUtlString globals (server.dll:0xc4a0d0)
void __cdecl AteExit_TwoUtlStrings_1259ad8() {
    g_ServerTwoUtlStrings_1259ad8.~CServerTwoUtlStrings13();
}

// ---- 3. server.dll:0xc49e20 (79 B, twin client.dll:0xc86af0): cleanup + free + zero header ----
struct CServerCleanupAndFree13 {
    uint64_t m_nHeader; // +0x00
    void* m_pData;      // +0x08

    ~CServerCleanupAndFree13() {
        ServerCleanup_3c0dd0(this);
        if (m_pData) {
            g_pMemAlloc->Free(m_pData);
            m_pData = nullptr;
        }
        m_nHeader = 0;
    }
};
static_assert(sizeof(CServerCleanupAndFree13) == 0x10, "CServerCleanupAndFree13 size");

extern CServerCleanupAndFree13 g_ServerCleanupAndFree_1253aa0;

// src: guess - atexit destructor calling cleanup helper and freeing buffer (server.dll:0xc49e20)
void __cdecl AteExit_CleanupAndFree_1253aa0() {
    g_ServerCleanupAndFree_1253aa0.~CServerCleanupAndFree13();
}

struct CServerPurgedVectorRaw13 {
    int32_t m_Size;                 // +0x00
    int32_t m_Align04;              // +0x04
    CServerUtlMemoryRaw13 m_Memory; // +0x08

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~CServerPurgedVectorRaw13() {
        Purge();
    }
};
static_assert(sizeof(CServerPurgedVectorRaw13) == 0x18, "CServerPurgedVectorRaw13 size");

// ---- 4. server.dll:0xc3bd20 (146 B): 8-element CUtlVector array dtor ----
struct CServerEightVecArray13 {
    CServerPurgedVectorRaw13 m_Vecs[8]; // +0x00
};
static_assert(sizeof(CServerEightVecArray13) == 0xc0, "CServerEightVecArray13 size");

extern CServerEightVecArray13 g_ServerEightVecArray_12d28c0;

// src: guess - atexit destructor for 8-element CUtlVector array (server.dll:0xc3bd20)
void __cdecl AteExit_EightVecArray_12d28c0() {
    g_ServerEightVecArray_12d28c0.~CServerEightVecArray13();
}

// ---- 5. server.dll:0xc3c0d0 (134 B): base cleanup + CUtlVector member dtor ----
struct CServerBase1f0280 {
    uint8_t m_Body[0x58]; // +0x00

    ~CServerBase1f0280() {
        ServerCleanup_1f0280(this);
    }
};

struct CServerBaseAndVec13 : public CServerBase1f0280 {
    CServerPurgedVectorFlat13 m_Vec; // +0x58
};
static_assert(sizeof(CServerBaseAndVec13) == 0x70, "CServerBaseAndVec13 size");

extern CServerBaseAndVec13 g_ServerBaseAndVec_12757d0;

// src: guess - atexit destructor purging CUtlVector member and calling base cleanup (server.dll:0xc3c0d0)
void __cdecl AteExit_BaseAndVec_12757d0() {
    g_ServerBaseAndVec_12757d0.~CServerBaseAndVec13();
}

// ---- 6. server.dll:0xc3eb80 (130 B): CUtlVector with cached elements pointer dtor ----
struct CServerUtlVecWithBasePtr13 {
    CServerUtlMemoryRaw13 m_Memory; // +0x00
    int32_t m_Size;                 // +0x10
    int32_t m_Align14;              // +0x14
    void* m_pElements;              // +0x18

    ~CServerUtlVecWithBasePtr13() {
        m_Size = 0;
        m_Memory.Purge();
        m_pElements = m_Memory.m_pMemory;
    }
};
static_assert(sizeof(CServerUtlVecWithBasePtr13) == 0x20, "CServerUtlVecWithBasePtr13 size");

extern CServerUtlVecWithBasePtr13 g_ServerUtlVecWithBasePtr_12d8b48;

// src: guess - atexit destructor purging CUtlVector with cached base pointer (server.dll:0xc3eb80)
void __cdecl AteExit_UtlVecWithBasePtr_12d8b48() {
    g_ServerUtlVecWithBasePtr_12d8b48.~CServerUtlVecWithBasePtr13();
}
