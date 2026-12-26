// src: guess - reads KV3 binary v1 value type byte and optional flag byte from CUtlBuffer
//      (server.dll:0xb6ba60, client.dll:0xab8880, host.dll:0x28abe0; 271 B, 3-chunk; kv3lib).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include "source2/tier1/utlbuffer_inlines.h"
#include "source2/tier1/kv3.h"

static inline bool CheckRemainingSigned(CKV3BinaryUnserializerV1* pSelf, int nBytes) {
    if (pSelf->m_pBuf->GetBytesRemaining() < nBytes) {
        if (pSelf->m_pError) {
            *pSelf->m_pError = "Unexpected end of file";
        }
        return false;
    }
    return true;
}

int KV3BinaryV1_ReadType(CKV3BinaryUnserializerV1* pSelf, uint16_t* pOutFlags) {
    if (!CheckRemainingSigned(pSelf, 1)) {
        return 0;
    }

    uint8_t nType = pSelf->m_pBuf->GetUnsignedChar();
    if (nType & 0x80) {
        if (!CheckRemainingSigned(pSelf, 1)) {
            return 0;
        }
        *pOutFlags = pSelf->m_pBuf->GetUnsignedChar();
    } else {
        *pOutFlags = 0;
    }
    return nType & ~0x80;
}
