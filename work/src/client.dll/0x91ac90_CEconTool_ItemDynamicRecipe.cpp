// src: RTTI (.?AVCEconTool_ItemDynamicRecipe@@, .?AVIEconTool@@,
//            .?AVCRecipeComponentMatchingIterator@@, .?AVCEconItemSpecificAttributeIterator@@,
//            .?AVIEconItemAttributeIterator@@ in client.dll & server.dll)
// Reconstructed Source 2 CEconTool_ItemDynamicRecipe method (2-DLL, 2 RVAs / +578 B):
//   BItemMatches (client:0x91b030 / server:0x9c2c50, 289 B x2).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/econ_dynamic_recipe.h"

// client.dll:0x91b030 / server.dll:0x9c2c50 (289 B x2)
bool CEconTool_ItemDynamicRecipe::BItemMatches(const IEconItemInterface* pItem, void* pArg) const {
    CRecipeComponentMatchingIterator iter(pItem, pArg);
    pItem->IterateAttributes(&iter);
    return iter.m_vecA.Count() != 0;
}
