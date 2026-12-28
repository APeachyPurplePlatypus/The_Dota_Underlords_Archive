// src: job "CDAC_UI_EquipControl::EquipLoadoutItem" of the reward popup
#define SOURCE2_NO_GLOBAL_DELETE // the destructor of the job calls the sized operator delete (client.dll:0xacbeb0)
#include "../../include/source2/dac_loadout_slot.h"
#include "../../include/source2/client_ui_popup_reward.h"
#include "../../include/source2/client_dac_gcsystem.h"
#include "../../include/source2/econ_item_view_styles.h"
#include "../../include/source2/gcsdk_job_lambda.h"

// client.dll:0x1ce4c0
bool CDAC_UI_Popup_Reward::OnEquip() {
    const CDACItemDefinition* pItemDef = static_cast<const CDACItemDefinition*>(ItemSystem()->GetItemSchema()->GetItemDefinition(m_unItemDefIndex.m_nValue, true));
    if (!pItemDef)
        return true;

    item_definition_index_t unItemDef = m_unItemDefIndex;
    EDACGlobalLoadoutSlot eSlot = static_cast<EDACGlobalLoadoutSlot>(pItemDef->m_nGlobalLoadoutSlot);
    GCSDK::StartLambdaJob("CDAC_UI_EquipControl::EquipLoadoutItem", [unItemDef, eSlot] {
        g_DACClientGCSystem.BYieldingEquipLoadout(unItemDef, eSlot, DACEquipSubSlot_t());
    });
    ClosePopup(nullptr);
    return true;
}
