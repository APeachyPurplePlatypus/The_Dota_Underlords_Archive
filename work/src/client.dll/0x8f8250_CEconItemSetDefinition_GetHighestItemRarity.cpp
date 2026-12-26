// src: RTTI CEconItemSetDefinition, client.dll vtable 0xeae360, slot 6.
// src: guess - GetHighestItemRarity takes the maximum of the resolved definitions' rarities.
#define CLIENT_DLL
#include "source2/econ_item_set_definition.h"
#include "source2/econ_item_def.h"

static const CEconItemDefinition* FindItemDefinition(item_definition_index_t item)
{
    return ItemSystem()->GetItemSchema()->GetItemDefinition(item.m_nValue, false);
}

uint8_t CEconItemSetDefinition::GetHighestItemRarity() const
{
    uint8_t highest = 0;
    const int count = GetItemCount();
    for (int i = 0; i < count; ++i) {
        const auto item = GetItemDef(i);
        const auto* def = FindItemDefinition(item);
        if (def) {
            const uint8_t rarity = def->GetRarity();
            highest = rarity > highest ? rarity : highest;
        }
    }
    return highest;
}
