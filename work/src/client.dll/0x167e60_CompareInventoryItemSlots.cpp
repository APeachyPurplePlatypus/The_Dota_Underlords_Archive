// src: function pointer passed to the sort of CMsgItemSlot pointers in client.dll:0x167fab (the inventory update; the
//      items are CMsgPublicPlayerState.item_slots); enum values: work/protos/dac_gamemessages.proto EDACItemType
#include "dac_gamemessages.pb.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"

// guess: name; the same test is expanded in client.dll:0x16ac70
inline bool IsEquipment(const DACItemDef* pItemDef) {
    return pItemDef && (pItemDef->m_eType == EDACItemType_Equipment_Offensive || pItemDef->m_eType == EDACItemType_Equipment_Defensive ||
                        pItemDef->m_eType == EDACItemType_Equipment_Support || pItemDef->m_eType == EDACItemType_Equipment_Hat);
}

// guess: name. Order: equipment first, then the item definition's id, then the slot index.
// client.dll:0x167e60
bool CompareInventoryItemSlots(const CMsgItemSlot* const& pLeft, const CMsgItemSlot* const& pRight) {
    const uint32_t unLeftItemID = pLeft->item_id();
    const DACItemDef* pLeftDef = g_pDACGameManager->FindItemDefinition(unLeftItemID);
    const uint32_t unRightItemID = pRight->item_id();
    const DACItemDef* pRightDef = g_pDACGameManager->FindItemDefinition(unRightItemID);

    const bool bLeftIsEquipment = IsEquipment(pLeftDef);
    const bool bRightIsEquipment = IsEquipment(pRightDef);
    if (bLeftIsEquipment != bRightIsEquipment)
        return bLeftIsEquipment > bRightIsEquipment;

    if (static_cast<uint32_t>(pRightDef->m_nID) != static_cast<uint32_t>(pLeftDef->m_nID))
        return static_cast<uint32_t>(pRightDef->m_nID) > static_cast<uint32_t>(pLeftDef->m_nID);
    return pLeft->slot_index() < pRight->slot_index();
}
