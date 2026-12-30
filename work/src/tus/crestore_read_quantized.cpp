// src: RTTI (.?AVCRestore@@ in server.dll & client.dll);
//      disasm server.dll:0x73eb40 / client.dll:0x6fe190 (ReadNetworkedQuantizedFloat, 1660 B x 2);
//      str "Restore underflow!\n"; imp vstdlib.dll!GetQuantizedFloatEncoderByIndex.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif

#include "source2/crestore_g11.h"
#include "source2/entity2saverestore.h"
#include "source2/networked_quantized_float.h"

// Legacy 8-byte layout of CNetworkedQuantizedFloat prior to adding m_pszName;
// src: server.dll:0x73ed89..0x73ef90, 0x772430 (InsertMultipleBefore); guess: name
struct OldNetworkedQuantizedFloat_t {
    float m_flValue = 0.0f;       // +0x00
    uint16_t m_nEncoder = 0xffff; // +0x04
    bool m_bRegistered = false;   // +0x06
    operator float() const { return m_flValue; }
};
static_assert(sizeof(OldNetworkedQuantizedFloat_t) == 8, "OldNetworkedQuantizedFloat_t size");
static_assert(alignof(OldNetworkedQuantizedFloat_t) == 4, "OldNetworkedQuantizedFloat_t align");

static inline void RestoreQuantizedBufferReadBytes(CSaveRestoreData* pData, void* pOutput, int32_t nSize) {
    if (!pData)
        return;
    int32_t nAvail = pData->m_nBufferSize - pData->m_nSize;
    if (nAvail == 0)
        return;
    if (nSize > nAvail) {
        pData->m_nSize = pData->m_nBufferSize;
        Warning("Restore underflow!\n");
        return;
    }
    if (pOutput)
        memcpy(pOutput, pData->m_pCurrentData, static_cast<size_t>(nSize));
    pData->m_pCurrentData += nSize;
    pData->m_nSize += nSize;
}

template <typename T>
int32_t CRestore::ReadBasicArray(T* pValue, int32_t nCount, int32_t nBytes) {
    int32_t nReadBytes = nCount * static_cast<int32_t>(sizeof(T));
    if (nBytes) {
        nReadBytes = (nReadBytes < nBytes) ? nReadBytes : nBytes;
    }
    RestoreQuantizedBufferReadBytes(static_cast<CSaveRestoreData*>(m_pSaveData), pValue, nReadBytes);
    if (nReadBytes < nBytes) {
        RestoreQuantizedBufferReadBytes(static_cast<CSaveRestoreData*>(m_pSaveData), nullptr, nBytes - nReadBytes);
    }
    return static_cast<int32_t>(static_cast<size_t>(nReadBytes) / sizeof(T));
}

template <typename TSrc>
static inline int32_t ReadQuantizedFloatArray(CRestore* pRestore, CNetworkedQuantizedFloat* pDest, int32_t nCount, int32_t nBytes) {
    CUtlVectorFixedGrowable<TSrc, 16> temp;
    temp.SetCountNonDestructively(nCount);
    int32_t nRead = pRestore->ReadBasicArray(temp.Base(), nCount, nBytes);
    for (int32_t i = 0; i < temp.Count(); ++i) {
        pDest[i].Set(temp[i]);
    }
    return nRead;
}

// server.dll:0x73eb40, client.dll:0x6fe190 (1660 B)
int32_t CRestore::ReadNetworkedQuantizedFloat(const char* pname, void* pValue, int32_t nCount, int32_t nBytes) {
    CNetworkedQuantizedFloat* pDest = static_cast<CNetworkedQuantizedFloat*>(pValue);
    if (nBytes >= nCount * sizeof(CNetworkedQuantizedFloat)) {
        return ReadQuantizedFloatArray<CNetworkedQuantizedFloat>(this, pDest, nCount, nBytes);
    } else if (nBytes >= nCount * sizeof(OldNetworkedQuantizedFloat_t)) {
        return ReadQuantizedFloatArray<OldNetworkedQuantizedFloat_t>(this, pDest, nCount, nBytes);
    } else {
        return ReadQuantizedFloatArray<float>(this, pDest, nCount, nBytes);
    }
}
