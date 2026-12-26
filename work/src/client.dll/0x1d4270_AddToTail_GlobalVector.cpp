// src: FUN_001d4270; appends one 8-byte element to a file-scope CUtlVector (data object at client.dll 0x1147c08)
// and returns its index. Element type and owner are not recovered.
#include <stdint.h>
#include "../../include/source2/tier1/utlvector.h"

extern CUtlVector<uint64_t> g_unk_01147c08;

int FUN_001d4270(void* pUnused, const uint64_t* pSrc) {
    return g_unk_01147c08.AddToTail(*pSrc);
}
