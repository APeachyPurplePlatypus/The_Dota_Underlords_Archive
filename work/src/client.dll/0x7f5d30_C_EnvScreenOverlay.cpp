// src: RTTI (.?AVC_EnvScreenOverlay@@ in client.dll:0x7f5d30)
// Reconstructed C_EnvScreenOverlay::PreDataUpdate.

#include "../../include/source2/client_env_screen_overlay.h"

void C_EnvScreenOverlay::PreDataUpdate(int32_t nUpdateType) {
    if (ScreenOverlay_PreDataChangeEvent(this, nUpdateType, &m_DataChangeEventRef)) {
        OnDataChangedNotify(nUpdateType);
    }
    if (nUpdateType == 0) {
        m_flFirstReceivedTime = g_pScreenOverlayEngineTime->GetLastTimeStamp();
        OnFirstReceived();
    }
    m_bWasActive = m_bIsActive;
    m_bAnimTimeChanged = false;
    m_bSimulationTimeChanged = false;
}
