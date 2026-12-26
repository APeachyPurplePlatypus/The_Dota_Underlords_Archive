// src: RTTI CBasePlayer (server.dll vtable slot 478, shared by 3 classes; mac552 counterpart 0x9e72d0 is slot 479 of
//      the CBasePlayer typeinfo vtable); Source SDK game/server/player.cpp CBasePlayer::GetDelayTicks (schema members
//      m_fDelay +0xe50, m_fReplayEnd +0xe54). Slot 477 (OnReplayEnded in the shared header) is the SDK's
//      StopReplayMode call.
#include "../../include/source2/server_entities.h"

// src: Source SDK game/shared/shareddefs.h
#define TICK_INTERVAL (gpGlobals->m_flTickInterval)
#define TIME_TO_TICKS(dt) ((int)(0.5f + (float)(dt) / TICK_INTERVAL))

// Current server time, 0 while the globals are not set up yet (`mov rdi,rax; test rax,rax` at 0x8e48a9: the pointer
// is read once and tested before CGlobalVarsBase::GetCurTime is expanded).
// guess: name; inline accessor, no out-of-line copy seen.
inline float ServerCurTime()
{
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// server.dll:0x8e4890 (170 B)
int CBasePlayer::GetDelayTicks()
{
    if (m_fReplayEnd > ServerCurTime()) {
        return TIME_TO_TICKS(m_fDelay);
    } else {
        if (m_fDelay > 0.0f)
            OnReplayEnded(); // we are at the end of the replay

        return 0;
    }
}
