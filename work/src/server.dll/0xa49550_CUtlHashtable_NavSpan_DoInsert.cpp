// src: public Source SDK tier1/utlhashtable.h (CUtlHashtable::DoInsert);
//      disasm (server.dll:0xa49550..0xa496c4, 372 B in 3 CHAININFO chunks; calls DoRealloc 0xa4f300 and BumpEntry 0xa4f5f0).
// Reconstructed Source 2 server CUtlHashtable::DoInsert instantiation for 0x24-byte nav generation span hashtable entries.

#include <new>
#include <string.h>

#include "source2/tier1/utlstablehashtable.h"

// src: guess - 20-byte 4-byte-aligned value struct in nav generation span hashtable (server.dll:0xa20a60 -> 0xa49550 -> 0xa4f5f0)
struct NavGenSpanValue_t {
    int32_t m_nFirst;
    int32_t m_nCount;
    int32_t m_nStart;
    int32_t m_nEnd;
    int32_t m_nFlags;
};
static_assert(sizeof(NavGenSpanValue_t) == 20, "NavGenSpanValue_t size");
static_assert(sizeof(CUtlHashtableEntry<uint64_t, NavGenSpanValue_t>) == 0x24, "0x24 entry size");

class CNavSpanHashtable : public CUtlHashtable<uint64_t, NavGenSpanValue_t> {
public:
    handle_t DoInsert(uint64_t key, const NavGenSpanValue_t& val, unsigned int h);
};

CNavSpanHashtable::handle_t CNavSpanHashtable::DoInsert(uint64_t key, const NavGenSpanValue_t& val, unsigned int h) {
    handle_t existing = DoLookup<uint64_t>(key, h);
    if (existing != InvalidHandle()) {
        return existing;
    }
    handle_t idx = static_cast<handle_t>(DoInsertUnconstructed(h, true));
    new (m_table[idx].Raw()) KVPair(key, val);
    return idx;
}
