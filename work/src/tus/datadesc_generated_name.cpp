// server.dll:0xbff0e0 / client.dll:0xc22cc0 (282 B): joins a class name and a function name into one string that lives as
// long as the module. Every data description with a function table calls it (122 callers in server.dll).
// src: public Source SDK tier1/utlscratchmemory.h (pool), datamap.h (the generated names of DEFINE_FUNCTION entries)
#include <string.h>

#define SOURCE2_SCRATCH_MEMORY_POOL_SDK_CONSTRUCTOR
#include "source2/tier1/utlscratchmemory.h"

// guess: name; the data description sources declare it as FUN_bff0e0 or JoinDataDescNames
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName) {
    static CUtlScratchMemoryPool s_NamePool(1024);

    int nClassNameLen = static_cast<int>(strlen(pszClassName));
    int nFunctionNameLen = static_cast<int>(strlen(pszFunctionName));
    int nTotalLen = nClassNameLen + nFunctionNameLen;
    char* pszName = static_cast<char*>(s_NamePool.AllocAligned(nTotalLen + 1, 1));
    memcpy(pszName, pszClassName, nClassNameLen);
    memcpy(pszName + nClassNameLen, pszFunctionName, nFunctionNameLen);
    pszName[nTotalLen] = 0;
    return pszName;
}
