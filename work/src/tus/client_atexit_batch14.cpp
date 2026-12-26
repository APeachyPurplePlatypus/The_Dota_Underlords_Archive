// src: atexit destructors (batch 14) in client.dll (tier1 domain >= 0xc60000);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "../../include/source2/tier0_memalloc_iface.h"

extern void __cdecl operator_delete_sized(void* p, size_t size);

// ---- Shared raw tier1 container helpers ----
struct CClientUtlMemoryRaw14 {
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

    ~CClientUtlMemoryRaw14() {
        Purge();
    }
};
static_assert(sizeof(CClientUtlMemoryRaw14) == 0x10, "CClientUtlMemoryRaw14 size");

struct CClientPurgedVectorFlat14 {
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

    ~CClientPurgedVectorFlat14() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};
static_assert(sizeof(CClientPurgedVectorFlat14) == 0x18, "CClientPurgedVectorFlat14 size");

// ---- External client helpers ----
void ClientCleanup_af4d00(void* pObj); // src: client.dll:0xaf4d00 (CUtlString::Purge)
void ClientCleanup_6be560(void* pObj); // src: client.dll:0x6be560
void ClientCleanup_123b40(void* pObj); // src: client.dll:0x123b40
void ClientCleanup_aa8e30(void* pObj); // src: client.dll:0xaa8e30
void ClientCleanup_662fe0(void* pObj); // src: client.dll:0x662fe0
void ClientCleanup_0b8bc0(void* pObj); // src: client.dll:0x0b8bc0
void ClientCleanup_c05a60(void* pObj); // src: client.dll:0xc05a60
void ClientCleanup_6d4490(void* pObj); // src: client.dll:0x6d4490
void ClientCleanup_6ba2d0(void* pObj); // src: client.dll:0x6ba2d0
void ClientCleanup_8f47b0(void* pObj); // src: client.dll:0x8f47b0
void ClientCleanup_344d80(void* pObj); // src: client.dll:0x344d80
void ClientCleanup_6af2e0(void* pObj); // src: client.dll:0x6af2e0
void ClientCleanup_43e6f0(void* pObj); // src: client.dll:0x43e6f0
void ClientCleanup_3178e0(void* pObj); // src: client.dll:0x3178e0
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(void* pCallback);

extern void* g_ClientCallbackVtbl_cd4850[];
extern void* g_ClientCallbackVtbl_cb3aa8[];
extern void* g_ClientCallbackVtbl_cb3a58[];
extern void* g_ClientCallbackVtbl_cb39e0[];
extern void* g_ClientVtbl_e44a58[];
extern void* g_ClientVtbl_e44a68[];
extern void* g_ClientVtbl_d12d68[];
extern void* g_ClientVtbl_d12d50[];
extern void* g_ClientVtbl_e40c20[];
extern void* g_ClientVtbl_d08e00[];

class IClientListenerRegistry28_14 {
public:
    virtual void Slot00() = 0;
    virtual void Slot08() = 0;
    virtual void Slot10() = 0;
    virtual void Slot18() = 0;
    virtual void Slot20() = 0;
    virtual void UnregisterListener28(void* pListener) = 0;
};

class IClientListenerRegistry178_14 {
public:
    void** m_pVtbl;
    void UnregisterListener178(void* pListener) {
        typedef void(__thiscall *Fn)(void*, void*);
        reinterpret_cast<Fn>(m_pVtbl[0x178 / 8])(this, pListener);
    }
};

extern IClientListenerRegistry28_14* g_pClientListenerReg_118d6a0;
extern IClientListenerRegistry178_14* g_pClientListenerReg_1121670;

