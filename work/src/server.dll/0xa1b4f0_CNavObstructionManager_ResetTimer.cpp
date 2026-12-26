// src: RTTI (CNavObstructionManager, server.dll:0xa1b4f0) + Source SDK CountdownTimer::Start
#define GAME_DLL
#include "source2/networkvar.h"

struct CServerGlobalVars {
    uint8_t m_aPrefix[0x10];
    float m_flCurTime;           // +0x10
    uint8_t m_aMid[0x14];
    void (*m_pfnCheckTime)(int); // +0x28
    bool m_bAllowTimeReadA;      // +0x30
    bool m_bAllowTimeReadB;      // +0x31
};

extern CServerGlobalVars* gpGlobals;

static inline float GetServerCurTime() {
    CServerGlobalVars* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    if (!pGlobals->m_bAllowTimeReadB && !pGlobals->m_bAllowTimeReadA && pGlobals->m_pfnCheckTime) {
        pGlobals->m_pfnCheckTime(1);
    }
    return pGlobals->m_flCurTime;
}

class CNavCountdownTimer {
public:
    typedef CNavCountdownTimer ThisClass;

    virtual ~CNavCountdownTimer();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t pathIndex);

    CNetworkVar(float, m_duration);  // +0x08
    CNetworkVar(float, m_timestamp); // +0x0c

    void Start(float flDuration) {
        m_timestamp = GetServerCurTime() + flDuration;
        m_duration = flDuration;
    }
};
static_assert(offsetof(CNavCountdownTimer, m_duration) == 0x08, "m_duration");
static_assert(offsetof(CNavCountdownTimer, m_timestamp) == 0x0c, "m_timestamp");

struct CNavObstructionState {
    uint8_t m_aStatePrefix[0x28];
    CNavCountdownTimer m_Timer; // +0x28 (+0x30 duration, +0x34 timestamp)
};

class CNavObstructionManager {
public:
    uint8_t m_aManagerPrefix[0x10];
    CNavObstructionState* m_pState; // +0x10

    void ResetObstructionTimer();
};

void CNavObstructionManager::ResetObstructionTimer() {
    m_pState->m_Timer.Start(1.0f);
}
