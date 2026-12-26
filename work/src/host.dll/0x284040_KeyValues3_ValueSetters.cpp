// src: host.dll:0x27dbe0, 0x284040, 0x284ca0, 0x284df0, 0x284e40, 0x284ea0, 0x284fb0, 0x285570, 0x2855d0, 0x285770, 0x285880 (KeyValues3 leaf value setters & array resize, 3-DLL shared, MSVC 14.29.30037 /Ob3)
// Source 2 Tier1 KeyValues3 scalar/blob/string/null value setters, constructor, and array cluster length resizing.

#include "kv3_core_common.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
__declspec(dllimport) int V_atoi(const char* str);
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
}

void KeyValues3::SetArrayLengthImpl(CKV3Array* pArray, int nNewLen, uint8_t eDefaultTypeEx) {
    int nOldLen = pArray->m_vecElements.Count();
    for (int i = nNewLen; i < nOldLen; ++i) {
        KeyValues3* pVal = pArray->m_vecElements[i];
        CKeyValues3Context* pCtx = nullptr;
        if (!m_bStandalone) {
            CKV3ValueCluster* pCluster = (CKV3ValueCluster*)(this - (m_nClusterIndex + 1));
            if (pCluster) {
                pCtx = pCluster->m_pContext;
            }
        }
        if (pCtx) {
            pCtx->FreeValueFromCluster(pVal, &pCtx->m_InlineCluster, &pCtx->m_vecClusters, &pCtx->m_pActiveCluster);
        } else {
            delete pVal;
        }
    }
    pArray->m_vecElements.SetCount(nNewLen);
    for (int i = nOldLen; i < nNewLen; ++i) {
        CKeyValues3Context* pCtx = nullptr;
        if (!m_bStandalone) {
            CKV3ValueCluster* pCluster = (CKV3ValueCluster*)(this - (m_nClusterIndex + 1));
            if (pCluster) {
                pCtx = pCluster->m_pContext;
            }
        }
        KeyValues3* pVal;
        if (pCtx) {
            uint8_t eType = eDefaultTypeEx;
            pVal = pCtx->AllocValueFromPool(&pCtx->m_pActiveCluster, &pCtx->m_vecClusters, &eType);
        } else {
            pVal = new KeyValues3(eDefaultTypeEx);
        }
        pArray->m_vecElements[i] = pVal;
    }
}

void KeyValues3::SetBinaryBlob(const void* pData, int nBytes) {
    SetTypeEx(7);
    if (nBytes == 0) {
        m_nValue = 0;
    } else {
        size_t nSize = (size_t)nBytes;
        uint64_t* pBuf = (uint64_t*)g_pMemAlloc->Alloc(nSize + 8);
        *pBuf = nSize;
        memmove(pBuf + 1, pData, nSize);
        m_nValue = (uint64_t)pBuf;
    }
}

void KeyValues3::SetToNull() {
    SetTypeEx(1);
}

void KeyValues3::SetBool(bool bVal) {
    SetBoolInline(bVal);
}

void KeyValues3::SetBoolFromString(const char* pszVal) {
    if (V_stricmp_fast(pszVal, "true") == 0) {
        SetBoolInline(true);
    } else if (V_stricmp_fast(pszVal, "false") == 0) {
        SetBoolInline(false);
    } else {
        SetBoolInline(V_atoi(pszVal) != 0);
    }
}

void KeyValues3::SetDouble(double flVal) {
    SetTypeEx(5);
    m_flDouble = flVal;
}

void KeyValues3::SetInt64(int64_t nVal) {
    SetTypeEx(3);
    m_nValue = (uint64_t)nVal;
}

void KeyValues3::SetInt(int nVal) {
    SetTypeEx(3);
    m_nValue = (uint64_t)(int64_t)nVal;
}

void KeyValues3::SetString(const char* pszVal) {
    const char* psz = pszVal ? pszVal : "";
    if ((int)strlen(psz) <= 7) {
        SetTypeEx(0x16);
        _V_strncpy(m_szShortString, psz, 8);
    } else {
        SetTypeEx(6);
        char* pCopy = nullptr;
        if (psz) {
            int nLen = (int)strlen(psz);
            pCopy = (char*)g_pMemAlloc->Alloc((size_t)nLen + 1);
            strcpy(pCopy, psz);
        }
        m_nValue = (uint64_t)pCopy;
    }
}

void KeyValues3::SetUInt64(uint64_t nVal) {
    SetTypeEx(4);
    m_nValue = nVal;
}
