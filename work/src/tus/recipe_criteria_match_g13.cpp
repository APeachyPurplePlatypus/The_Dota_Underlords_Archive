// src: RTTI (.?AVCDynamicRecipeComponentCriteriaMatch@CEconTool_ItemDynamicRecipe@@);
//      disasm server.dll:0x9c3640 / client.dll:0x91ba20 (98 B x2, str "allow_bundles").
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/recipe_criteria_match_g13.h"

bool CDynamicRecipeComponentCriteriaMatch::BInitFromKV(
    KeyValues* pKV, void* pSchema, void* pErrors) { // src: server.dll:0x9c3640, client.dll:0x91ba20 (98 B x2)
    m_bAllowBundles = pKV->GetInt("allow_bundles", 1) != 0;
    return BInitFromKVBase(pKV, pSchema, pErrors);
}
