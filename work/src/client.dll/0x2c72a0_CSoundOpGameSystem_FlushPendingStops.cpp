// src: RTTI CSoundOpGameSystem, client.dll:0x2c72a0 (120 B in three chunks).
#define CLIENT_DLL
#include "source2/soundopgamesystem.h"
#include "source2/client_entities.h"
#include "source2/interfaces/isoundopsystem.h"

// src: guess - dispatch pending sound stops by GUID or by event hash and source.
void CSoundOpGameSystem::FlushPendingStops() {
    for (int i = 0; i < m_PendingStops.Count(); ++i) {
        const PendingSoundStop_t& stop = m_PendingStops[i];
        if (stop.m_nGuid)
            g_pSoundOpSystem->StopSoundGuid(SoundEventGuid_t{stop.m_nGuid});
        else
            g_pSoundOpSystem->StopSoundByHash(stop.m_nEventHash, stop.m_nEntityIndex);
    }
    m_PendingStops.RemoveAll();
}
