// src: public TF2 econ_item_tools.cpp IEconTool::ShouldDisplayQuantity; str "unlimited quantity".
#define SOURCE2_NO_GLOBAL_NEW
#define CLIENT_DLL
#include "source2/econ_item_def_attributes.h"
#include "source2/econ_item_tools.h"

// client.dll:0x91a530 (384 B)
bool IEconTool::ShouldDisplayQuantity(const IEconItemInterface* pEconItem) const {
    const CEconItemDefinition* pItemDef = pEconItem->GetItemDefinition();
    if (!pItemDef) {
        return false;
    }

    static CSchemaAttributeDefHandle pAttrDef_UnlimitedQuantity("unlimited quantity");
    if (FindAttribute(pEconItem, pAttrDef_UnlimitedQuantity)) {
        return false;
    }

    if (pItemDef->m_bHideQuantity) {
        return false;
    }

    if (static_cast<uint16_t>(pEconItem->GetQuantity()) == 0) {
        return false;
    }

    return (pItemDef->m_nCapabilities & ITEM_CAP_USABLE_GC) != 0 || pItemDef->m_pTool != nullptr;
}
