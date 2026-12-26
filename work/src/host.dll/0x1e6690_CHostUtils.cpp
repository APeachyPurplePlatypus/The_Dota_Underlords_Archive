// src: host/hostutils.cpp (`host.dll:0x1e6650`, `0x1e6690`, `0x1e67d0`, `0x1e6d00`, `0x1e71b0` — CHostUtils)
// Reconstructed Source 2 Translation Unit: host/hostutils.cpp
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, zero extra flags).

#include <string.h>
#include "../../include/source2/host_systems.h"

int CHostUtils::Init() { // src: host.dll:0x1e6650 (62B)
    if (g_pConfigValueRegistryHost) {
        HookUpConfigValuesHost();
    }
    if (g_pCVarHost) {
        ConVar_RegisterHost(0, nullptr);
    }
    InitGenderData();
    return 1;
}

void CHostUtils::FixupGenderedStringForActor(const char* pszModel, const char* pszIn, char* pszOut, int nOutLen) { // src: host.dll:0x1e67d0 (67B)
    uint8_t nGender = GetActorGender(pszModel);
    FixupGenderedString(nGender, pszIn, pszOut, nOutLen);
}

const char* CHostUtils::GetActorGenderString(const char* pszModel) { // src: host.dll:0x1e6d00 (29B)
    return g_pszGenderTokens[GetActorGender(pszModel)];
}

void CHostUtils::FixupGenderedString(uint8_t eGender, const char* pszIn, char* pszOut, int nOutLen) { // src: host.dll:0x1e6690 (311B)
    _V_strncpy(pszOut, pszIn, nOutLen);
    const char* pFound = V_stristr_fast(pszIn, "$gender");
    if (!pFound || eGender == 0) {
        return;
    }
    int nOffset = static_cast<int>(pFound - pszIn);
    char szPrefix[256];
    char szSuffix[256];
    memset(szPrefix, 0, sizeof(szPrefix));
    memset(szSuffix, 0, sizeof(szSuffix));

    char* pDst = szPrefix;
    int nSkip = 7;
    int nPos = 0;
    int nCopied = 0;
    const char* pCur = pszIn;
    while (*pCur) {
        if (nPos == nOffset) {
            while (--nSkip >= 0) {
                ++pCur;
            }
            *pDst = '\0';
            pDst = szSuffix;
        } else {
            if (nCopied >= 256) {
                ++pCur;
            } else {
                *pDst++ = *pCur++;
                ++nCopied;
            }
        }
        ++nPos;
    }
    *pDst = '\0';
    V_snprintf(pszOut, nOutLen, "%s%s%s", szPrefix, g_pszGenderTokens[eGender], szSuffix);
}

void* CHostUtils::GetFootstepSurfaceData(const char* pszName) { // src: host.dll:0x1e71b0 (125B)
    bool bNotFound = false;
    FootstepSurfaceEntry_t* pEntry = FindFootstepEntry(pszName, &bNotFound);
    if (bNotFound) {
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, 2)) {
            LoggingSystem_Log(LOG_GENERAL, 2, "Entry %s was not found in surfaceproperties_footsteps.txt\n", pszName);
        }
    }
    if (pEntry) {
        return &pEntry->m_SurfaceData;
    }
    return nullptr;
}
