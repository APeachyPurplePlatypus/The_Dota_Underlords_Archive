// src: disasm (server.dll:0x2088b0..0x2089f1, 321 B, 6 CHAININFO chunks);
//      explicit instantiation of CUtlVector<HashKeyCountEntry_t>::InsertMultipleBefore(int, int)
//      used as the bucket element vector of a CUtlHash table (ctor server.dll:0x1fa530).

#include <stdint.h>

#include "source2/tier1/utlvector.h"

// src: guess - 0x10-byte CUtlHash bucket entry with an 8-byte key and a zero-initialized 32-bit value
struct HashKeyCountEntry_t {
    uint64_t m_nKey;        // +0x00
    uint32_t m_nCount = 0;  // +0x08
};
static_assert(sizeof(HashKeyCountEntry_t) == 0x10, "HashKeyCountEntry_t size");

template int CUtlVector<HashKeyCountEntry_t>::InsertMultipleBefore(int, int);
