// src: RTTI (.?AVCNavGeneratorAAQuad@@ in server.dll:0xa15220 caller of 0xa49ae0 -> 0xa4d870);
//      public Source SDK tier1/utlhashtable.h (CUtlHashtable::BumpEntry, DoInsertUnconstructed).
// Reconstructed Source 2 server CUtlHashtable instantiations for 40-byte (0x2c entry) and 48-byte (0x34 entry) KV tables.

#include <new>
#include <string.h>

#include "source2/tier1/utlstablehashtable.h"

// src: guess - 32-byte 8-byte-aligned value struct in CNavGeneratorAAQuad (+0xa0 hashtable, server.dll:0xa15220, 0xa49ae0)
struct NavGenAAQuadCellValue_t {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;
    void* m_pAuxData;
    int32_t m_nAuxCount;
    int32_t m_nAuxFlags;
};
static_assert(sizeof(NavGenAAQuadCellValue_t) == 32, "NavGenAAQuadCellValue_t size");
static_assert(sizeof(CUtlHashtableEntry<uint32_t, NavGenAAQuadCellValue_t>) == 0x2c, "0x2c entry size");

// src: guess - 40-byte 8-byte-aligned value struct in nav generation hashtable (server.dll:0xa204be -> 0xa493f0 -> 0xa4fa40)
struct NavGenEdgeGroupValue_t {
    void* m_pPrimary;
    int32_t m_nPrimaryCount;
    int32_t m_nPrimaryCapacity;
    void* m_pSecondary;
    int32_t m_nSecondaryCount;
    int32_t m_nSecondaryCapacity;
    uint64_t m_nMask;
};
static_assert(sizeof(NavGenEdgeGroupValue_t) == 40, "NavGenEdgeGroupValue_t size");
static_assert(sizeof(CUtlHashtableEntry<uint64_t, NavGenEdgeGroupValue_t>) == 0x34, "0x34 entry size");

template void CUtlHashtable<uint32_t, NavGenAAQuadCellValue_t>::BumpEntry(unsigned int);
template void CUtlHashtable<uint64_t, NavGenEdgeGroupValue_t>::BumpEntry(unsigned int);
