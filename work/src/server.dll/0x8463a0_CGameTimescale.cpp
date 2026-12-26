// src: RTTI (.?AVCGameTimescale@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!V_stricmp_fast); str ("FCVAR_NEVER_AS_STRING");
//      reads entity_common.h read-only.
// Reconstructed Source 2 server CGameTimescale methods (2 RVAs / 175 B):
//   ResetTimescale               (0x8463a0, 77 B)
//   HostTimescaleChangedCallback (0x846220, 98 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_game_timescale.h"

// server.dll:0x8463a0 (77 B)
bool CGameTimescale::ResetTimescale() {
    m_flVelocity = m_flMinBlendRate;
    m_flMinBlendRate = 0.1f;
    m_flDesiredTimescale = 1.0f;
    m_flCurrentTimescale = 1.0f;
    m_flAcceleration = 0.05f;
    m_flBlendDeltaMultiplier = 3.0f;
    m_flLastBlendTime = 0.0f;
    GameTimescaleDetail::g_pTimescaleEngineServer->SetTimescale(1.0f);
    return true;
}

// server.dll:0x846220 (98 B)
void HostTimescaleChangedCallback(void* /*pConVar*/, const char* pszOldValue) {
    const char* pszCurValue;
    if (GameTimescaleDetail::g_HostTimescaleConVar.m_nFlags & 0x1000ULL) {
        pszCurValue = "FCVAR_NEVER_AS_STRING";
    } else {
        const char* pszStr = GameTimescaleDetail::g_HostTimescaleConVar.m_pState->m_pszString;
        pszCurValue = pszStr ? pszStr : "";
    }
    if (V_stricmp_fast(pszOldValue, pszCurValue) != 0 && GameTimescaleDetail::g_pTimescaleGameRules) {
        GameTimescaleDetail::g_pTimescaleGameRules->OnTimescaleChanged();
    }
}
