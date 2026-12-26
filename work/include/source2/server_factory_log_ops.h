#pragma once
// src: disasm server.dll:0x2a4dd0 (CModifierFactoryDictionary::InstallFactory),
//             0x34d3e0 (CTalentFactoryDictionary::InstallFactory),
//             0x0ade20 (CompareStringKeyPair),
//             0x094a70 (InitTrackStringTokensEnv);
//      str "Modifier name %s is not lowercase.\n\tBecause CModifierFactoryDictionary is case sensitive, you have probably introduced a bug.\n" @ 0xdadb70,
//          "Talent name %s is not lowercase.\n\tBecause CTalentFactoryDictionary is case sensitive, you have probably introduced a bug.\n" @ 0xdfe9d0,
//          "UPDATE_STRING_TOKEN_DATABASE" @ 0xc7bb50;
//      imp:tier0.dll!_V_strncpy, imp:tier0.dll!V_strlower_fast, imp:tier0.dll!Warning,
//      imp:tier0.dll!Plat_IsInDebugSession, imp:tier0.dll!V_stricmp_fast, imp:tier0.dll!Plat_GetEnv.
// Reuses frozen source2/modifier_factory_dictionary.h read-only.

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/modifier_factory_dictionary.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
__declspec(dllimport) char* V_strlower_fast(char* pStr);
__declspec(dllimport) void Warning(const char* pMsg, ...);
__declspec(dllimport) int Plat_IsInDebugSession(int);
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
__declspec(dllimport) const char* Plat_GetEnv(const char* pszName);
}

// src: server.dll:0x2d7660 — CUtlStringMap<T>::Insert / SetValue
void UtlStringMap_InsertModifierFactory(CUtlStringMap<IModifierFactory*>* pMap, const char* pClassName, IModifierFactory** ppFactory);
void UtlStringMap_InsertTalentFactory(CUtlStringMap<ITalentFactory*>* pMap, const char* pClassName, ITalentFactory** ppFactory);

extern bool g_bTrackStringTokens; // src: server.dll:0x125b31c

void InitTrackStringTokensEnv(); // src: server.dll:0x094a70 (32 B)

// src: server.dll:0x0ade20 (70 B, exact-refs) — comparator entry for priority + case-insensitive string key sorting.
struct CStringKeyPair {
    const char* m_pszName; // +0x00
    uint64_t m_nPriority;  // +0x08
};
static_assert(offsetof(CStringKeyPair, m_nPriority) == 0x08, "CStringKeyPair::m_nPriority");
static_assert(sizeof(CStringKeyPair) == 0x10, "CStringKeyPair size");

bool CompareStringKeyPair(const CStringKeyPair* pLeft, const CStringKeyPair* pRight); // src: server.dll:0x0ade20 (70 B)
