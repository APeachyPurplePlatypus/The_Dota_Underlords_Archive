// src: RTTI CDAC_Item vtable 0xc9c6d8, slot 262: the item's definition data for LoadSpecialValues.
#include "source2/dac_item_dtors.h"
#include "source2/dac_game_manager.h"

#include "source2/dac_definitions.h"

inline const DACItemDef* FindItemDefinition(int32_t nItemID) { return g_pDACGameManager->FindItemDefinition(nItemID); }

// server.dll:0x220c60 (49 B)
KeyValues3* CDAC_Item::GetAbilityKeyValues() {
    const DACItemDef* pItemDef = FindItemDefinition(m_ItemID.m_Value);
    if (!pItemDef)
        return nullptr;
    return pItemDef->m_pKVData;
}
