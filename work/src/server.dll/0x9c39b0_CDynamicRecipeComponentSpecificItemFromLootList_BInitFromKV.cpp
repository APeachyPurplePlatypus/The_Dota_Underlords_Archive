// src: RTTI .?AVCDynamicRecipeComponentSpecificItemFromLootList@CEconTool_ItemDynamicRecipe@@;
//      str "Using a specific item loot list as part of a static recipe. Use the general loot list version instead",
//      "lootlist", "Missing lootlist name in lootlist recipe component".
// CDynamicRecipeComponentSpecificItemFromLootList::BInitFromKV  server.dll:0x9c39b0 / client.dll:0x91bd90 (724 B x2)
#include "source2/econ_dynamic_recipe.h"
#include "source2/tier1/keyvalues.h"

bool CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentSpecificItemFromLootList::BInitFromKV(
    KeyValues* pKVComponent, CUtlVector<CUtlString>* pVecErrors, CEconTool_ItemDynamicRecipe* pTool) {
    SCHEMA_INIT_CHECK(!pTool->m_bStaticRecipe,
                      "Using a specific item loot list as part of a static recipe. Use the general loot list version instead");
    SCHEMA_INIT_CHECK(pKVComponent->GetString("lootlist", "") != nullptr,
                      CFmtStr("Missing lootlist name in lootlist recipe component"));

    m_sLootList = g_pEconSymbolTable->AddString(pKVComponent->GetString("lootlist", ""));
    return CBaseRecipeComponent::BInitFromKV(pKVComponent, pVecErrors, pTool);
}
