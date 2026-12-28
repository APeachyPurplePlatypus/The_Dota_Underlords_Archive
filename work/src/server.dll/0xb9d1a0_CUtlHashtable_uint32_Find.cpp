// src: server.dll:0xb9d1a0 / client.dll:0xaebb80 (227 B x2 = 454 B):
//      CUtlHashtable<uint32_t, int32_t>::Find (public SDK tier1/utlhashtable.h;
//      12-byte entries with 32-bit flag word and Mix32HashFunctor; called from server.dll:0xb9f260).
#include "source2/tier1/utlstablehashtable.h"

template UtlHashHandle_t CUtlHashtable<uint32_t, int32_t>::Find(uint32_t) const;
