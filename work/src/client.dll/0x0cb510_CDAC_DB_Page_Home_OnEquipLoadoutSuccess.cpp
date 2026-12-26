// src: RTTI .?AVCDAC_DB_Page_Home@@; event "DACEquipLoadoutSuccess" (registered in ctor 0x0c9610 @ 0x0c9b83);
//      str "global_loadout_slot" (CDACItemDefinition::BInitFromKV 0x6a7d85 -> +0x1a0)
// Reconstructed CDAC_DB_Page_Home::OnEquipLoadoutSuccess (client.dll:0x0cb510, 63 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_dac_db_page_home.h"
#include "source2/dac_client_simulation.h"
#include "source2/econ_item_def.h"
#include "source2/econ_item_system.h"

class CDACItemDefinition : public CEconItemDefinition {
public:
    int32_t m_nGlobalLoadoutSlot;      // +0x1a0 str "global_loadout_slot" (client.dll:0x6a7d85)
};
static_assert(offsetof(CDACItemDefinition, m_nGlobalLoadoutSlot) == 0x1a0, "CDACItemDefinition::m_nGlobalLoadoutSlot");

bool CDAC_DB_Page_Home_OnEquipLoadoutSuccess(CDAC_DB_Page_Home* pSelf, uint32_t nEventArg, uint32_t nItemDefIndex) {
    (void)pSelf;
    (void)nEventArg;
    const CDACItemDefinition* pItemDef = static_cast<const CDACItemDefinition*>(
        ItemSystem()->GetItemSchema()->GetItemDefinition(nItemDefIndex, false));
    if (pItemDef->m_nGlobalLoadoutSlot == 4) {
        g_DACClientSimulation.m_nUnk784 = 2;
    }
    return true;
}
