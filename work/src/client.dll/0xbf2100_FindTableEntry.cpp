// src: guess - relative-pointer keyed table lookup (client.dll:0xbf2100, 126 B)
#include <stdint.h>

template <typename T>
struct RelativePtr {
    int32_t m_nOffset;

    const T* Get() const {
        return m_nOffset != 0 ? reinterpret_cast<const T*>(reinterpret_cast<const char*>(&m_nOffset) + m_nOffset) : nullptr;
    }
};

struct TableEntry {
    uint32_t m_nKey;                  // +0x00
    RelativePtr<const void> m_pValue; // +0x04
    uint32_t m_nExtra;                // +0x08
};
static_assert(sizeof(TableEntry) == 0x0C, "TableEntry size");

struct TableHeader {
    uint32_t m_nFlags;                  // +0x00
    uint16_t m_nVersion;                // +0x04
    uint16_t m_nReserved;               // +0x06
    RelativePtr<TableEntry> m_pEntries; // +0x08
    int32_t m_nCount;                   // +0x0C
};

const void* FindTableEntry(const TableHeader* pHeader, uint32_t nKey) {
    if (!pHeader || pHeader->m_nVersion != 12)
        return nullptr;
    for (int i = 0; i < pHeader->m_nCount; ++i) {
        const TableEntry& entry = pHeader->m_pEntries.Get()[i];
        if (entry.m_nKey == nKey)
            return entry.m_pValue.Get();
    }
    return nullptr;
}
