// src: host.dll:0x282bb0 / server.dll:0xb60770 / client.dll:0xaad090 (KeyValues3::SetPackedInt32Array, 3-DLL, 550 B x 3 = +1,650 B)
// src: guess - Source 2 Tier1 KeyValues3 packed int32 array setter with inline (<32) and expanded array paths.

#include "kv3_core_common.h"

struct KV3PackedInt32 : KeyValues3 {
    void SetInt32Inline(int32_t nVal) {
        SetTypeEx(3);
        m_nInt64 = (int64_t)nVal;
    }

    void SetPackedInt32Array(int nCount, int32_t* pData, int nOwnership);
};

void KV3PackedInt32::SetPackedInt32Array(int nCount, int32_t* pData, int nOwnership) {
    if (nCount < 32) {
        SetTypeEx(0x58);
        m_nArraySubType = (uint64_t)nCount;
        if (nOwnership == 0) {
            m_bHasMeta = 0;
            m_nValue = (uint64_t)pData;
        } else if (nOwnership == 2) {
            m_bHasMeta = 1;
            m_nValue = (uint64_t)pData;
        } else {
            int32_t* pCopy = new int32_t[nCount];
            memcpy(pCopy, pData, (size_t)nCount * sizeof(int32_t));
            m_bHasMeta = 1;
            pData = pCopy;
            m_nValue = (uint64_t)pData;
        }
    } else {
        SetArrayLengthInline(nCount, 3);
        ArrayIter it = GetArrayIter();
        it.m_nIndex = 0;
        const int32_t* pCur = pData;
        KeyValues3* pElem;
        while (it.GetCurrent(pElem)) {
            ((KV3PackedInt32*)pElem)->SetInt32Inline(*pCur++);
            it.Advance();
        }
        if (nOwnership == 2) {
            delete[] pData;
        }
    }
}
