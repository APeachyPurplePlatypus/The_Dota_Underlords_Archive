// src: verified against client.dll:0xc13140, 0xaf3040, 0xaf3df0, 0xbf8690.
// Canonical recipe: 14.29.30037 --profile valve -- /Iwork/include.

#include "include/tier1_vector_dispatch_ops.h"

// 2. SeekWin32File (client:0xc13140, 3ch 150 B)
uint32_t SeekWin32File(void* hFile, int64_t nDistance, int32_t nWhence, int64_t* pNewPosition) {
    uint32_t dwMethod;
    switch (nWhence) {
    case 0:
        dwMethod = 0;
        break;
    case 1:
        dwMethod = 1;
        break;
    case 2:
        dwMethod = 2;
        break;
    default:
        return 87u;
    }
    int32_t nHigh = static_cast<int32_t>(nDistance >> 32);
    uint32_t dwLow = SetFilePointer(hFile, static_cast<int32_t>(nDistance), &nHigh, dwMethod);
    if (dwLow == 0xFFFFFFFFu && GetLastError() != 0u) {
        return GetLastError();
    }
    if (pNewPosition) {
        *pNewPosition = (static_cast<int64_t>(nHigh) << 32) | static_cast<int64_t>(dwLow);
    }
    return 0u;
}

// 3. CDmxSchemaBufferBinding::CopyPayloadFrom (client:0xaf3040, 3ch 112 B)
void CDmxSchemaBufferBinding::CopyPayloadFrom(const CDmxSchemaBufferBinding& other) {
    CDmxLayoutHandle* pHandle = m_pLayoutHandle;
    if (!pHandle || pHandle != other.m_pLayoutHandle) {
        return;
    }
    void* pLayout = pHandle->m_pLayout;
    int32_t nTotalBytes = GetDmxLayoutTotalBytes(pLayout);
    int32_t nHeaderBlocks = GetDmxLayoutHeaderBlocks(pLayout, 0);
    int32_t nOffset = nHeaderBlocks << 5;
    memcpy(m_pBuffer + nOffset, other.m_pBuffer + nOffset, nTotalBytes - nOffset);
}

// 4. CDmxSchemaBindingState::RefreshPayloadFlag (client:0xaf3df0, 3ch 148 B)
void CDmxSchemaBindingState::RefreshPayloadFlag(CDmxLayoutHandle* const& pHandle) {
    if (m_pLayoutHandle != pHandle || !m_bBound || !m_pPrimaryBuffer || !m_pSecondaryBuffer) {
        CDmxLayoutHandle* pLocal = pHandle;
        BindLayoutHandle(pLocal);
    }
    CDmxLayoutHandle* pCurrent = m_pLayoutHandle;
    if (pCurrent && pCurrent->m_pLayout) {
        void* pLayout = pCurrent->m_pLayout;
        int32_t nTotalBytes = GetDmxLayoutTotalBytes(pLayout);
        int32_t nHeaderBlocks = GetDmxLayoutHeaderBlocks(pLayout, 0);
        m_bHasPayload = (nTotalBytes - (nHeaderBlocks << 5)) > 0;
    } else {
        m_bHasPayload = false;
    }
}

// 5. CUtlStringTailOps::UnqualifiedFilename (client:0xbf8690, 3ch 175 B)
CUtlString CUtlStringTailOps::UnqualifiedFilename() const {
    const char* pBase = V_UnqualifiedFileName(Get());
    CUtlString result;
    if (pBase) {
        int32_t nLen = static_cast<int32_t>(strlen(pBase));
        if (nLen > 0) {
            CMemAllocSystemInitialize();
            uint32_t uLen = static_cast<uint32_t>(nLen);
            char* pBuf = result.m_pString
                ? static_cast<char*>(g_pMemAlloc->Realloc(result.m_pString, uLen + 1u))
                : static_cast<char*>(g_pMemAlloc->Alloc(uLen + 1u));
            result.m_pString = pBuf;
            pBuf[uLen] = '\0';
            memcpy(pBuf, pBase, static_cast<size_t>(nLen));
        }
    }
    return result;
}
