#pragma once
#include "dac_gamemessages.pb.h"
#include "source2/panorama_tooltip_base.h"

// src: RTTI CDAC_UI_Tooltip_MeterDetails (client.dll vtable 0xd4e998).
// GetMeterDetailsTooltip constructs the snapshot at +0x50 and finds "DetailList" at 0x2251e0.
class CDAC_UI_Tooltip_MeterDetails : public CUI_Tooltip_Base {
public:
    // src: guess - handler for DACMetersUpdated registered at client.dll:0x2251ac.
    bool OnMetersUpdated(const CMsgCombatMetersSnapshot* snapshot, float duration);
    // src: guess - client.dll:0x221000 rebuilds the details on show and after a snapshot change.
    void UpdateDetails();

    // src: str - DACShowMeterDetailsTooltip arguments stored at client.dll:0x220508.
    int m_nDamage;
    panorama::CPanel2D* m_pDetailList;
    CMsgCombatMetersSnapshot m_Snapshot;
    int m_nEntIndex;
};
static_assert(offsetof(CDAC_UI_Tooltip_MeterDetails, m_pDetailList) == 0x48, "DetailList");
static_assert(offsetof(CDAC_UI_Tooltip_MeterDetails, m_Snapshot) == 0x50, "snapshot");
static_assert(offsetof(CDAC_UI_Tooltip_MeterDetails, m_nEntIndex) == 0x88, "entity index");
static_assert(sizeof(CDAC_UI_Tooltip_MeterDetails) == 0x90, "meter details tooltip size");
