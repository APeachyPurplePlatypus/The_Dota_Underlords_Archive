// src: public TF2 econ_item_schema.cpp (CalculateNumberOfConcreteItems, a static function there); server.dll:0x9b7960,
//      client.dll:0x910180, slot 73 of the schema
#include "source2/econ_item_schema.h"
#include "source2/econ_item_def.h"

int CEconItemSchema::CalculateNumberOfConcreteItems(const CEconItemDefinition* pItemDef) {
    if (!pItemDef) {
        return 0;
    }
    if (pItemDef->IsBundle()) {
        int nNumConcreteItems = 0;
        const bundleinfo_t* pBundle = pItemDef->GetBundleInfo();
        for (int i = 0; i < pBundle->vecItemDefs.Count(); i++) {
            nNumConcreteItems += CalculateNumberOfConcreteItems(pBundle->vecItemDefs[i]);
        }
        return nNumConcreteItems;
    }
    return 1;
}
