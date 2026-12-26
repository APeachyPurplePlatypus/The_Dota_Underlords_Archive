// src: atexit destructors (batch 15) in client.dll (tier1 domain >= 0xc60000);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

extern void __cdecl operator_delete_sized(void* p, size_t size);

// ---- Shared raw tier1 container helpers ----
struct CClientPurgedVectorFlat15 {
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

    ~CClientPurgedVectorFlat15() {
        m_Size = 0;
        ReleaseMemory();
    }
};
static_assert(sizeof(CClientPurgedVectorFlat15) == 0x18, "CClientPurgedVectorFlat15 size");

// ---- 1. client.dll:0xc83210 (235 B) ----
// src: guess - global CUtlLinkedList-derived atexit destructor
struct CClientListNode16_15 {
    uint64_t m_Elem;     // +0x00
    uint16_t m_Previous; // +0x08
    uint16_t m_Next;     // +0x0a
    uint32_t m_nFlags;   // +0x0c
};
static_assert(sizeof(CClientListNode16_15) == 0x10, "CClientListNode16_15 size");

extern void* g_ClientVtbl_ea55a8[];
extern void* g_ClientVtbl_ea5608[];

struct CClientUtlMemoryRaw15 {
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

    ~CClientUtlMemoryRaw15() {
        Purge();
    }
};
static_assert(sizeof(CClientUtlMemoryRaw15) == 0x10, "CClientUtlMemoryRaw15 size");

struct CClientUtlLinkedList16_15 {
    CClientUtlMemoryRaw15 m_Memory; // +0x00
    uint16_t m_Head;                // +0x10
    uint16_t m_Tail;                // +0x12
    uint16_t m_FirstFree;           // +0x14
    uint16_t m_ElementCount;        // +0x16
    uint16_t m_NumAllocated;        // +0x18
    uint16_t m_LastAlloc;           // +0x1a

    void RemoveAll() {
        static const uint16_t kInvalid = 0xffff;
        if (m_LastAlloc == kInvalid) {
            return;
        }
        uint16_t i = m_Head;
        if (i != kInvalid) {
            CClientListNode16_15* base = static_cast<CClientListNode16_15*>(m_Memory.m_pMemory);
            for (;;) {
                CClientListNode16_15* e = &base[i];
                uint16_t next = e->m_Next;
                e->m_Previous = i;
                if (next == kInvalid) {
                    e->m_Next = m_FirstFree;
                    m_FirstFree = m_Head;
                    break;
                }
                e->m_Next = next;
                i = next;
            }
        }
        m_Head = kInvalid;
        m_Tail = kInvalid;
        m_ElementCount = 0;
    }

    ~CClientUtlLinkedList16_15() {
        RemoveAll();
    }
};

struct CClientLinkedListBase15 {
    void** m_pVtbl; // +0x00
    ~CClientLinkedListBase15() {
        m_pVtbl = g_ClientVtbl_ea5608;
    }
};

struct CClientLinkedListOwner15 : CClientLinkedListBase15 {
    CClientUtlLinkedList16_15 m_List; // +0x08

    ~CClientLinkedListOwner15() {
        m_pVtbl = g_ClientVtbl_ea55a8;
    }
};
static_assert(sizeof(CClientLinkedListOwner15) == 0x28, "CClientLinkedListOwner15 size");

CClientLinkedListOwner15 g_ClientLinkedListOwner_10c8060;

// ---- 2. client.dll:0xc7c8e0 (221 B) ----
// src: guess - global array[10] of CUtlLinkedList atexit destructor
struct CClientListNode24_15 {
    uint64_t m_Elem[2];  // +0x00
    uint16_t m_Previous; // +0x10
    uint16_t m_Next;     // +0x12
    uint32_t m_nFlags;   // +0x14
};
static_assert(sizeof(CClientListNode24_15) == 0x18, "CClientListNode24_15 size");

struct CClientUtlLinkedList24_15 {
    CClientUtlMemoryRaw15 m_Memory; // +0x00
    uint16_t m_Head;                // +0x10
    uint16_t m_Tail;                // +0x12
    uint16_t m_FirstFree;           // +0x14
    uint16_t m_ElementCount;        // +0x16
    uint16_t m_NumAllocated;        // +0x18
    uint16_t m_LastAlloc;           // +0x1a

    void RemoveAll() {
        static const uint16_t kInvalid = 0xffff;
        if (m_LastAlloc == kInvalid) {
            return;
        }
        uint16_t i = m_Head;
        while (i != kInvalid) {
            CClientListNode24_15* e = &static_cast<CClientListNode24_15*>(m_Memory.m_pMemory)[i];
            uint16_t next = e->m_Next;
            e->m_Previous = i;
            e->m_Next = (next == kInvalid) ? m_FirstFree : next;
            i = next;
        }
        if (m_Head != kInvalid) {
            m_FirstFree = m_Head;
        }
        m_Head = kInvalid;
        m_Tail = kInvalid;
        m_ElementCount = 0;
    }

