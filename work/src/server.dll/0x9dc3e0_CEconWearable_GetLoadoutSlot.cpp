// src: RTTI .?AVCEconWearable@@, .?AVCDACItemDefinition@@; the item's definition gives the default loadout slot (+0x168).
#include "source2/server_econ_wearable.h"
#include "source2/server_econ_entity.h"
#include "source2/econ_item_view_styles.h"

// server.dll:0x9dc3e0 (172 B)
int CEconWearable::GetLoadoutSlot() {
    server::CAttributeContainer* pContainer = static_cast<server::CAttributeContainer*>(m_AttributeManager.GetAttributeContainer());
    CEconItemView* pItem = pContainer ? &pContainer->m_Item : nullptr;
    if (!pItem) {
        return 0;
    }
    return pItem->GetStaticData() ? pItem->GetStaticData()->GetDefaultLoadoutSlot() : 0;
}
