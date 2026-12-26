// src: public Source SDK game/server/player.cpp CBasePlayer::CommitSuicide.
#include "source2/server_entities.h"
#include "source2/takedamageinfo_inlines.h"

// guess: name; reads the clock through a local copy, as shipped
inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// server.dll:0x8eab10 (403 B)
void CBasePlayer::CommitSuicide(bool bExplode, bool bForce) {
    if (!IsAlive())
        return;

    // prevent suiciding too often
    if (m_fNextSuicideTime > CurTime() && !bForce)
        return;

    // don't let them suicide for 5 seconds after suiciding
    m_fNextSuicideTime = CurTime() + 5;

    int fDamage = DMG_PREVENT_PHYSICS_FORCE | (bExplode ? (DMG_BLAST | DMG_ALWAYSGIB) : DMG_NEVERGIB);

    // have the player kill themself
    SetHealth(0);
    Event_Killed(CTakeDamageInfo(this, this, 0, fDamage, m_iSuicideCustomKillFlags));
    Event_Dying();
    m_iSuicideCustomKillFlags = 0;
}
