// src: event "DACQuickEquipLoadoutItem", job "CDAC_UI_EquipControl::EquipLoadoutItem"
#define SOURCE2_NO_GLOBAL_DELETE // the destructor of the job calls the sized operator delete (client.dll:0xacbeb0)
#include "../../include/source2/client_dac_gcsystem.h"
#include "../../include/source2/client_dac_ui_quick_equip_button.h"
#include "../../include/source2/gcsdk_job_lambda.h"

// client.dll:0x1e0ef0
bool CDAC_UI_QuickEquipButton::OnQuickEquipLoadoutItem(item_definition_index_t unItemDef, EDACGlobalLoadoutSlot eSlot, DACEquipSubSlot_t unSubSlot) {
    if (m_bEquipInProgress)
        return true;
    m_bEquipInProgress = true;
    m_pPanel->SetHasClass("EquipInProgress", true);
    GCSDK::StartLambdaJob("CDAC_UI_EquipControl::EquipLoadoutItem", [unItemDef, eSlot, unSubSlot] {
        g_DACClientGCSystem.BYieldingEquipLoadout(unItemDef, eSlot, unSubSlot);
    });
    return true;
}