struct CClientHeaderFields80_14 {
    uint64_t m_Field00;
    uint64_t m_Field08;
    uint64_t m_Field10;
    uint64_t m_Field18;
    uint64_t m_Field20;
    uint64_t m_Field28;
    uint64_t m_Field30;
    uint64_t m_Field38;
    uint64_t m_Field40;
    uint64_t m_Field48;
    uint64_t m_Field50;
    uint64_t m_Field58;
    uint64_t m_Field60;
    uint64_t m_Field68;
    uint64_t m_Field70;
    uint64_t m_Field78;
};
static_assert(sizeof(CClientHeaderFields80_14) == 0x80, "CClientHeaderFields80_14 size");

// ---- 1. client.dll:0xc77f10 (215 B): open hash table + 4 sub-objects ----
struct CClientHashEntry20_14 {
    int32_t m_nHashOrFlag; // +0x00 (< 0 means empty; 0x80000000 tombstone/unused)
    uint32_t m_nKey;       // +0x04
    uint32_t m_Value0;     // +0x08
    uint32_t m_Value1;     // +0x0c
    uint32_t m_Value2;     // +0x10
};
static_assert(sizeof(CClientHashEntry20_14) == 0x14, "CClientHashEntry20_14 size");

struct CClientHashTable14 {
    CClientUtlMemoryRaw14 m_Memory; // +0x00
    int32_t m_nUsed;                // +0x10
    int32_t m_nFreeList;            // +0x14
    void* m_pBucketInfo;            // +0x18

    void ClearEntries() {
        int32_t nLeft = m_nUsed;
        if (nLeft != 0) {
            int64_t i = static_cast<int64_t>(m_Memory.m_nAllocationCount - 1);
            if (i >= 0) {
                CClientHashEntry20_14* pBase = static_cast<CClientHashEntry20_14*>(m_Memory.m_pMemory);
                CClientHashEntry20_14* pEntry = pBase + i;
                do {
                    if (pEntry->m_nHashOrFlag >= 0) {
                        pEntry->m_nHashOrFlag = static_cast<int32_t>(0x80000000u);
                        if (--nLeft == 0) {
                            break;
                        }
                    }
                    --pEntry;
                } while (--i >= 0);
            }
            m_nUsed = 0;
        }
    }

    ~CClientHashTable14() {
        ClearEntries();
    }
};
static_assert(sizeof(CClientHashTable14) == 0x20, "CClientHashTable14 size");

struct CClientHashSub30_14 {
    uint64_t m_Slots[6];
    ~CClientHashSub30_14() { ClientCleanup_123b40(this); }
};
static_assert(sizeof(CClientHashSub30_14) == 0x30, "CClientHashSub30_14 size");

struct CClientHashComposite_119a160 {
    CClientHashTable14 m_Table;  // +0x00
    CClientHashSub30_14 m_Sub0;  // +0x20
    CClientHashSub30_14 m_Sub1;  // +0x50
    CClientHashSub30_14 m_Sub2;  // +0x80
    CClientHashSub30_14 m_Sub3;  // +0xb0

    ~CClientHashComposite_119a160() {
        ClientCleanup_6be560(this);
    }
};
static_assert(offsetof(CClientHashComposite_119a160, m_Sub0) == 0x20, "m_Sub0");
static_assert(offsetof(CClientHashComposite_119a160, m_Sub3) == 0xb0, "m_Sub3");

extern CClientHashComposite_119a160 g_ClientHashComposite_119a160;

// src: guess - atexit destructor for open hash table with 4 sub-objects (client.dll:0xc77f10)
void __cdecl AteExit_HashComposite_119a160() {
    g_ClientHashComposite_119a160.~CClientHashComposite_119a160();
}

// ---- 2. client.dll:0xc74e60 (218 B): 2 CUtlStrings + CUtlVector<CUtlString> ----
struct CClientUtlString14 {
    char* m_pData; // +0x00

    ~CClientUtlString14() {
        if (m_pData) {
            ClientCleanup_af4d00(this);
        }
    }
};
static_assert(sizeof(CClientUtlString14) == 0x08, "CClientUtlString14 size");

