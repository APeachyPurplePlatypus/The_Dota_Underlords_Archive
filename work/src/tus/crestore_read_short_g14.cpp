// src: RTTI (.?AVCRestore@@);
//      disasm server.dll:0x73d7f0 / client.dll:0x6fce40 (92 B x2, Track B legacy src=None rebinds).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/crestore_read_short_g14.h"

static inline void ReadShortInto(CSaveRestoreBufferCursor* pData, uint16_t* pValue) {
    if (!pData) {
        return;
    }
    int32_t nBufSize = pData->m_nBufferSize;
    int32_t nSize = pData->m_nSize;
    int32_t nRemaining = nBufSize - nSize;
    if (nRemaining == 0) {
        return;
    }
    if (nRemaining < 2) {
        pData->m_nSize = nBufSize;
        Warning("Restore underflow!\n");
        return;
    }
    const uint16_t* pWord = static_cast<const uint16_t*>(static_cast<const void*>(pData->m_pCurrentData));
    *pValue = *pWord;
    pData->m_pCurrentData += 2;
    pData->m_nSize = nSize + 2;
}

uint16_t CRestoreShortReader::ReadShort() {
    uint16_t nResult = 0;
    ReadShortInto(static_cast<CSaveRestoreBufferCursor*>(m_pSaveData), &nResult);
    return nResult;
}
