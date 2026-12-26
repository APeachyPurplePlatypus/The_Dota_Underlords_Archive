// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier0\tslist.h`
//      disasm server.dll:0x781c10 / client.dll:0x2f66d0 (CTSListBase::CTSListBase, 3 ch x2, 207 B x2),
//             server.dll:0x728570 / client.dll:0x2abc10 (CTSQueue<CFunctor*, 0>::CTSQueue, 272 B x2);
//      reads frozen source2/tier1/utlmemory.h and source2/tier0_memalloc.h read-only.
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include <emmintrin.h>
#include "source2/tier0_tslist_g13.h"

CTSListBase::CTSListBase() { // src: server.dll:0x781c10, client.dll:0x2f66d0 (3 ch, 207 B)
    union {
        const void* p;
        size_t addr;
    } u;
    u.p = this;
    if ((u.addr & 0x0f) != 0) {
        UTL_ERROR(TIER0_PATH "tslist.h", 0x76, "CTSListBase::CTSListBase", "CTSListBase: Misaligned list\n");
    }
    _mm_storeu_si128(static_cast<__m128i*>(static_cast<void*>(&m_Head)), _mm_setzero_si128());
}
