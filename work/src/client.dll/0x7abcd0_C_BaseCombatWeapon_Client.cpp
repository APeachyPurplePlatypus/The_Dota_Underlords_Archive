// src: RTTI (.?AVC_BaseCombatWeapon@@ in client.dll)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BaseCombatWeapon client methods (2 RVAs in client.dll):
//   StopReloadSoundOnEvent (0x7abcd0, 67 B), HandleFireOnEmpty (0x7ab530, 216 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

// client.dll:0x7abcd0 (67 B)
void C_BaseCombatWeapon::StopReloadSoundOnEvent(int nEvent) {
    if (nEvent == 6) {
        if (m_nReloadSound.m_hGuid.m_nGuid != 0) {
            g_pSoundEmitterSystem->StopSoundGuid(m_nReloadSound.m_hGuid);
            m_nReloadSound.m_hGuid.m_nGuid = 0;
            m_nReloadSound.m_nFlags = -1;
        }
    }
}

// client.dll:0x7ab530 (216 B)
void C_BaseCombatWeapon::HandleFireOnEmpty() {
    if (m_bFireOnEmpty) {
        OnFireOnEmptyEvent();
        m_fFireDuration = 0;
        return;
    }
    if (ReadClientCurTime() > m_flNextEmptySoundTime) {
        WeaponSound(0, 0.0f);
        m_flNextEmptySoundTime = ReadClientCurTime() + 0.5f;
    }
    m_bFireOnEmpty = true;
}
