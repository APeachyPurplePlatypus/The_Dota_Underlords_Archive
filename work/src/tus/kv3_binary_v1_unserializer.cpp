// src: host.dll:0x2899a0 (CKV3BinaryUnserializerV1::ReadAndUnserializeValue, 320 B 3-chunk, 3-DLL shared)
// Source 2 Tier1 kv3lib binary v1 value unserializer dispatch.

#include "source2/tier1/utlbuffer_inlines.h"
#include "source2/tier1/kv3.h"

inline bool CKV3BinaryUnserializerV1::CheckRemainingSigned(int nBytes) {
    if (m_pBuf->GetBytesRemaining() < nBytes) {
        if (m_pError) {
            *m_pError = "Unexpected end of file";
        }
        return false;
    }
    return true;
}

inline int CKV3BinaryUnserializerV1::ReadType(uint16_t* pOutFlags) {
    if (!CheckRemainingSigned(1)) {
        return 0;
    }
    uint8_t nType = m_pBuf->GetUnsignedChar();
    if (nType & 0x80) {
        if (!CheckRemainingSigned(1)) {
            return 0;
        }
        *pOutFlags = m_pBuf->GetUnsignedChar();
    } else {
        *pOutFlags = 0;
    }
    return nType & ~0x80;
}

bool CKV3BinaryUnserializerV1::ReadAndUnserializeValue(KeyValues3* pOut) {
    uint16_t nFlags;
    int nType = ReadType(&nFlags);
    if (nType == 0) {
        return false;
    }
    pOut->m_nFlags = nFlags;
    return UnserializeValue(nType, pOut);
}
