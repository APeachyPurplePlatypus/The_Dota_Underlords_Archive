// src: FUN_9c47a0 (guess: name BParseDynamicRecipeComponents); str "components", "input", "output",
//      "Failed to parse components block in dynamic recipe",
//      "Did not find both an input and ouput field within root components block".
// BParseDynamicRecipeComponents  server.dll:0x9c47a0 / client.dll twin (627 B); called once, from
// CEconTool_ItemDynamicRecipe::BInitFromKV (server.dll:0x9c4580).
// Recipe: game area, 14.29 (30133) valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/include/source2
//         /Iwork/src/server.dll/include
#include "source2/econ_dynamic_recipe.h"
#include "source2/tier1/keyvalues.h"

bool BParseDynamicRecipeComponents(KeyValues* pUsageKV,
                                   CUtlVector<CEconTool_ItemDynamicRecipe::CBaseRecipeComponent*>* pVecComponents,
                                   CUtlVector<CUtlString>* pVecErrors, CEconTool_ItemDynamicRecipe* pTool) {
    KeyValues* pComponentsKV = pUsageKV->FindKey("components");
    SCHEMA_INIT_CHECK(pComponentsKV != nullptr, CFmtStr("Failed to parse components block in dynamic recipe"));

    bool bInput = false;
    bool bOutput = false;
    KeyValues* pInputKV = pComponentsKV->FindKey("input");
    if (pInputKV)
        bInput = BParseDynamicRecipeComponentBlock(pInputKV, pVecComponents, false, pVecErrors, pTool);
    KeyValues* pOutputKV = pComponentsKV->FindKey("output");
    if (pOutputKV)
        bOutput = BParseDynamicRecipeComponentBlock(pOutputKV, pVecComponents, true, pVecErrors, pTool);

    SCHEMA_INIT_CHECK(bInput && bOutput, CFmtStr("Did not find both an input and ouput field within root components block"));

    SCHEMA_INIT_SUCCESS();
}
