// src: atexit destructors (batch 13) in client.dll (tier1 domain >= 0xb0fe80);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

// ---- Shared raw tier1 container helpers ----
struct CClientUtlMemoryRaw13 {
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

    ~CClientUtlMemoryRaw13() {
        Purge();
    }
};
static_assert(sizeof(CClientUtlMemoryRaw13) == 0x10, "CClientUtlMemoryRaw13 size");

// ---- Shared client helpers ----
void ClientCleanup_bb92e0(void* pObj); // src: client.dll:0xbb92e0
void ClientCleanup_7a1b60(void* pObj); // src: client.dll:0x7a1b60
void ClientCleanup_af4d00(void* pObj); // src: client.dll:0xaf4d00
void ClientCleanup_27f300(void* pObj); // src: client.dll:0x27f300

// ---- 1. client.dll:0xc872d0 (94 B): two-step cleanup + CUtlMemory purge dtor ----
struct CClientTwoStepMem13 {
    uint64_t m_Header;              // +0x00
    CClientUtlMemoryRaw13 m_Memory; // +0x08

    ~CClientTwoStepMem13() {
        ClientCleanup_bb92e0(this);
        ClientCleanup_7a1b60(this);
    }
};
static_assert(sizeof(CClientTwoStepMem13) == 0x18, "CClientTwoStepMem13 size");

extern CClientTwoStepMem13 g_ClientTwoStepMem_104dd70;

// src: guess - atexit destructor with two cleanup calls and CUtlMemory purge (client.dll:0xc872d0)
void __cdecl AteExit_TwoStepMem_104dd70() {
    g_ClientTwoStepMem_104dd70.~CClientTwoStepMem13();
}

// ---- 2. client.dll:0xc881c0 (57 B, twin server.dll:0xc4a0d0, host.dll:0x2cc7b0): 2 CUtlString dtor ----
struct CClientUtlString13 {
    char* m_pData; // +0x00

    ~CClientUtlString13() {
        if (m_pData) {
            ClientCleanup_af4d00(this);
        }
    }
};

struct CClientTwoUtlStrings13 {
    CClientUtlString13 m_Str0; // +0x00
    CClientUtlString13 m_Str1; // +0x08
};
static_assert(sizeof(CClientTwoUtlStrings13) == 0x10, "CClientTwoUtlStrings13 size");

extern CClientTwoUtlStrings13 g_ClientTwoUtlStrings_1130808;

// src: guess - atexit destructor for pair of CUtlString globals (client.dll:0xc881c0)
void __cdecl AteExit_TwoUtlStrings_1130808() {
    g_ClientTwoUtlStrings_1130808.~CClientTwoUtlStrings13();
}

// ---- 3. client.dll:0xc86af0 (79 B, twin server.dll:0xc49e20): cleanup + free + zero header ----
struct CClientCleanupAndFree13 {
    uint64_t m_nHeader; // +0x00
    void* m_pData;      // +0x08

    ~CClientCleanupAndFree13() {
        ClientCleanup_27f300(this);
        if (m_pData) {
            g_pMemAlloc->Free(m_pData);
            m_pData = nullptr;
        }
        m_nHeader = 0;
    }
};
static_assert(sizeof(CClientCleanupAndFree13) == 0x10, "CClientCleanupAndFree13 size");

extern CClientCleanupAndFree13 g_ClientCleanupAndFree_111b2d0;

// src: guess - atexit destructor calling cleanup helper and freeing buffer (client.dll:0xc86af0)
void __cdecl AteExit_CleanupAndFree_111b2d0() {
    g_ClientCleanupAndFree_111b2d0.~CClientCleanupAndFree13();
}

// ---- Shared extra client helpers ----
void ClientCleanup_662710(void* pObj); // src: client.dll:0x662710
void ClientCleanup_660af0(void* pObj); // src: client.dll:0x660af0
void ClientCleanup_633de0(void* pObj); // src: client.dll:0x633de0

// ---- 4. client.dll:0xc7e190 (159 B): 0x201-element CUtlVector array + tail cleanup ----
struct CClientPurgedVectorRaw13 {
    int32_t m_Size;                 // +0x00
    int32_t m_Align04;              // +0x04
    CClientUtlMemoryRaw13 m_Memory; // +0x08

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~CClientPurgedVectorRaw13() {
        Purge();
    }
};
static_assert(sizeof(CClientPurgedVectorRaw13) == 0x18, "CClientPurgedVectorRaw13 size");

struct CClientTail662710 {
    uint64_t m_Data;

    ~CClientTail662710() {
        ClientCleanup_662710(this);
    }
};

