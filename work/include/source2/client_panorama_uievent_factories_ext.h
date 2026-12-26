#pragma once
// src: RTTI (.?AV?$CUIEvent1@Vitem_definition_index_t@@@panorama@@,
//            .?AV?$CUIEvent1@VEventChallengeSlotID_t@@@panorama@@,
//            .?AV?$CUIEvent2@VUnderlordID_t@@V1@@panorama@@,
//            .?AV?$CUIEvent1@VEventID_t@@@panorama@@,
//            .?AV?$CUIEvent1@VPlayerSlot_t@@@panorama@@,
//            .?AV?$CUIPanelEvent1@Vitem_definition_index_t@@@panorama@@,
//            .?AV?$CUIPanelEvent1@VPlayerSlot_t@@@panorama@@ in client.dll)
//      str ("DACBattlePassScrollToItem", "DACChallengeWorldMapSelectChallenge",
//           "DACEventUnderlordUpdated", "DACEventUpdated", "DACActiveChallengeUpdated",
//           "DACPublicPlayerStateUpdated", "DACSpectatePlayer",
//           "DACEquipLoadoutItem", "DACPreviewLoadoutItem",
//           "DACShowLeaderboardGoldDelta", "DACHideLeaderboardDeltas",
//           "DACShowPlayerTooltip")
// Canonical Panorama UI event factories (reads client_panorama_uievent_factories.h,
// panorama_event.h, and panorama_panel2d.h 100% read-only).

#include "dac_event_ids.h"   // EventID_t, EventCurrencyID_t, EventChallengeSlotID_t
#include "dac_shareddefs.h" // UnderlordID_t
#include "client_panorama_uievent_factories.h"

// Strong typedef value wrappers matching tier1_rbtree_newnode_instances.cpp (0 header ODR)
class item_definition_index_t {
public:
    item_definition_index_t() : m_nValue(0) {}
    uint32_t m_nValue;
};
static_assert(sizeof(item_definition_index_t) == 4, "item_definition_index_t size");

namespace panorama {

// Registered event type IDs (client.dll .bss)
extern CUIEventType g_EventType_DACBattlePassScrollToItem;              // src: client.dll:0x10a8578
extern CUIEventType g_EventType_DACChallengeWorldMapSelectChallenge;    // src: client.dll:0x10a85ec
extern CUIEventType g_EventType_DACEventUnderlordUpdated;               // src: client.dll:0x10a8afc
extern CUIEventType g_EventType_DACEventUpdated;                        // src: client.dll:0x10a8b08
extern CUIEventType g_EventType_DACActiveChallengeUpdated;              // src: client.dll:0x10a8b10
extern CUIEventType g_EventType_DACPublicPlayerStateUpdated;            // src: client.dll:0x10a8fac
extern CUIEventType g_EventType_DACSpectatePlayer;                      // src: client.dll:0x10a8cf8
extern CUIEventType g_EventType_DACEquipLoadoutItem;                    // src: client.dll:0x10a8b4c
extern CUIEventType g_EventType_DACPreviewLoadoutItem;                  // src: client.dll:0x10a8b50
extern CUIEventType g_EventType_DACShowLeaderboardGoldDelta;            // src: client.dll:0x10a8e58
extern CUIEventType g_EventType_DACHideLeaderboardDeltas;               // src: client.dll:0x10a8e5c
extern CUIEventType g_EventType_DACShowPlayerTooltip;                   // src: client.dll:0x10a9578

} // namespace panorama

// 12 typed UIEvent / UIPanelEvent factories (client.dll:0x093750..0x210310)
panorama::CUIEvent1<item_definition_index_t>*
CreateUIEvent_DACBattlePassScrollToItem(panorama::IUIPanelClient* pTarget, item_definition_index_t nDefIndex); // src: client.dll:0x093750

panorama::CUIEvent1<EventChallengeSlotID_t>*
CreateUIEvent_DACChallengeWorldMapSelectChallenge(panorama::IUIPanelClient* pTarget, EventChallengeSlotID_t nSlotID); // src: client.dll:0x0a0d20

panorama::CUIEvent2<UnderlordID_t, UnderlordID_t>*
CreateUIEvent_DACEventUnderlordUpdated(panorama::IUIPanelClient* pTarget, UnderlordID_t nOldID, UnderlordID_t nNewID); // src: client.dll:0x0c6700

panorama::CUIEvent1<EventID_t>*
CreateUIEvent_DACEventUpdated(panorama::IUIPanelClient* pTarget, EventID_t nEventID); // src: client.dll:0x0f5ef0

panorama::CUIEvent1<EventChallengeSlotID_t>*
CreateUIEvent_DACActiveChallengeUpdated(panorama::IUIPanelClient* pTarget, EventChallengeSlotID_t nSlotID); // src: client.dll:0x0f62a0

panorama::CUIEvent1<PlayerSlot_t>*
CreateUIEvent_DACPublicPlayerStateUpdated(panorama::IUIPanelClient* pTarget, PlayerSlot_t nSlot); // src: client.dll:0x136410

panorama::CUIEvent1<PlayerSlot_t>*
CreateUIEvent_DACSpectatePlayer(panorama::IUIPanelClient* pTarget, PlayerSlot_t nSlot); // src: client.dll:0x137d60

panorama::CUIPanelEvent1<item_definition_index_t>*
CreateUIEvent_DACEquipLoadoutItem(panorama::IUIPanelClient* pTarget, item_definition_index_t nDefIndex); // src: client.dll:0x13f630

panorama::CUIPanelEvent1<item_definition_index_t>*
CreateUIEvent_DACPreviewLoadoutItem(panorama::IUIPanelClient* pTarget, item_definition_index_t nDefIndex); // src: client.dll:0x13f730

panorama::CUIEvent1<PlayerSlot_t>*
CreateUIEvent_DACShowLeaderboardGoldDelta(panorama::IUIPanelClient* pTarget, PlayerSlot_t nSlot); // src: client.dll:0x175ef0

panorama::CUIEvent1<PlayerSlot_t>*
CreateUIEvent_DACHideLeaderboardDeltas(panorama::IUIPanelClient* pTarget, PlayerSlot_t nSlot); // src: client.dll:0x1760e0

panorama::CUIPanelEvent1<PlayerSlot_t>*
CreateUIEvent_DACShowPlayerTooltip(panorama::IUIPanelClient* pTarget, PlayerSlot_t nSlot); // src: client.dll:0x210310
