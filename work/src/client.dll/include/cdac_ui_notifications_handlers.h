#pragma once
// CDAC_UI_Notifications (client.dll:0xd36830 vtable): the event handlers and the helpers they call (moved here from
// 0x19fe40_CDAC_UI_Notifications_OnPlayerEliminated.cpp).
// src: RTTI .?AVCDAC_UI_Notifications@@; constructor client.dll:0x19f170
#include "../../../include/source2/panorama_panel2d.h"
#include "../../../include/source2/client_player_slot.h"

class CDAC_UI_Notifications : public panorama::CPanel2D {
public:
    // FUN_0019f470: builds the notification panel from the layout snippet; str "notification%d",
    // "NotificationID" (the id is the event's first argument).
    panorama::CPanel2D* CreateNotification(const char* pszSnippet, uint32_t nNotificationID);
    // FUN_001a0750: str "PlayerAvatar", "file://{images}/hud/dac_profile_avatar_%i.png"
    void SetupPlayerAvatar(panorama::CPanel2D* pNotification, PlayerSlot_t playerSlot);

    bool OnPlayerEliminated(uint32_t nNotificationID, PlayerSlot_t playerSlot, uint32_t nFinalPosition,
                            PlayerSlot_t eliminatorSlot, bool bKnockout); // src: client.dll:0x19fe40
    // src: client.dll:0x19fee0 (registered by the constructor 0x19f170). guess: names, from the snippet "ItemChangedOwner"
    // and the dialog variables "old_player_slot" / "new_player_slot" / "item_name"
    bool OnItemChangedOwner(uint32_t nNotificationID, PlayerSlot_t oldPlayerSlot, PlayerSlot_t newPlayerSlot, int nItemID);
    // src: client.dll:0x19f940, snippet "HeroCombine", dialog variables "player_slot" / "hero_name"; guess: name
    bool OnHeroCombine(uint32_t nNotificationID, PlayerSlot_t playerSlot, int nUnitID, int nRank);
    // src: client.dll:0x1a0160, snippet "AcquiredItem", dialog variables "player_slot" / "item_name"; guess: name
    bool OnAcquiredItem(uint32_t nNotificationID, PlayerSlot_t playerSlot, int nItemID);
    // src: client.dll:0x1a0000 event "DACPlayerLevelUp", snippet "LevelUp", dialog variables "player_slot" / "level"
    bool OnPlayerLevelUp(uint32_t nNotificationID, PlayerSlot_t playerSlot, uint32_t nLevel);
    bool OnPlayerCombatResult(PlayerSlot_t playerSlot, const class CMsgPlayerCombatResult& result); // src: client.dll:0x19fb30 event "DACPlayerCombatResult"
    // src: client.dll:0x1a09e0 event "DACNotificationActivated"
    bool OnNotificationActivated(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel, uint32_t nNotificationID);

    panorama::CPanel2D* m_pNotificationsContainer; // +0x20 src: child id "NotificationsContainer" (client.dll:0x19f420)
};
