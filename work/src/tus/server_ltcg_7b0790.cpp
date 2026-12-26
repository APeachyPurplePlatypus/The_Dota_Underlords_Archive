// src: RTTI .?AVCAI_Expresser@@, public Source SDK 2013 ai_speech.cpp (CanSpeakConcept / CanSpeak);
//      server.dll:0x7b0790 (407 B) -- /GL LTCG gpGlobals no-alias match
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

static inline float MaxFloat(float a, float b) {
    return (a > b) ? a : b;
}

struct AIConcept_t {
    uint16_t m_nConcept; // +0x00
    uint16_t m_nPad;     // +0x02
    int32_t m_nParam;    // +0x04
};

bool IsOuterSpeaking(void* pOuter);

class CAI_Expresser {
public:
    bool CheckConcept(const AIConcept_t& concept, bool* pbAllowOverride);
    bool CanSpeak();
    bool CanSpeakAfterForcedDelay();
    bool CanSpeakConcept(const AIConcept_t& concept, uint64_t nUnused, bool bIgnoreOuter); // src: guess - server.dll:0x7b0790

    uint64_t m_Header[0x40 / 8];
    float m_flStopTalkTime;          // +0x40
    float m_flStopTalkTimeNoDelay;   // +0x44
    float m_flBlockedTalkTime;       // +0x48
    uint32_t m_nReserved4c;          // +0x4c
    float m_flLastTimeSpoke;         // +0x50
    bool m_bOverride;                // +0x54
    bool m_bSpeechActive;            // +0x55
    uint8_t m_nReserved56[10];       // +0x56..+0x5f
    void* m_pOuter;                  // +0x60
};

bool CAI_Expresser::CanSpeak() {
    if (GetServerCurTime() == m_flLastTimeSpoke)
        return false;
    float flBlock = MaxFloat(m_flStopTalkTime, m_flBlockedTalkTime);
    if (flBlock > GetServerCurTime())
        return false;
    return !(m_bSpeechActive && IsOuterSpeaking(m_pOuter));
}

bool CAI_Expresser::CanSpeakAfterForcedDelay() {
    if (GetServerCurTime() == m_flLastTimeSpoke)
        return false;
    float flBlock = MaxFloat(m_flStopTalkTimeNoDelay, m_flBlockedTalkTime);
    return GetServerCurTime() >= flBlock;
}

bool CAI_Expresser::CanSpeakConcept(const AIConcept_t& concept, uint64_t nUnused, bool bIgnoreOuter) {
    bool* pbAllow = reinterpret_cast<bool*>(&nUnused);
    *pbAllow = false;
    AIConcept_t localConcept;
    localConcept.m_nConcept = concept.m_nConcept;
    localConcept.m_nParam = concept.m_nParam;
    if (CheckConcept(localConcept, pbAllow)) {
        if (*pbAllow || m_bOverride)
            return true;
        if (bIgnoreOuter ? CanSpeakAfterForcedDelay() : CanSpeak())
            return true;
    }
    return false;
}
