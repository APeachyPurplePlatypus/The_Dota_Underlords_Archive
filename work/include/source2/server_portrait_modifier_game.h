#pragma once
// src: RTTI (.?AVCPortraitModifier_Game@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!V_stricmp_fast).
// Standalone Source 2 server CPortraitModifier_Game header.

#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
}

// ---- CPortraitModifier_Game ----
class CPortraitModifier_Game {
public:
    virtual ~CPortraitModifier_Game();

    bool MatchesGameName(const char* pszGameName) const; // server.dll:0x9d98a0 (41 B, exact-refs)

    const char* m_pszGameName; // +0x08
};
static_assert(offsetof(CPortraitModifier_Game, m_pszGameName) == 0x08, "CPortraitModifier_Game::m_pszGameName");
