// src: RTTI CBasePlayer (server.dll vtable slot 510, shared by 3 classes; mac552 counterpart 0x9e98b0 is slot 511 of
//      the CBasePlayer typeinfo vtable); Source SDK game/server/player.cpp CBasePlayer::UpdateGeigerCounter (schema
//      members m_flgeigerRange +0xef8, m_flgeigerDelay +0xefc). This build sends no "Geiger" user message: of the
//      range computation only the IsInAVehicle() call is left (call [vtable+0xb58] at 0x8e698b, result unused).
#include "../../include/source2/server_entities.h"
#include "../../include/source2/vstdlib_random.h"

#define GEIGERDELAY 0.25 // src: Source SDK game/server/player.cpp

// Current server time, 0 while the globals are not set up yet (the pointer is read once and tested before
// CGlobalVarsBase::GetCurTime is expanded; same accessor as in CBasePlayer::GetDelayTicks, server.dll:0x8e4890).
// guess: name; inline accessor, no out-of-line copy seen.
inline float ServerCurTime()
{
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// server.dll:0x8e68f0 (215 B)
void CBasePlayer::UpdateGeigerCounter()
{
    // delay per update ie: don't flood net with these msgs
    if (ServerCurTime() < m_flgeigerDelay)
        return;

    m_flgeigerDelay = ServerCurTime() + GEIGERDELAY;

    // This is to make sure you aren't driven crazy by geiger while in the airboat
    IsInAVehicle();

    // reset counter and semaphore
    if (!random->RandomInt(0, 3)) {
        m_flgeigerRange = 1000;
    }
}
