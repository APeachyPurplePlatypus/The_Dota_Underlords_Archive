// Cross-DLL exact twins batch 14 (gem-w2 r7)
// Verified against client.dll and server.dll with --strict-refs.
// Zero shared header edits; canonical game flags: /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
//
// Matched:
//   1. client.dll:0xa62440 / server.dll:0xb38060 (121 B x 2 = 242 B) CEntityKeyValuesRef::IsNullEntry

#include <stddef.h>
#include <stdint.h>

// src: guess - 24-byte value slot with pointer at +0x10 matching client.dll:0xa62440 / server.dll:0xb38060
struct KeyValSlot24 {
    uint64_t m_u00;
    uint64_t m_u08;
    void* m_pValue; // +0x10
};
static_assert(sizeof(KeyValSlot24) == 0x18, "KeyValSlot24 size");

// src: guess - inline-or-heap small array of keys (capacity 9 inline) matching client.dll:0xa62440 / server.dll:0xb38060
#pragma pack(push, 4)
struct SmallKeyArray {
    int16_t m_nCount;     // +0x00
    uint16_t m_nAlloc;    // +0x02
    union {
        int32_t m_Inline[9]; // +0x04
        struct {
            uint32_t m_nInlineHeader;
            int32_t* m_pHeap; // +0x08
        };
    };

    const int32_t* Base() const {
        if (m_nAlloc == 0) {
            return nullptr;
        }
        return (m_nAlloc <= 9) ? m_Inline : m_pHeap;
    }
};
#pragma pack(pop)
static_assert(offsetof(SmallKeyArray, m_pHeap) == 0x08, "m_pHeap offset");
static_assert(sizeof(SmallKeyArray) == 0x28, "SmallKeyArray size");

// src: guess - inline-or-heap small array of KeyValSlot24 matching client.dll:0xa62440 / server.dll:0xb38060
struct SmallValArray {
    int16_t m_nCount;      // +0x00
    uint16_t m_nAlloc;     // +0x02
    uint32_t m_nFlags;     // +0x04
    KeyValSlot24* m_pHeap; // +0x08

    const KeyValSlot24* Base() const {
        return (m_nAlloc == 0) ? nullptr : m_pHeap;
    }
};

// src: guess - minimal key-value container matching client.dll:0xa62440 / server.dll:0xb38060
struct CEntityKeyValuesRef {
    SmallKeyArray m_Keys; // +0x00
    SmallValArray m_Vals; // +0x28

    // src: guess - check whether key entry exists with null value pointer (client.dll:0xa62440 / server.dll:0xb38060)
    bool IsNullEntry(int32_t nKey) const;
};
static_assert(offsetof(CEntityKeyValuesRef, m_Vals) == 0x28, "m_Vals offset");

bool CEntityKeyValuesRef::IsNullEntry(int32_t nKey) const {
    int nCount = m_Keys.m_nCount;
    for (int i = 0; i < nCount; ++i) {
        if (m_Keys.Base()[i] == nKey) {
            if (i < 0) {
                return false;
            }
            return m_Vals.Base()[i].m_pValue == nullptr;
        }
    }
    return false;
}