struct CClientUtlStringVec14 {
    int32_t m_Size;               // +0x00
    int32_t m_Align04;            // +0x04
    CClientUtlString14* m_pItems; // +0x08
    int32_t m_nAllocationCount;   // +0x10
    int32_t m_nGrowSize;          // +0x14

    void ReleaseMemory() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pItems) {
                g_pMemAlloc->Free(m_pItems);
                m_pItems = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CClientUtlStringVec14() {
        for (int32_t i = m_Size - 1; i >= 0; --i) {
            m_pItems[i].~CClientUtlString14();
        }
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};
static_assert(sizeof(CClientUtlStringVec14) == 0x18, "CClientUtlStringVec14 size");

struct CClientTwoStrAndVec_10ae1e8 {
    CClientUtlString14 m_Str0;       // +0x00
    CClientUtlString14 m_Str1;       // +0x08
    CClientHeaderFields80_14 m_Meta; // +0x10
    CClientUtlStringVec14 m_Vec;     // +0x90
};
static_assert(offsetof(CClientTwoStrAndVec_10ae1e8, m_Vec) == 0x90, "m_Vec");

extern CClientTwoStrAndVec_10ae1e8 g_ClientTwoStrAndVec_10ae1e8;

// src: guess - atexit destructor for 2 CUtlStrings and CUtlVector<CUtlString> (client.dll:0xc74e60)
void __cdecl AteExit_TwoStrAndVec_10ae1e8() {
    g_ClientTwoStrAndVec_10ae1e8.~CClientTwoStrAndVec_10ae1e8();
}

// ---- 3. client.dll:0xc87210 (171 B): CUtlVector<CUtlString> ----
extern CClientUtlStringVec14 g_ClientStrVec_11241f0;

// src: guess - atexit destructor for CUtlVector<CUtlString> global (client.dll:0xc87210)
void __cdecl AteExit_StrVec_11241f0() {
    g_ClientStrVec_11241f0.~CClientUtlStringVec14();
}

// ---- 4. client.dll:0xc86640 (165 B): CCallbackBase + CUtlVector ----
class CClientCallbackBase14 {
public:
    void** m_pVtbl;           // +0x00
    uint8_t m_nCallbackFlags; // +0x08
    int32_t m_iCallback;      // +0x0c

    ~CClientCallbackBase14() {
        m_pVtbl = g_ClientCallbackVtbl_cd4850;
        if (m_nCallbackFlags & 1) {
            SteamAPI_UnregisterCallback(this);
        }
    }
};
static_assert(offsetof(CClientCallbackBase14, m_nCallbackFlags) == 0x08, "m_nCallbackFlags");

struct CClientCallbackWithVec_10c9f00 {
    CClientCallbackBase14 m_Callback; // +0x00
    void* m_pOwner;                   // +0x10
    uint64_t m_nRegistrationId;       // +0x18
    CClientPurgedVectorFlat14 m_Vec;  // +0x20
};
static_assert(offsetof(CClientCallbackWithVec_10c9f00, m_Vec) == 0x20, "m_Vec");

extern CClientCallbackWithVec_10c9f00 g_ClientCallbackWithVec_10c9f00;

// src: guess - atexit destructor for Steam callback with CUtlVector (client.dll:0xc86640)
void __cdecl AteExit_CallbackWithVec_10c9f00() {
    g_ClientCallbackWithVec_10c9f00.~CClientCallbackWithVec_10c9f00();
}

// ---- 5. client.dll:0xc76560 (286 B): composite global dtor with owned entry + hash buckets + vec ----
struct CClientOwnedEntry16_14 {
    uint64_t m_Field00;
    uint64_t m_Field08;
    ~CClientOwnedEntry16_14() { ClientCleanup_aa8e30(this); }
};
static_assert(sizeof(CClientOwnedEntry16_14) == 0x10, "CClientOwnedEntry16_14 size");

struct CClientBucketTable14 {
    int32_t m_nFlags10;      // +0x00
    int32_t m_nBucketCount;  // +0x04
    void* m_pBuckets;        // +0x08
    uint64_t m_nMeta10;      // +0x10

    ~CClientBucketTable14() {
        if (m_nBucketCount > 1) {
            g_pMemAlloc->Free(m_pBuckets);
        }
        m_pBuckets = nullptr;
    }
};
static_assert(sizeof(CClientBucketTable14) == 0x18, "CClientBucketTable14 size");

struct CClientSubHead58_14 {
    uint64_t m_Field00;
    uint64_t m_Field08;
    uint64_t m_Field10;
    uint64_t m_Field18;
    uint64_t m_Field20;
    uint64_t m_Field28;
    uint64_t m_Field30;
    uint64_t m_Field38;
    uint64_t m_Field40;
    uint64_t m_Field48;
    uint64_t m_Field50;
    ~CClientSubHead58_14() { ClientCleanup_0b8bc0(this); }
};
static_assert(sizeof(CClientSubHead58_14) == 0x58, "CClientSubHead58_14 size");

struct CClientBucketComposite_1198aa0 {
    CClientSubHead58_14 m_Head;       // +0x00
    CClientPurgedVectorFlat14 m_Vec;  // +0x58
    CClientBucketTable14 m_Buckets;   // +0x70
    CClientUtlMemoryRaw14 m_TailMem;  // +0x88
    uint64_t m_Field98;               // +0x98
    uint64_t m_Fielda0;               // +0xa0
    uint64_t m_Fielda8;               // +0xa8
    uint64_t m_Fieldb0;               // +0xb0
    CClientOwnedEntry16_14* m_pEntry; // +0xb8

    ~CClientBucketComposite_1198aa0() {
        CClientOwnedEntry16_14* pEntry = m_pEntry;
        if (pEntry) {
            pEntry->~CClientOwnedEntry16_14();
            operator_delete_sized(pEntry, sizeof(CClientOwnedEntry16_14));
            m_pEntry = nullptr;
        }
        ClientCleanup_662fe0(&m_Vec);
    }
};
static_assert(offsetof(CClientBucketComposite_1198aa0, m_Vec) == 0x58, "m_Vec");
static_assert(offsetof(CClientBucketComposite_1198aa0, m_Buckets) == 0x70, "m_Buckets");
static_assert(offsetof(CClientBucketComposite_1198aa0, m_TailMem) == 0x88, "m_TailMem");
static_assert(offsetof(CClientBucketComposite_1198aa0, m_pEntry) == 0xb8, "m_pEntry");

extern CClientBucketComposite_1198aa0 g_ClientBucketComposite_1198aa0;

// src: guess - atexit destructor for bucket composite global (client.dll:0xc76560)
void __cdecl AteExit_BucketComposite_1198aa0() {
    g_ClientBucketComposite_1198aa0.~CClientBucketComposite_1198aa0();
}

// ---- 6. client.dll:0xc862f0 (275 B): 3 CCallbackBases + cleared buffer + CUtlVector ----
struct CClientSteamCb_cb39e0_14 {
    void** m_pVtbl;
    uint8_t m_nCallbackFlags;
    int32_t m_iCallback;
    uint64_t m_nState10;
    uint64_t m_nState18;
    ~CClientSteamCb_cb39e0_14() {
        m_pVtbl = g_ClientCallbackVtbl_cb39e0;
        if (m_nCallbackFlags & 1) {
            SteamAPI_UnregisterCallback(this);
        }
    }
};
struct CClientSteamCb_cb3a58_14 {
    void** m_pVtbl;
    uint8_t m_nCallbackFlags;
    int32_t m_iCallback;
    uint64_t m_nState10;
    uint64_t m_nState18;
    ~CClientSteamCb_cb3a58_14() {
        m_pVtbl = g_ClientCallbackVtbl_cb3a58;
        if (m_nCallbackFlags & 1) {
            SteamAPI_UnregisterCallback(this);
        }
    }
};
struct CClientSteamCb_cb3aa8_14 {
    void** m_pVtbl;
    uint8_t m_nCallbackFlags;
    int32_t m_iCallback;
    uint64_t m_nState10;
    uint64_t m_nState18;
    ~CClientSteamCb_cb3aa8_14() {
        m_pVtbl = g_ClientCallbackVtbl_cb3aa8;
        if (m_nCallbackFlags & 1) {
            SteamAPI_UnregisterCallback(this);
        }
    }
};

struct CClientTripleCallbackBuf_14 {
    CClientHeaderFields80_14 m_BufLo; // +0x000
    uint64_t m_BufHi0;                // +0x080
    uint64_t m_BufHi1;                // +0x088
    uint64_t m_BufHi2;                // +0x090
    uint64_t m_BufHi3;                // +0x098
    uint64_t m_BufHi4;                // +0x0a0
    uint64_t m_BufHi5;                // +0x0a8
    uint64_t m_BufHi6;                // +0x0b0
    CClientSteamCb_cb39e0_14 m_Cb0;   // +0x0b8
    CClientSteamCb_cb3a58_14 m_Cb1;   // +0x0d8
    CClientSteamCb_cb3aa8_14 m_Cb2;   // +0x0f8
    uint8_t m_bDirty;                 // +0x118
    uint8_t m_bPending;               // +0x119
    uint16_t m_nReserved11a;          // +0x11a
    uint32_t m_nReserved11c;          // +0x11c
    uint64_t m_nReserved120;          // +0x120
    uint64_t m_nReserved128;          // +0x128
    CClientPurgedVectorFlat14 m_Vec;  // +0x130

    ~CClientTripleCallbackBuf_14() {
        if (m_bDirty) {
            m_bDirty = 0;
            m_bPending = 0;
            memset(&m_BufLo, 0, 0xb8);
        }
    }
};
static_assert(offsetof(CClientTripleCallbackBuf_14, m_Cb0) == 0x0b8, "m_Cb0");
static_assert(offsetof(CClientTripleCallbackBuf_14, m_Cb1) == 0x0d8, "m_Cb1");
static_assert(offsetof(CClientTripleCallbackBuf_14, m_Cb2) == 0x0f8, "m_Cb2");
static_assert(offsetof(CClientTripleCallbackBuf_14, m_bDirty) == 0x118, "m_bDirty");
static_assert(offsetof(CClientTripleCallbackBuf_14, m_Vec) == 0x130, "m_Vec");

extern CClientTripleCallbackBuf_14 g_ClientTripleCallbackBuf_10c9d10;

// src: guess - atexit destructor for triple Steam callback global (client.dll:0xc862f0)
void __cdecl AteExit_TripleCallbackBuf_10c9d10() {
    g_ClientTripleCallbackBuf_10c9d10.~CClientTripleCallbackBuf_14();
}

// ---- 7. client.dll:0xc77cb0 (225 B): listener base + owned ptr + 28x0x30 array + tail sub ----
struct CClientListenerBase14 {
    void** m_pVtbl;
    uint8_t m_bRegistered;
    ~CClientListenerBase14() {
        m_pVtbl = g_ClientVtbl_d12d68;
        if (m_bRegistered) {
            if (g_pClientListenerReg_118d6a0) {
                g_pClientListenerReg_118d6a0->UnregisterListener28(this);
            }
            m_bRegistered = 0;
        }
        m_pVtbl = g_ClientVtbl_d12d50;
    }
};

struct CClientArrPairItem10_14 {
    uint64_t m_Field00;
    uint64_t m_Field08;
    ~CClientArrPairItem10_14() { ClientCleanup_6ba2d0(this); }
};
static_assert(sizeof(CClientArrPairItem10_14) == 0x10, "CClientArrPairItem10_14 size");

struct CClientArrSlot30_14 {
    CClientArrPairItem10_14 m_Items[2]; // +0x00..+0x20
    uint64_t m_Field20;                 // +0x20
    uint64_t m_Field28;                 // +0x28
};
static_assert(sizeof(CClientArrSlot30_14) == 0x30, "CClientArrSlot30_14 size");

struct CClientTailSub_6d4490_14 {
    uint64_t m_Field00;
    ~CClientTailSub_6d4490_14() {
        ClientCleanup_6d4490(this);
        ClientCleanup_6d4490(this);
    }
};

struct CClientListenerArrayObj_115dea0 {
    void** m_pVtbl0;                // +0x000
    CClientListenerBase14 m_Base;   // +0x008
    uint64_t m_Field18;             // +0x018
    void* m_pOwned;                 // +0x020
    uint64_t m_Field28;             // +0x028
    CClientArrSlot30_14 m_Slots[28];// +0x030..+0x570
    uint64_t m_AfterSlots[54];      // +0x570..+0x720
    uint64_t m_Field720;            // +0x720
    CClientTailSub_6d4490_14 m_Tail;// +0x728

    ~CClientListenerArrayObj_115dea0() {
        m_pVtbl0 = g_ClientVtbl_e44a58;
        m_Base.m_pVtbl = g_ClientVtbl_e44a68;
        if (m_pOwned) {
            ClientCleanup_c05a60(m_pOwned);
            m_pOwned = nullptr;
        }
    }
};
static_assert(offsetof(CClientListenerArrayObj_115dea0, m_Base) == 0x008, "m_Base");
static_assert(offsetof(CClientListenerArrayObj_115dea0, m_pOwned) == 0x020, "m_pOwned");
static_assert(offsetof(CClientListenerArrayObj_115dea0, m_Slots) == 0x030, "m_Slots");
static_assert(offsetof(CClientListenerArrayObj_115dea0, m_Tail) == 0x728, "m_Tail");

extern CClientListenerArrayObj_115dea0 g_ClientListenerArrayObj_115dea0;

// src: guess - atexit destructor for listener object with 28-element array (client.dll:0xc77cb0)
void __cdecl AteExit_ListenerArrayObj_115dea0() {
    g_ClientListenerArrayObj_115dea0.~CClientListenerArrayObj_115dea0();
}

// ---- 8. client.dll:0xc77a90 (199 B): vtbl + 3 sub-dtors + CUtlVector + base sub-dtor ----
struct CClientSub_123b40_14 {
    uint64_t m_Field00;
    uint64_t m_Field08;
    uint64_t m_Field10;
    uint64_t m_Field18;
    uint64_t m_Field20;
    uint64_t m_Field28;
    ~CClientSub_123b40_14() { ClientCleanup_123b40(this); }
};
static_assert(sizeof(CClientSub_123b40_14) == 0x30, "CClientSub_123b40_14 size");

struct CClientMultiSubBase_10aef80 {
    void** m_pVtbl;
    uint64_t m_Field08;
    uint64_t m_Field10;
    uint64_t m_Field18;
    ~CClientMultiSubBase_10aef80() { m_pVtbl = g_ClientVtbl_d08e00; }
};
static_assert(sizeof(CClientMultiSubBase_10aef80) == 0x20, "CClientMultiSubBase_10aef80 size");

struct CClientMultiSubObj_10aef80 : CClientMultiSubBase_10aef80 {
    CClientSub_123b40_14 m_SubA;     // +0x20
    CClientPurgedVectorFlat14 m_Vec; // +0x50
    uint64_t m_Field68;              // +0x68
    uint64_t m_SubB[7];              // +0x70
    uint64_t m_SubC[8];              // +0xa8
    uint64_t m_SubD[4];              // +0xe8

    ~CClientMultiSubObj_10aef80() {
        ClientCleanup_8f47b0(&m_SubD);
        m_pVtbl = g_ClientVtbl_e40c20;
        ClientCleanup_344d80(&m_SubC);
        ClientCleanup_6af2e0(&m_SubB);
    }
};
static_assert(offsetof(CClientMultiSubObj_10aef80, m_SubA) == 0x20, "m_SubA");
static_assert(offsetof(CClientMultiSubObj_10aef80, m_Vec) == 0x50, "m_Vec");
static_assert(offsetof(CClientMultiSubObj_10aef80, m_SubB) == 0x70, "m_SubB");
static_assert(offsetof(CClientMultiSubObj_10aef80, m_SubC) == 0xa8, "m_SubC");
static_assert(offsetof(CClientMultiSubObj_10aef80, m_SubD) == 0xe8, "m_SubD");

extern CClientMultiSubObj_10aef80 g_ClientMultiSubObj_10aef80;

// src: guess - atexit destructor for multi-subobject global (client.dll:0xc77a90)
void __cdecl AteExit_MultiSubObj_10aef80() {
    g_ClientMultiSubObj_10aef80.~CClientMultiSubObj_10aef80();
}

// ---- 9. client.dll:0xc71070 (162 B): listener unregister178 + CUtlVector + tail sub-dtor ----
struct CClientSub_43e6f0_14 {
    uint64_t m_Field00;
    uint64_t m_Field08;
    uint64_t m_Field10;
    uint64_t m_Field18;
    uint64_t m_Field20;
    uint64_t m_Field28;
    uint64_t m_Field30;
    uint64_t m_Field38;
    ~CClientSub_43e6f0_14() { ClientCleanup_43e6f0(this); }
};
static_assert(sizeof(CClientSub_43e6f0_14) == 0x40, "CClientSub_43e6f0_14 size");

struct CClientListenerVec_1194230 {
    uint64_t m_Field00;              // +0x00
    uint64_t m_Field08;              // +0x08
    CClientSub_43e6f0_14 m_Sub;      // +0x10
    CClientPurgedVectorFlat14 m_Vec; // +0x50

    ~CClientListenerVec_1194230() {
        if (g_pClientListenerReg_1121670) {
            g_pClientListenerReg_1121670->UnregisterListener178(this);
        }
    }
};
static_assert(offsetof(CClientListenerVec_1194230, m_Sub) == 0x10, "m_Sub");
static_assert(offsetof(CClientListenerVec_1194230, m_Vec) == 0x50, "m_Vec");

extern CClientListenerVec_1194230 g_ClientListenerVec_1194230;

// src: guess - atexit destructor for listener with CUtlVector (client.dll:0xc71070)
void __cdecl AteExit_ListenerVec_1194230() {
    g_ClientListenerVec_1194230.~CClientListenerVec_1194230();
}

// ---- 10. client.dll:0xc74d70 (106 B): conditional listener unregister178 + sub-dtor + CCallbackBase ----
struct CClientRegCallback_1197850 {
    CClientSteamCb_cb3aa8_14 m_Cb; // +0x00
    uint64_t m_Sub;                // +0x20
    uint64_t m_Field28;            // +0x28
    uint64_t m_Field30;            // +0x30
    uint64_t m_Field38;            // +0x38
    uint64_t m_Field40;            // +0x40
    uint8_t m_bField48;            // +0x48
    uint8_t m_bRegistered;         // +0x49

    ~CClientRegCallback_1197850() {
        if (m_bRegistered) {
            if (g_pClientListenerReg_1121670) {
                g_pClientListenerReg_1121670->UnregisterListener178(this);
            }
            m_bRegistered = 0;
        }
        ClientCleanup_3178e0(&m_Sub);
    }
};
static_assert(offsetof(CClientRegCallback_1197850, m_Sub) == 0x20, "m_Sub");
static_assert(offsetof(CClientRegCallback_1197850, m_bRegistered) == 0x49, "m_bRegistered");

extern CClientRegCallback_1197850 g_ClientRegCallback_1197850;

// src: guess - atexit destructor for conditional listener + Steam callback (client.dll:0xc74d70)
void __cdecl AteExit_RegCallback_1197850() {
    g_ClientRegCallback_1197850.~CClientRegCallback_1197850();
}
