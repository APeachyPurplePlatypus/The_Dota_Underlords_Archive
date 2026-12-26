// src: str "UL_UI.BattlePass_EquipActivate" @ client.dll:0xd467d8
//      client.dll:0x200b20 (95 B) - CBattlePassEquipAction::Execute (plays equip sound and tail-calls loadout equip helper client.dll:0x1e1160)

#include <stdint.h>
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuisoundsystem.h"

extern void EquipBattlePassLoadoutSlot(void* pOwner, int32_t eSlot, uint16_t unSubSlot); // src: client.dll:0x1e1160; guess: name

// src: guess - functor/callback wrapper matching client.dll:0x200b20 and sibling client.dll:0x200bb0
class CBattlePassEquipAction {
public:
    virtual void Execute(); // client.dll:0x200b20

    void* m_pOwner;        // +0x08
    int32_t m_eSlot;       // +0x10
    uint16_t m_unSubSlot;  // +0x14
};

// src: guess - CBattlePassEquipAction::Execute (client.dll:0x200b20)
void CBattlePassEquipAction::Execute() {
    g_pUIEngine->UISoundSystem()->PlaySound("UL_UI.BattlePass_EquipActivate", 2, 1.0f, 0.5f, 1.0f);
    EquipBattlePassLoadoutSlot(m_pOwner, m_eSlot, m_unSubSlot);
}
