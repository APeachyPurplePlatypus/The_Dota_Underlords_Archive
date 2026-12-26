// src: disasm (server.dll:0x208a00..0x208b4b, 331 B, 6 CHAININFO chunks);
//      explicit instantiation of CUtlVector<HashKeyVectorEntry_t>::InsertMultipleBefore(int, int)
//      used as the bucket element vector of a CUtlHash table (ctor server.dll:0x1fa6b0).

#include <stdint.h>

#include "source2/tier1/utlvector.h"

// src: guess - 0x20-byte CUtlHash bucket entry with an 8-byte key and a CUtlVector<uint32_t> at +0x08
struct HashKeyVectorEntry_t {
    uint64_t m_nKey;                  // +0x00
    CUtlVector<uint32_t> m_vecValues; // +0x08
};
static_assert(sizeof(HashKeyVectorEntry_t) == 0x20, "HashKeyVectorEntry_t size");

template int CUtlVector<HashKeyVectorEntry_t>::InsertMultipleBefore(int, int);
