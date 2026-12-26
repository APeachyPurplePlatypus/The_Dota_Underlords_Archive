// src: RTTI .?AVCBaseRecipeComponent@CEconTool_ItemDynamicRecipe@@ and the three component classes derived from it (vtable slot 0);
//      the loot list function also serves CDynamicRecipeComponentCriteriaMatch (same members up to its own string).
//      The constructors are expanded in the component parser server.dll:0x9c4a20; they are defined here for the vtables.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE // the module calls the sized operator delete
#include "source2/econ_dynamic_recipe.h"

void operator delete(void* pMem, size_t nSize) noexcept; // server.dll:0xb7f090, client.dll:0xacbeb0

// ??_G server.dll:0x9c2d80, client.dll:0x91b160
CEconTool_ItemDynamicRecipe::CBaseRecipeComponent::~CBaseRecipeComponent() {}

// ??_G server.dll:0x99d940, client.dll:0x8df1d0
CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentSpecificItem::CDynamicRecipeComponentSpecificItem() {}

// ??_G server.dll:0x99d9f0, client.dll:0x8df280
CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentSpecificItemFromLootList::CDynamicRecipeComponentSpecificItemFromLootList() {}

// ??_G server.dll:0x99daa0, client.dll:0x8df330
CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentLootList::CDynamicRecipeComponentLootList() {}
