// src: RTTI (.?AVCColorCorrectionVolume@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_color_correction_volume.h);
//      reads server_trigger.h read-only.
// Reconstructed Source 2 server CColorCorrectionVolume methods (4 RVAs / 302 B):
//   RecordEnterWeight (0x809180, 94 B), RecordExitWeight (0x8091e0, 94 B),
//   InputEnable (0x809440, 57 B), InputDisable (0x809480, 57 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_color_correction_volume.h"

// server.dll:0x809180 (94 B)
void CColorCorrectionVolume::RecordEnterWeight() {
    float flCurTime = (!gpGlobals) ? 0.0f : gpGlobals->GetCurTime();
    m_LastEnterWeight = m_Weight;
    m_LastEnterTime = flCurTime;
}

// server.dll:0x8091e0 (94 B)
void CColorCorrectionVolume::RecordExitWeight() {
    float flCurTime = (!gpGlobals) ? 0.0f : gpGlobals->GetCurTime();
    m_LastExitWeight = m_Weight;
    m_LastExitTime = flCurTime;
}

// server.dll:0x809440 (57 B)
void CColorCorrectionVolume::InputEnable() {
    if (m_bEnabled != true) {
        NetworkStateChanged(offsetof(CColorCorrectionVolume, m_bEnabled), -1, ChangeAccessorFieldPathIndex_t());
        m_bEnabled = true;
    }
}

// server.dll:0x809480 (57 B)
void CColorCorrectionVolume::InputDisable() {
    if (m_bEnabled) {
        NetworkStateChanged(offsetof(CColorCorrectionVolume, m_bEnabled), -1, ChangeAccessorFieldPathIndex_t());
        m_bEnabled = false;
    }
}
