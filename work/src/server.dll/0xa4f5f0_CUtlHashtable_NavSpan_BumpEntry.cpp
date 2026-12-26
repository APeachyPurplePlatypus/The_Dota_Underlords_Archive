// src: public Source SDK tier1/utlhashtable.h (CUtlHashtable::BumpEntry);
//      disasm (server.dll:0xa20a60 -> 0xa49550 -> 0xa4f5f0, 0x24 entry size = uint64_t key + 24-byte value).
// Reconstructed Source 2 server CUtlHashtable::BumpEntry instantiation for 32-byte (0x24 entry) nav generation table.

#include <new>
#include <string.h>

#include "source2/tier1/utlstablehashtable.h"

// src: guess - 24-byte 8-byte-aligned value struct in nav generation hashtable (server.dll:0xa20a60 -> 0xa49550 -> 0xa4f5f0)
struct NavGenSpanGroupValue_t {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;
    uint64_t m_nFlags;
};
static_assert(sizeof(NavGenSpanGroupValue_t) == 24, "NavGenSpanGroupValue_t size");
static_assert(sizeof(CUtlHashtableEntry<uint64_t, NavGenSpanGroupValue_t>) == 0x24, "0x24 entry size");

template void CUtlHashtable<uint64_t, NavGenSpanGroupValue_t>::BumpEntry(unsigned int);
