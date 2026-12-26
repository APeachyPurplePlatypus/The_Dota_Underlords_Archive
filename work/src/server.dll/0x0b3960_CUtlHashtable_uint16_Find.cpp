// src: server.dll:0xb3960 (318 B): Find of a set of 16-bit integers (public SDK tier1/utlhashtable.h; entries of 4 bytes with the
//      16-bit flag word, the default integer hash).
#include <new>
#include <string.h>

#include "../../include/source2/tier1/utlstablehashtable.h"

template UtlHashHandle_t CUtlHashtable<uint16_t>::Find(uint16_t) const;
