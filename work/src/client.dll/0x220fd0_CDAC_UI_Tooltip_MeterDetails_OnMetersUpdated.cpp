#include "source2/client_ui_tooltip_meter_details.h"

// src: guess - DACMetersUpdated (event symbol 0x10a8b2c) callback, client.dll:0x220fd0.
// The event carries a snapshot pointer and a duration. Only the chart uses the duration.
bool CDAC_UI_Tooltip_MeterDetails::OnMetersUpdated(const CMsgCombatMetersSnapshot* snapshot, float)
{
    m_Snapshot.CopyFrom(*snapshot);
    UpdateDetails();
    return true;
}
