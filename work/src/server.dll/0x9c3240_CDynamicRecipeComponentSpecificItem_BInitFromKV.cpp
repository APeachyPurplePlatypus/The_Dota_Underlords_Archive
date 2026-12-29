// src: RTTI .?AVCDynamicRecipeComponentSpecificItem@CEconTool_ItemDynamicRecipe@@;
//      str "item", "Missing item name in recipe component".
// CDynamicRecipeComponentSpecificItem::BInitFromKV  server.dll:0x9c3240 / client.dll:0x91b620 (481 B x2, 1CH)
#include "source2/econ_dynamic_recipe.h"
#include "source2/tier1/keyvalues.h"

bool CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentSpecificItem::BInitFromKV(
    KeyValues* pKVComponent, CUtlVector<CUtlString>* pVecErrors, CEconTool_ItemDynamicRecipe* pTool) {
    SCHEMA_INIT_CHECK(pKVComponent->GetString("item", "") != nullptr,
                      CFmtStr("Missing item name in recipe component"));

    m_sItemName = g_pEconSymbolTable->AddString(pKVComponent->GetString("item", nullptr));
    return CBaseRecipeComponent::BInitFromKV(pKVComponent, pVecErrors, pTool);
}
