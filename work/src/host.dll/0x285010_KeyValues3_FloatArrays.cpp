// src: host.dll:0x281fe0, 0x283190, 0x285010, 0x2852b0, 0x2854d0 (KeyValues3 float/double array setters, external string setter, and LoadKV3 dispatcher, 3-DLL shared, MSVC 14.29.30037 /Ob3)
// Source 2 Tier1 KeyValues3 SetFloatArray, SetFloatArrayFromString, SetDoubleFromString, SetStringExternal, and LoadKV3 buffer format dispatcher.

#include "kv3_core_common.h"

extern "C" {
__declspec(dllimport) double V_atofloat64(const char* str);
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
__declspec(dllimport) int _V_strncmp(const char* s1, const char* s2, int count);
}

void KeyValues3::SetFloatArray(int nCount, const float* pFloats) {
    if (nCount < 32) {
        double* pDoubles = new double[nCount];
        for (int i = 0; i < nCount; ++i) {
            pDoubles[i] = (double)pFloats[i];
        }
        SetPackedDoubleArray(nCount, pDoubles, 2);
    } else {
        SetArrayLengthInline(nCount, 1);
        ArrayIter it = GetArrayIter();
        const float* pCur = pFloats;
        KeyValues3* pElem;
        while (it.GetCurrent(pElem)) {
            pElem->SetFloatInline(*pCur++);
            it.Advance();
        }
    }
}

bool KeyValues3::SetFloatArrayFromString(int nCount, const char* pszVal) {
    CUtlStringList vecStrings(pszVal, " ");
    int nTokens = vecStrings.Count();
    SetArrayLengthInline(nCount, 1);
    for (int i = 0; i < nCount; ++i) {
        if (i < nTokens) {
            char** ppStrings = vecStrings.m_pMemory;
            KeyValues3* pElem = GetArrayElement(i);
            const char* pszTok = ppStrings[i];
            double flVal = 0.0;
            if (!TryParseDouble(pszTok, &flVal)) {
                flVal = V_atofloat64(pszTok);
            }
            pElem->SetDoubleInline(flVal);
        } else {
            GetArrayElement(i)->SetDoubleInline(0.0);
        }
    }
    return nTokens == nCount;
}

void KeyValues3::SetDoubleFromString(const char* pszVal) {
    double flVal = 0.0;
    if (!TryParseDouble(pszVal, &flVal)) {
        flVal = V_atofloat64(pszVal);
    }
    SetDoubleInline(flVal);
}

void KeyValues3::SetStringExternal(const char* pszVal) {
    if ((int)strlen(pszVal) <= 7) {
        SetTypeEx(0x16);
        _V_strncpy(m_szShortString, pszVal, 8);
    } else {
        SetTypeEx(0x26);
        m_nValue = (uint64_t)pszVal;
    }
}

bool LoadKV3(KeyValues3* pOut, CUtlString* pErr, CUtlBuffer* pBuf, const char* pszName, uint64_t nFlags) {
    if (pErr) {
        *pErr = "";
    }
    int nGet = pBuf->m_nGet;
    int nBytes = pBuf->m_nMaxPut - nGet;
    if (nBytes <= 0 || !pBuf->m_Memory.m_pMemory) {
        if (pErr) {
            *pErr = "No Buffer";
        }
        return false;
    }
    const char* pData = (const char*)pBuf->m_Memory.m_pMemory + nGet;
    bool bOk;
    if (IsKV3BinaryV1(pData, nBytes, 0)) {
        bOk = LoadKV3BinaryV1(pOut, pErr, pBuf, pszName, nFlags);
    } else if (IsKV3BinaryV2(pData, nBytes, 0)) {
        bOk = LoadKV3BinaryV2(pOut, pErr, pBuf, pszName, nFlags);
    } else {
        bool bIsText = false;
        if (pData) {
            char szHeader[] = "<!-- schema ";
            size_t nCmp = (size_t)nBytes < sizeof(szHeader) - 1 ? (size_t)nBytes : sizeof(szHeader) - 1;
            bIsText = (_V_strncmp(pData, szHeader, (int)nCmp) == 0);
        }
        if (bIsText) {
            bOk = LoadKV3TextSchema(pOut, pErr, pBuf, pszName, nFlags);
        } else if (IsKV3TextLegacy(pData, nBytes, 0)) {
            bOk = LoadKV3TextLegacy(pOut, pErr, (const char*)pBuf->m_Memory.m_pMemory, pszName, nFlags);
        } else {
            if (pErr) {
                *pErr = "Unable to determine buffer encoding.";
            }
            bOk = false;
        }
    }
    if (!bOk) {
        pOut->SetTypeEx(1);
    }
    return bOk;
}
