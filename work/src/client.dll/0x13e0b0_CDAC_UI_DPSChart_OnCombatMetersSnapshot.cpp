// src: RTTI (.?AVCDAC_UI_DPSChart@@ in client.dll, ctor 0x13cca0, handler registered at 0x13ced7)
//      event "DACMetersUpdated" (0x10a8b2c), client.dll:0x13e0b0 (44 B)

#include "source2/client_ui_dps_chart.h"

// src: str - event "DACMetersUpdated" handler on CDAC_UI_DPSChart (client.dll:0x13e0b0)
bool CDAC_UI_DPSChart_OnMetersUpdated(
    CDAC_UI_DPSChart* pChart,
    const CMsgCombatMetersSnapshot& snapshot,
    float flDuration) {
    reinterpret_cast<float&>(pChart->m_nUnk78) = flDuration;
    pChart->m_Snapshot.CopyFrom(snapshot);
    pChart->m_pPanel->Unk_334();
    return true;
}
