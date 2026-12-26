// src: server.dll:0x9d03d0 / client.dll:0x927620 (288 B); public Source SDK 2013
//      econ_item_schema.h CEconItemDefinition::FindAttribute with IterateAttributes and the schema lookup inline.
#include "source2/econ_item_def_attributes.h"

bool CEconItemDefinition::FindAttribute(const CEconItemAttributeDefinition* pAttrDef) const {
    if (!pAttrDef) {
        return false;
    }
    CAttributeIterator_HasAttribute it(pAttrDef);
    IterateAttributes(&it);
    return it.WasFound();
}
