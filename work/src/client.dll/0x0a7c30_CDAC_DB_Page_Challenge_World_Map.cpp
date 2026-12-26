// src: RTTI (.?AVCDAC_DB_Page_Challenge_World_Map@@ in client.dll:0x0a7c30)
// Reconstructed CDAC_DB_Page_Challenge_World_Map::ResetMapAudioState.

#include "../../include/source2/client_dac_db_page_world_map.h"

void CDAC_DB_Page_Challenge_World_Map::ResetMapAudioState() {
    if (m_hSound.m_nGuid != 0) {
        g_pWorldMapSoundSystem->StopSoundEvent(m_hSound, 1.0f);
        m_hSound.m_nGuid = 0;
    }
    m_nActiveZone = 0;
    m_nHoverStateFlags = 0;
    m_bAudioActive = false;
}
