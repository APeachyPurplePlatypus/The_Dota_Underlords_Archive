// src: client.dll CSoundOpGameSystem (see the header). Area game.
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/soundopgamesystem.h"
#include "source2/interfaces/isoundopsystem.h"

// client.dll:0x2c77e0
void CSoundOpGameSystem::StopLastTestSoundEvent() {
    if (m_LastTestGuid.m_nGuid) {
        g_pSoundOpSystem->StopSoundGuid(m_LastTestGuid);
        m_LastTestGuid.m_nGuid = 0;
        m_nLastTestEntity = -1;
    }
}
