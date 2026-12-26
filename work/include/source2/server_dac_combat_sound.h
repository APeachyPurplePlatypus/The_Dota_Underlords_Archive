#pragma once
// Sound events recorded into the running combat round.
// src: server.dll:0x30dbd0, 0x2cacd0, 0x242b20 (the same inline block in each); RTTI .?AVCSoundOpSystem@@
#define GAME_DLL
#include "server_dac_combat_gesture.h"
#include "server_sound_op_system.h"

// guess: name; the counterpart of RecordStartGesture.
static inline void RecordSoundEvent(CDAC_NPC* pUnit, const char* pszSoundName) {
    CDACGameRules* pRules = g_pDACGameRules;
    if (!pRules->m_pRoundCombat) {
        return;
    }
    uint32_t nSoundHash = g_pServerSoundOpSystem->LookupSoundEventHash(pszSoundName);
    CMsgCombatEvent* pEvent = pRules->m_pRoundCombat->add_events();
    float flTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
    pEvent->set_event_time(flTime - 10000.0f);
    pEvent->set_source_entindex(pUnit->m_nEntIndex);
    CMsgCombatEvent_SoundEvent* pSound = pEvent->mutable_details_sound_event();
    pSound->set_soundevent_hash(nSoundHash);
    pSound->set_restrict_to_home_team(false);
}
