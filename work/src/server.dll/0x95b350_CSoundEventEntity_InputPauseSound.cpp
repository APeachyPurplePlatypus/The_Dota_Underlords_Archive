// src: data description server.dll:0x95a5b0 (input "PauseSound" of CSoundEventEntity); RTTI .?AVCReliableBroadcastRecipientFilter@@.
#define GAME_DLL
#include "source2/server_sound_event_entity.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/server_broadcast_recipient_filter.h"
#include "source2/server_sound_event_params.h"
#include "source2/snd_op_event_guid.h"

// Tells the clients of the filter to pause a sound event. src: server.dll:0x406410; guess: name
void SoundOpGameSystem_PauseSoundEvent(CServerSoundOpGameSystem* pSystem, IRecipientFilter* pFilter, SndOpEventGuid_t guid);

// server.dll:0x95b350 (246 B)
void CSoundEventEntity::InputPauseSound(inputdata_t& inputdata) {
    if (m_nGUID == 0)
        return;

    CServerSoundOpGameSystem* pSystem = g_pSoundOpGameSystem;
    CReliableBroadcastRecipientFilter filter;
    SoundOpGameSystem_PauseSoundEvent(pSystem, &filter, reinterpret_cast<const SndOpEventGuid_t&>(m_nGUID));
}
