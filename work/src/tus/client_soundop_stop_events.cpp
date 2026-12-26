// src: client.dll CSoundOpGameSystem (RTTI), messages of work/protos/gameevents.proto. Area game.
#define CLIENT_DLL
#include "source2/soundopgamesystem.h"
#include "gameevents.pb.h"

// client.dll:0x2c7240
bool CSoundOpGameSystem::OnStopSoundEvent(const CMsgSosStopSoundEvent& msg) {
    PendingSoundStop_t* pStop = m_PendingStops.AddToTailGetPtr();
    pStop->m_nGuid = msg.soundevent_guid();
    pStop->m_nEventHash = static_cast<uint32_t>(-1);
    pStop->m_nEntityIndex = -1;
    return true;
}

// client.dll:0x2c7270, the other caller of AddToTailGetPtr (0x2d2930). Same size, two registers differ: not recorded, see PARKED.md
bool CSoundOpGameSystem::OnStopSoundEventHash(const CMsgSosStopSoundEventHash& msg) {
    PendingSoundStop_t* pStop = m_PendingStops.AddToTailGetPtr();
    int nEntityIndex = msg.source_entity_index();
    uint32_t nEventHash = msg.soundevent_hash();
    pStop->m_nGuid = 0;
    pStop->m_nEventHash = nEventHash;
    pStop->m_nEntityIndex = nEntityIndex;
    return true;
}
