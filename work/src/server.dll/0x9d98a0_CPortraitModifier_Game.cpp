// src: RTTI (.?AVCPortraitModifier_Game@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!V_stricmp_fast).
// Reconstructed Source 2 server CPortraitModifier_Game method (1 RVA / 41 B, exact-refs):
//   MatchesGameName (0x9d98a0, 41 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_portrait_modifier_game.h"

// server.dll:0x9d98a0 (41 B, exact-refs)
bool CPortraitModifier_Game::MatchesGameName(const char* pszGameName) const {
    if (!m_pszGameName || m_pszGameName[0] == '\0') {
        return true;
    }
    return V_stricmp_fast(m_pszGameName, pszGameName) == 0;
}
