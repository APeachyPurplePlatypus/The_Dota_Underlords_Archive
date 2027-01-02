// src: RTTI - CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentLootList, slot 5
// src: guess - BWriteToAttribute records the loot list only if the item schema contains it.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_dynamic_recipe.h"
#include "source2/econ_item_view_styles.h"
#include "../tus/econ_item_schema_loot_lists.cpp"
#include "econ_gcmessages.pb.h"

bool CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentLootList::BWriteToAttribute(
    CAttribute_ItemDynamicRecipeComponent* pAttribute) const {
    const CEconLootListDefinition* pLootList = GetItemSchema()->CEconItemSchema::GetLootListByName(m_sLootList.String());
    if (!pLootList)
        return false;

    pAttribute->set_lootlist(m_sLootList.String());
    return true;
}
