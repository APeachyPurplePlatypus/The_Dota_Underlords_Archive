// src: RTTI (.?AVCColorCorrection@@ in server.dll); datadesc str "InputEnable" / "InputDisable" (server.dll:0x806a80);
//      schema (work/schemas/server.dll.json CColorCorrection); Source SDK color_correction.cpp.
// Reconstructed CColorCorrection::InputEnable (server.dll:0x807dd0, 397 B) and
// CColorCorrection::InputDisable (server.dll:0x807f60, 379 B).
// Build scope: /GL LTCG group — gpGlobals (server.dll:0x125e630) is a module-internal global whose
// address is not taken, so LTCG preserves its pointer across float member stores and reloads it only
// after the indirect m_pfnInit(1) callback.
// Compiler: MSVC 14.29.30148 (--profile valve /GL), flags /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_color_correction.h"
#include "include/server_gpglobals.h"

static inline float GetServerCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    if (!pGlobals->m_bTimeValid && !pGlobals->m_bInSimulation && pGlobals->m_pfnInit) {
        pGlobals->m_pfnInit(1);
    }
    return pGlobals->m_flCurTime;
}

inline void CColorCorrection::FadeIn() {
    if (m_bClientSide) {
        return;
    }
    if (m_bEnabled && m_flCurWeight >= m_flMaxWeight) {
        return;
    }
    m_bEnabled = true;
    m_flTimeStartFadeIn = GetServerCurTime();
    m_flStartFadeInWeight = m_flCurWeight;
    CBaseEntity_SetNextThinkToken(
        this,
        GetServerCurTime() + gpGlobals->m_flTickInterval,
        g_hColorCorrectionFadeInThink);
}

inline void CColorCorrection::FadeOut() {
    if (m_bClientSide) {
        return;
    }
    if (!m_bEnabled && m_flCurWeight <= 0.0f) {
        return;
    }
    m_bEnabled = false;
    m_flTimeStartFadeOut = GetServerCurTime();
    m_flStartFadeOutWeight = m_flCurWeight;
    CBaseEntity_SetNextThinkToken(
        this,
        GetServerCurTime() + gpGlobals->m_flTickInterval,
        g_hColorCorrectionFadeOutThink);
}

// server.dll:0x807dd0 (397 B)
void CColorCorrection::InputEnable(inputdata_t& inputdata) {
    (void)inputdata;
    m_bEnabled = true;
    if (m_flFadeInDuration > 0.0f) {
        FadeIn();
    } else {
        m_flCurWeight = m_flMaxWeight;
    }
}

// server.dll:0x807f60 (379 B)
void CColorCorrection::InputDisable(inputdata_t& inputdata) {
    (void)inputdata;
    m_bEnabled = false;
    if (m_flFadeOutDuration > 0.0f) {
        FadeOut();
    } else {
        m_flCurWeight = 0.0f;
    }
}
