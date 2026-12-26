// src: str (`public\tier1\utlvector.h`; server.dll:0x2d7fa0 / client.dll:0x633d10, 199 B x2 = 398 B).
//      ~CUtlVectorFixedGrowable<CUtlString, 8>() calling Purge() + ~CUtlMemoryFixedGrowableKV3().

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

struct CUtlStringDtorView {
    char* m_pString;

    void Purge(); // src: server.dll:0xbdd1b0
    ~CUtlStringDtorView() {
        if (m_pString) {
            Purge();
        }
    }
};
static_assert(sizeof(CUtlStringDtorView) == 0x08, "CUtlStringDtorView size");

typedef CUtlVectorKV3<CUtlStringDtorView, CUtlMemoryFixedGrowableKV3<CUtlStringDtorView, 8>> CUtlVectorFixedGrowableStr8;

void DestroyUtlVectorFixedGrowableStr8(CUtlVectorFixedGrowableStr8* pVec) {
    pVec->~CUtlVectorFixedGrowableStr8();
}
