#pragma once
// src: RTTI (.?AVCSkinChangeModifier@@, .?AVCSpeechModifier@@ in client.dll)
//      imp (tier0.dll!V_stricmp_fast)
//      disasm client.dll:0x8d97f0, 0x8d9390
// Canonical Source 2 client econ modifier match methods (0 pad virtuals, 0 shadow structs, 0 ODR).

#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

class CSkinChangeModifierClientOps {
public:
    virtual ~CSkinChangeModifierClientOps();
    const char* m_pszSkinName; // +0x08

    bool MatchesSkinName(const char* pszName) const; // src: client.dll:0x8d97f0 (41 B, exact-refs)
};
static_assert(offsetof(CSkinChangeModifierClientOps, m_pszSkinName) == 0x08, "CSkinChangeModifierClientOps::m_pszSkinName");

class CSpeechModifier {
public:
    virtual ~CSpeechModifier();
    const char* m_pszRuleName; // +0x08

    bool MatchesRuleName(const char* pszName) const; // src: client.dll:0x8d9390 (38 B, exact-refs)
};
static_assert(offsetof(CSpeechModifier, m_pszRuleName) == 0x08, "CSpeechModifier::m_pszRuleName");
