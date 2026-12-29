// src: RTTI .?AVCDynamicRecipeComponentLootList@CEconTool_ItemDynamicRecipe@@ (vtable server.dll:0xf985e0);
//      str "lootlist", "Missing lootlist name in lootlist recipe component".
// CDynamicRecipeComponentLootList::BInitFromKV  server.dll:0x9c3c90 / client.dll:0x91c070 (481 B x2, 1CH)
#include "source2/econ_dynamic_recipe.h"
#include "source2/tier1/keyvalues.h"

bool CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentLootList::BInitFromKV(
    KeyValues* pKVComponent, CUtlVector<CUtlString>* pVecErrors, CEconTool_ItemDynamicRecipe* pTool) {
    SCHEMA_INIT_CHECK(pKVComponent->GetString("lootlist", "") != nullptr,
                      CFmtStr("Missing lootlist name in lootlist recipe component"));

    m_sLootList = g_pEconSymbolTable->AddString(pKVComponent->GetString("lootlist", ""));
    return CBaseRecipeComponent::BInitFromKV(pKVComponent, pVecErrors, pTool);
}
