// src: public Source SDK tier1/utlhashtable.h (CUtlHashtable::DoInsert, CUtlHashtable::DoRemove);
//      disasm server.dll:0xa493f0 (343 B, 3 chunks; calls DoRealloc 0xa4f760 and BumpEntry 0xa4fa40),
//      server.dll:0xa49820 (381 B, 3 chunks),
//      server.dll:0xa4a730 (522 B, 4 chunks, 0 relocs).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include <stdint.h>
#include <string.h>

#include "source2/tier1/utlstablehashtable.h"

// src: disasm server.dll:0xa204be -> 0xa493f0 -> 0xa4fa40; 40-byte zero-initialized entry value (0x34 entry size).
// guess: struct and field names.
struct NavGenEdgeGroupValueInit_t {
    void* m_pPrimary;
    int32_t m_nPrimaryCount;
    int32_t m_nPrimaryCapacity;
    void* m_pSecondary;
    int32_t m_nSecondaryCount;
    int32_t m_nSecondaryCapacity;
    uint64_t m_nMask;

    NavGenEdgeGroupValueInit_t() {
        memset(this, 0, sizeof(*this));
    }
};
static_assert(sizeof(NavGenEdgeGroupValueInit_t) == 40, "NavGenEdgeGroupValueInit_t size");
static_assert(sizeof(CUtlHashtableEntry<uint64_t, NavGenEdgeGroupValueInit_t>) == 0x34, "0x34 entry size");

// src: disasm server.dll:0xa20a60 -> 0xa49550 / 0xa4a730; 20-byte 4-byte-aligned span value (0x24 entry size).
// guess: struct and field names (matches 0xa49550_CUtlHashtable_NavSpan_DoInsert.cpp).
struct NavGenSpanValue_t {
    int32_t m_nFirst;
    int32_t m_nCount;
    int32_t m_nStart;
    int32_t m_nEnd;
    int32_t m_nFlags;
};
static_assert(sizeof(NavGenSpanValue_t) == 20, "NavGenSpanValue_t size");
static_assert(sizeof(CUtlHashtableEntry<uint64_t, NavGenSpanValue_t>) == 0x24, "0x24 entry size");

// server.dll:0xa493f0 (343 B, 3 chunks)
template UtlHashHandle_t CUtlHashtable<uint64_t, NavGenEdgeGroupValueInit_t>::DoInsert<uint64_t>(uint64_t, unsigned int);

// server.dll:0xa49820 (381 B, 3 chunks)
template UtlHashHandle_t CUtlHashtable<uint64_t, uint64_t>::DoInsert<uint64_t, uint64_t>(uint64_t, uint64_t, unsigned int, bool*);

// server.dll:0xa4a730 (522 B, 4 chunks)
template int CUtlHashtable<uint64_t, NavGenSpanValue_t>::DoRemove<uint64_t>(uint64_t, unsigned int);
