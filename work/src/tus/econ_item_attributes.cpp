// src: RTTI (.?AVCEconItem@@, .?AVIEconItemInterface@@, .?AVIEconItemAttributeIterator@@,
//            .?AVISchemaAttributeType@@, .?AVCEconItemSchema@@, .?AVCEconItemDefinition@@);
//      disasm server.dll:0x9972f0 / client.dll:0x8e3650 (475 B x2).
// Reconstructed Source 2 CEconItem::IterateAttributes.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/econ_item_def_attributes.h"
#include "../../include/source2/econ_item_custom_data.h"

// server.dll:0x9972f0 / client.dll:0x8e3650 (475 B x2)
void CEconItem::IterateAttributes(IEconItemAttributeIterator* pIterator) const {
    for (int i = 0; i < GetDynamicAttributeCountInternal(); ++i) {
        const attribute_t& attr = GetDynamicAttributeInternal(i);
        const CEconItemAttributeDefinition* pAttrDef = GetItemSchema()->GetAttributeDefinition(attr.m_unDefinitionIndex);
        if (!pAttrDef) {
            continue;
        }
        if (!pAttrDef->m_pAttrType->OnIterateAttributeValue(pIterator, pAttrDef, attr.m_value)) {
            return;
        }
    }

    const CEconItemDefinition* pItemDef = GetItemDefinition();
    if (pItemDef) {
        pItemDef->IterateAttributes(pIterator);
    }
}
