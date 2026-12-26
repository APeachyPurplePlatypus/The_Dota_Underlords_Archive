#pragma once
// src: disasm server.dll / client.dll CUtlBuffer char writer & CUtlVector<16B> dtors:
//      0x2de390/0x5b9620 (68 B x2), 0x9cdd80/0x922d40 (210 B x2, ch=5, 10 rows),
//      0x3da4d0/0x296aa0 (210 B x2, ch=3, 6 rows);
//      reuses frozen tier1/utlbuffer.h & tier1_containers.h read-only via inheritance/composition.
// Canonical Source 2 tier1 CUtlBuffer char-write & owned-pair vector destructors header.
// The two destructors are out-of-line CUtlVector<OwnedMemPair16_t> / CUtlVector<UtlStringPair16_t> destructors
// (work/src/tus/utlbuffer_char_ops_g17.cpp instantiates them); element type names are guesses.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlbuffer.h"
#include "source2/tier1_containers.h"

struct CUtlBufferCharWriter : public CUtlBuffer {
    bool CheckPut(int nSize); // src: server.dll:0xbeaee0, client.dll:0xb20610

    void PutCharRaw(char ch);
};
static_assert(sizeof(CUtlBufferCharWriter) == sizeof(CUtlBuffer), "CUtlBufferCharWriter size");

struct UtlStringOwnedSlot {
    CUtlString m_Value; // destroyed by CUtlString's inline destructor (tier1/utlstring.h)
};
static_assert(sizeof(UtlStringOwnedSlot) == 0x08, "UtlStringOwnedSlot size");

// guess: element name; two owned strings (16 bytes), server.dll 0x3da4d0
struct UtlStringPair16_t {
    UtlStringOwnedSlot m_Key;
    UtlStringOwnedSlot m_Value;
};
static_assert(sizeof(UtlStringPair16_t) == 0x10, "UtlStringPair16_t size");

// guess: element name; key + owned heap block (16 bytes), server.dll 0x9cdd80
struct OwnedMemPair16_t {
    uint64_t m_nKey;
    void* m_pBuffer;

    ~OwnedMemPair16_t() {
        if (m_pBuffer) {
            g_pMemAlloc->Free(m_pBuffer);
            m_pBuffer = nullptr;
        }
    }
};
static_assert(sizeof(OwnedMemPair16_t) == 0x10, "OwnedMemPair16_t size");

// Only used by utllinkedlist_dtor_g18.h now (goes away with that header's conversion to ~CUtlLinkedList).
template <typename T, typename I = int>
struct CUtlMemoryOwned : public CUtlMemory<T, I> {
    void Purge() {
        if ((this->m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (this->m_pMemory) {
                g_pMemAlloc->Free(this->m_pMemory);
                this->m_pMemory = nullptr;
            }
            this->m_nAllocationCount = 0;
        }
    }

    ~CUtlMemoryOwned() {
        Purge();
    }
};
