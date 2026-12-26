// src: guess - bounds-check int16 count and resolve symbol string from stride-0x50 entry array (server.dll:0xbd4fb0)
#include <stdint.h>
#include "source2/engine_entity_kv_p25.h"

extern void* g_pKVSymbolTable; // src: server.dll:0x125a5a8

struct SymbolEntry80 {
    uint64_t m_nKey;     // +0x00
    uint16_t m_nSymbol;  // +0x08
    uint16_t m_Extra[35]; // +0x0a..0x4f (total 0x50 bytes)
};

static_assert(sizeof(SymbolEntry80) == 0x50, "SymbolEntry80 size");

struct SymbolEntryTable {
    void* m_pOwner;             // +0x00
    void* m_pMeta;              // +0x08
    SymbolEntry80* m_pEntries;  // +0x10
    uint64_t m_nReserved;       // +0x18
    int16_t m_nFlags;           // +0x20
    int16_t m_nCount;           // +0x22

    // src: guess - look up symbol string at index or return empty string
    const char* GetEntryName(int nIndex) const {
        if (nIndex < 0 || nIndex >= m_nCount) {
            return "";
        }
        uint16_t nSym = m_pEntries[static_cast<int16_t>(nIndex)].m_nSymbol;
        const char* pszName = LookupKVSymbolString(g_pKVSymbolTable, &nSym);
        return pszName ? pszName : "";
    }
};

const char* SymbolEntryTable_GetEntryName(const SymbolEntryTable* pTable, int nIndex) {
    return pTable->GetEntryName(nIndex);
}
