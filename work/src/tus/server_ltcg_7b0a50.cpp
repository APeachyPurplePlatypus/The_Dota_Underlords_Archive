// src: str "IsSpeaking() %f\n", RTTI .?AVCAI_Expresser@@;
//      server.dll:0x7b0a50 (350 B) -- /GL LTCG gpGlobals no-alias match
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "include/server_gpglobals.h"

static inline float GetServerCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) return 0.0f;
    if (!pGlobals->m_bTimeValid && !pGlobals->m_bInSimulation && pGlobals->m_pfnInit) {
        pGlobals->m_pfnInit(1);
    }
    return pGlobals->m_flCurTime;
}

struct ConVarIntView {
    uint64_t m_Header[0x58 / 8];
    int32_t m_nValue; // +0x58
};
extern ConVarIntView* g_pConVar_rr_debugresponses;

bool IsOuterSpeaking(void* pOuter);

class CAI_Expresser {
public:
    void DumpSpew(void* pOuter, const char* pszFmt, ...);
    bool IsSpeaking(); // src: str "IsSpeaking() %f\n"

    uint64_t m_Header[0x40 / 8];
    float m_flStopTalkTime;    // +0x40
    uint32_t m_nReserved44[3]; // +0x44..+0x4f
    float m_flLastTimeSpoke;   // +0x50
    uint8_t m_bReserved54;     // +0x54
    bool m_bSpeechActive;      // +0x55
    uint8_t m_nReserved56[10]; // +0x56..+0x5f
    void* m_pOuter;            // +0x60
};
static_assert(offsetof(CAI_Expresser, m_flStopTalkTime) == 0x40, "m_flStopTalkTime");
static_assert(offsetof(CAI_Expresser, m_flLastTimeSpoke) == 0x50, "m_flLastTimeSpoke");
static_assert(offsetof(CAI_Expresser, m_bSpeechActive) == 0x55, "m_bSpeechActive");
static_assert(offsetof(CAI_Expresser, m_pOuter) == 0x60, "m_pOuter");

bool CAI_Expresser::IsSpeaking() {
    if (m_flStopTalkTime > GetServerCurTime() && g_pConVar_rr_debugresponses->m_nValue > 1) {
        DumpSpew(m_pOuter, "IsSpeaking() %f\n", m_flStopTalkTime - GetServerCurTime());
    }
    if (GetServerCurTime() == m_flLastTimeSpoke)
        return true;
    if (GetServerCurTime() < m_flStopTalkTime)
        return true;
    return m_bSpeechActive && IsOuterSpeaking(m_pOuter);
}