struct CClientVecArrayAndTail13 {
    CClientPurgedVectorRaw13 m_Vecs[0x201]; // +0x0000
    CClientTail662710 m_Tail;               // +0x3018
};
static_assert(offsetof(CClientVecArrayAndTail13, m_Tail) == 0x3018, "CClientVecArrayAndTail13::m_Tail offset");

extern CClientVecArrayAndTail13 g_ClientVecArrayAndTail_10b9e88;

// src: guess - atexit destructor for 0x201-element CUtlVector array and tail object (client.dll:0xc7e190)
void __cdecl AteExit_VecArrayAndTail_10b9e88() {
    g_ClientVecArrayAndTail_10b9e88.~CClientVecArrayAndTail13();
}

// ---- 5. client.dll:0xc75e50 (155 B): intrusive doubly-linked node + 2 member cleanups ----
struct CClientListNode13;
struct CClientListOwner13 {
    void* m_pReserved;         // +0x00
    CClientListNode13* m_pHead; // +0x08
};

struct CClientListNode13 {
    CClientListNode13* m_pNext;  // +0x00
    CClientListNode13* m_pPrev;  // +0x08
    CClientListOwner13* m_pList; // +0x10

    ~CClientListNode13() {
        if (m_pList) {
            if (m_pPrev) {
                m_pPrev->m_pNext = m_pNext;
                if (m_pNext) {
                    m_pNext->m_pPrev = m_pPrev;
                }
            } else if (m_pList->m_pHead == this) {
                CClientListNode13* pNext = m_pNext;
                m_pList->m_pHead = pNext;
                if (pNext) {
                    m_pNext->m_pPrev = nullptr;
                }
            }
            m_pPrev = nullptr;
            m_pNext = nullptr;
            m_pList = nullptr;
        }
    }
};
static_assert(sizeof(CClientListNode13) == 0x18, "CClientListNode13 size");

struct CClientSub633de0 {
    uint64_t m_Field00;
    uint64_t m_Field08;
    uint64_t m_Field10;

    ~CClientSub633de0() {
        ClientCleanup_633de0(this);
    }
};

struct CClientSub660af0 {
    uint8_t m_Body[0x58];

    ~CClientSub660af0() {
        ClientCleanup_660af0(this);
    }
};

struct CClientListHolder13 {
    CClientSub633de0 m_Base;  // +0x00
    CClientSub660af0 m_Sub;   // +0x18
    CClientListNode13 m_Node; // +0x70
};
static_assert(offsetof(CClientListHolder13, m_Node) == 0x70, "CClientListHolder13::m_Node offset");

extern CClientListHolder13 g_ClientListHolder_10ae908;

// src: guess - atexit destructor unlinking intrusive node and cleaning up subobjects (client.dll:0xc75e50)
void __cdecl AteExit_ListHolder_10ae908() {
    g_ClientListHolder_10ae908.~CClientListHolder13();
}

// ---- 6. client.dll:0xc77bf0 (185 B): IGameSystem + CUtlVector<CUtlString> dtor ----
struct CClientUtlStringVecMem13 {
    CClientUtlString13* m_pMemory; // +0x00
    int32_t m_nAllocationCount;    // +0x08
    int32_t m_nGrowSize;           // +0x0c

    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CClientUtlStringVecMem13() {
        Purge();
    }
};

struct CClientUtlVectorStrings13 {
    int32_t m_Size;                      // +0x00
    int32_t m_Align04;                   // +0x04
    CClientUtlStringVecMem13 m_Memory;   // +0x08

    ~CClientUtlVectorStrings13() {
        for (int i = m_Size - 1; i >= 0; --i) {
            m_Memory.m_pMemory[i].~CClientUtlString13();
        }
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CClientUtlVectorStrings13) == 0x18, "CClientUtlVectorStrings13 size");

class IGameSystem {
public:
    virtual ~IGameSystem() {}
    uint64_t m_IfaceData; // +0x08
};

class CClientGameSysStringVec13 : public IGameSystem {
public:
    uint8_t m_Header[0x08];            // +0x10
    CClientUtlVectorStrings13 m_Vec;   // +0x18
};
static_assert(sizeof(CClientGameSysStringVec13) == 0x30, "CClientGameSysStringVec13 size");

extern CClientGameSysStringVec13 g_ClientGameSysStringVec_10af138;

// src: guess - atexit destructor for IGameSystem holding CUtlVector<CUtlString> (client.dll:0xc77bf0)
void __cdecl AteExit_GameSysStringVec_10af138() {
    g_ClientGameSysStringVec_10af138.~CClientGameSysStringVec13();
}