    ~CClientUtlLinkedList24_15() {
        RemoveAll();
    }
};

struct CClientLinkedListSlot38_15 {
    CClientUtlLinkedList24_15 m_List; // +0x00 (sizeof 0x20)
    uint32_t m_TailData[6];           // +0x20
};
static_assert(sizeof(CClientLinkedListSlot38_15) == 0x38, "CClientLinkedListSlot38_15 size");

CClientLinkedListSlot38_15 g_ClientLinkedListArr_1164bd0[10];

// ---- 3. client.dll:0xc708e0 (182 B) ----
// src: guess - global array[4] of CUtlVector<CUtlVector<...>> atexit destructor
void ClientPurgeVec_08e930(void* pVec); // src: client.dll:0x08e930

struct CClientNestedVec32_15 {
    int32_t m_Size;                      // +0x00
    int32_t m_Align04;                   // +0x04
    CClientPurgedVectorFlat15* m_pMemory; // +0x08
    int32_t m_nAllocationCount;          // +0x10
    int32_t m_nGrowSize;                 // +0x14
    uint64_t m_Extra18;                  // +0x18

    ~CClientNestedVec32_15() {
        int32_t nCount = m_Size;
        for (int32_t i = 0; i < nCount; ++i) {
            m_pMemory[i].~CClientPurgedVectorFlat15();
        }
        ClientPurgeVec_08e930(this);
    }
};
static_assert(sizeof(CClientNestedVec32_15) == 0x20, "CClientNestedVec32_15 size");

CClientNestedVec32_15 g_ClientNestedVecArr_1190cc0[4];

// ---- 4. client.dll:0xc7e2c0 (205 B) ----
// src: guess - global listener + buffer + 2-subobject atexit destructor
class IClientListenerReg130_15 {
public:
    void** m_pVtbl;
    void Unregister130(int32_t flag, void* pListener) {
        typedef void(__thiscall *Fn)(void*, int32_t, void*);
        reinterpret_cast<Fn>(m_pVtbl[0x130 / 8])(this, flag, pListener);
    }
};

void ClientCleanup_bfadb0(void* pObj); // src: client.dll:0xbfadb0
void ClientCleanup_bf97a0(void* pObj); // src: client.dll:0xbf97a0

extern void* g_ClientVtbl_e827a0[];
extern void* g_ClientVtbl_e81f80[];
extern void* g_ClientVtbl_e81f70[];
extern void* g_ClientVtbl_e82008[];

extern IClientListenerReg130_15* g_pClientListenerReg_111bf48;
extern void* g_pClientBuf_10bd178;

struct CClientSubObj88_15 {
    void** m_pVtbl00;    // +0x00
    uint64_t m_Field08;  // +0x08
    uint64_t m_Field10;  // +0x10
    uint64_t m_Field18;  // +0x18
    uint64_t m_Field20;  // +0x20
    uint64_t m_Field28;  // +0x28
    uint64_t m_Field30;  // +0x30
    uint64_t m_Field38;  // +0x38
    uint64_t m_Field40;  // +0x40
    uint64_t m_Field48;  // +0x48
    uint64_t m_Field50;  // +0x50
    uint64_t m_Field58;  // +0x58
    void** m_pVtbl60;    // +0x60
    void** m_pVtbl68;    // +0x68
    uint64_t m_Field70;  // +0x70
    uint64_t m_Field78;  // +0x78
    uint64_t m_Field80;  // +0x80

    ~CClientSubObj88_15() {
        m_pVtbl00 = g_ClientVtbl_e81f80;
        m_pVtbl60 = g_ClientVtbl_e81f70;
        m_pVtbl68 = g_ClientVtbl_e82008;
        ClientCleanup_bfadb0(this);
        ClientCleanup_bf97a0(this);
    }
};
static_assert(sizeof(CClientSubObj88_15) == 0x88, "CClientSubObj88_15 size");

struct CClientGlobalOwner_10bced0_15 {
    void** m_pListenerVtbl; // +0x00 (0x10bced0)
    ~CClientGlobalOwner_10bced0_15() {
        m_pListenerVtbl = g_ClientVtbl_e827a0;
        if (g_pClientListenerReg_111bf48)
            g_pClientListenerReg_111bf48->Unregister130(1, this);
    }
};

extern CClientGlobalOwner_10bced0_15 g_ClientListener_10bced0;
extern CClientSubObj88_15 g_ClientSubObj_10bced8;
extern CClientSubObj88_15 g_ClientSubObj_10bcf60;

void __cdecl DestroyClientGlobal_10bced0_15() {
    g_ClientListener_10bced0.~CClientGlobalOwner_10bced0_15();
    operator_delete_sized(g_pClientBuf_10bd178, 0x3900);
    g_ClientSubObj_10bcf60.~CClientSubObj88_15();
    g_ClientSubObj_10bced8.~CClientSubObj88_15();
}
