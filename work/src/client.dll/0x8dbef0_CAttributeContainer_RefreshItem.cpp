// src: RTTI CAttributeContainer, schema m_Item at +0x68 (client.dll:0x8dbef0).
// src: guess - invalidate the attribute cache and cached item description before refreshing the item.
#include "source2/client_entities.h"
#include "source2/econ_item_desc_g12.h"

void CAttributeContainer::OnAttributeValuesChanged()
{
    ClearCache();
    C_EconItemView* item = &m_Item;
    item->v29();
    if (item->m_pDescription)
    {
        delete item->m_pDescription;
        item->m_pDescription = nullptr;
    }
    item->RefreshItemAttributes();
}
