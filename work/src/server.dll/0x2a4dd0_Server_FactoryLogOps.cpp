// src: disasm server.dll:0x2a4dd0 (141 B), 0x34d3e0 (141 B), 0x0ade20 (70 B), 0x094a70 (32 B);
//      RTTI (.?AVCModifierFactoryDictionary@@, .?AVCTalentFactoryDictionary@@);
//      imp:tier0.dll!_V_strncpy, imp:tier0.dll!V_strlower_fast, imp:tier0.dll!Warning,
//      imp:tier0.dll!Plat_IsInDebugSession, imp:tier0.dll!V_stricmp_fast, imp:tier0.dll!Plat_GetEnv.

#include "source2/server_factory_log_ops.h"

void CModifierFactoryDictionary::InstallFactory(IModifierFactory* pFactory, const char* pClassName) {
    UtlStringMap_InsertModifierFactory(&m_Factories, pClassName, &pFactory);
    char szLower[256];
    _V_strncpy(szLower, pClassName, sizeof(szLower));
    V_strlower_fast(szLower);
    if (strcmp(szLower, pClassName) != 0) {
        Warning(
            "Modifier name %s is not lowercase.\n\tBecause CModifierFactoryDictionary is case sensitive, you have probably introduced a bug.\n",
            pClassName);
        if (Plat_IsInDebugSession(0)) {
            __debugbreak();
        }
    }
}

void CTalentFactoryDictionary::InstallFactory(ITalentFactory* pFactory, const char* pClassName) {
    UtlStringMap_InsertTalentFactory(&m_Factories, pClassName, &pFactory);
    char szLower[256];
    _V_strncpy(szLower, pClassName, sizeof(szLower));
    V_strlower_fast(szLower);
    if (strcmp(szLower, pClassName) != 0) {
        Warning(
            "Talent name %s is not lowercase.\n\tBecause CTalentFactoryDictionary is case sensitive, you have probably introduced a bug.\n",
            pClassName);
        if (Plat_IsInDebugSession(0)) {
            __debugbreak();
        }
    }
}

void InitTrackStringTokensEnv() {
    g_bTrackStringTokens = (Plat_GetEnv("UPDATE_STRING_TOKEN_DATABASE") != nullptr);
}

bool CompareStringKeyPair(const CStringKeyPair* pLeft, const CStringKeyPair* pRight) {
    if (pLeft->m_nPriority < pRight->m_nPriority) {
        return true;
    }
    return V_stricmp_fast(pLeft->m_pszName ? pLeft->m_pszName : "", pRight->m_pszName ? pRight->m_pszName : "") < 0;
}
