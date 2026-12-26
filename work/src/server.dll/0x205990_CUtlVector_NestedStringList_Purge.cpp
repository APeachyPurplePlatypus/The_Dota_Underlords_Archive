// src: disasm (server.dll:0x205990..0x205aa8, 280 B, 5 CHAININFO chunks);
//      explicit instantiation of CUtlVector<NestedStringListEntry_t>::Purge().

#include <stdint.h>

#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

// src: guess - 0x20-byte entry containing an 8-byte key and a CUtlVector<CUtlString> at +0x08
struct NestedStringListEntry_t {
    uint64_t m_nKey;
    CUtlVector<CUtlString> m_vecStrings;
};
static_assert(sizeof(NestedStringListEntry_t) == 0x20, "NestedStringListEntry_t size");

template void CUtlVector<NestedStringListEntry_t>::Purge();
