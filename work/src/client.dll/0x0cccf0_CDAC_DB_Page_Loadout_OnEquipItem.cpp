// src: strs "EquipInProgress", "CDAC_UI_EquipControl::EquipLoadoutItem"
#define SOURCE2_NO_GLOBAL_DELETE // the destructor of the job calls the sized operator delete (client.dll:0xacbeb0)
#include "../../include/source2/client_dac_gcsystem.h"
#include "../../include/source2/client_db_page_loadout.h"
#include "../../include/source2/dac_loadout_slot.h"
#include "../../include/source2/econ_item_view_styles.h"
#include "../../include/source2/gcsdk_job_lambda.h"

// client.dll:0x0cccf0
bool CDAC_DB_Page_Loadout::OnEquipItem(item_definition_index_t unItemDefIndex) {
    if (m_bEquipInProgress)
        return true;
    m_bEquipInProgress = true;
    m_pPanel->SetHasClass("EquipInProgress", true);
    const CDACItemDefinition* pItemDef = static_cast<const CDACItemDefinition*>(
        ItemSystem()->GetItemSchema()->GetItemDefinition(unItemDefIndex.m_nValue, false));
    const int nEquipSlot = pItemDef->m_nUnderlordEquipSlot;
    DACEquipSubSlot_t unSubSlot;
    unSubSlot.m_nValue = static_cast<uint16_t>(nEquipSlot <= 2 ? nEquipSlot : 0) + m_unUnderlordID.m_Value * k_unSubSlotsPerUnderlord;
    GCSDK::StartLambdaJob("CDAC_UI_EquipControl::EquipLoadoutItem", [unSubSlot, unItemDefIndex] {
        g_DACClientGCSystem.BYieldingEquipLoadout(unItemDefIndex, k_eDACGlobalLoadoutSlot_UnderlordCosmetic, unSubSlot);
    });
    return true;
}
