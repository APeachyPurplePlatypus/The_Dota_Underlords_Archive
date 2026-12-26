// src: RTTI + str (12 Panorama UIEvent/UIPanelEvent factories in client.dll:0x093750..0x210310, 2,959 B)
//      reads client_panorama_uievent_factories.h, panorama_event.h, panorama_panel2d.h 100% read-only.
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_panorama_uievent_factories_ext.h"

// client.dll:0x093750 (245 B)
panorama::CUIEvent1<item_definition_index_t>*
CreateUIEvent_DACBattlePassScrollToItem(
    panorama::IUIPanelClient* pTarget,
    item_definition_index_t nDefIndex) {
    return new panorama::CUIEvent1<item_definition_index_t>(
        panorama::g_EventType_DACBattlePassScrollToItem,
        pTarget ? pTarget->UIPanel() : nullptr,
        nDefIndex);
}

// client.dll:0x0a0d20 (247 B)
panorama::CUIEvent1<EventChallengeSlotID_t>*
CreateUIEvent_DACChallengeWorldMapSelectChallenge(
    panorama::IUIPanelClient* pTarget,
    EventChallengeSlotID_t nSlotID) {
    return new panorama::CUIEvent1<EventChallengeSlotID_t>(
        panorama::g_EventType_DACChallengeWorldMapSelectChallenge,
        pTarget ? pTarget->UIPanel() : nullptr,
        nSlotID);
}

// client.dll:0x0c6700 (250 B)
panorama::CUIEvent2<UnderlordID_t, UnderlordID_t>*
CreateUIEvent_DACEventUnderlordUpdated(
    panorama::IUIPanelClient* pTarget,
    UnderlordID_t nOldID,
    UnderlordID_t nNewID) {
    return new panorama::CUIEvent2<UnderlordID_t, UnderlordID_t>(
        panorama::g_EventType_DACEventUnderlordUpdated,
        pTarget ? pTarget->UIPanel() : nullptr,
        nOldID, nNewID);
}

// client.dll:0x0f5ef0 (247 B)
panorama::CUIEvent1<EventID_t>*
CreateUIEvent_DACEventUpdated(
    panorama::IUIPanelClient* pTarget,
    EventID_t nEventID) {
    return new panorama::CUIEvent1<EventID_t>(
        panorama::g_EventType_DACEventUpdated,
        pTarget ? pTarget->UIPanel() : nullptr,
        nEventID);
}

// client.dll:0x0f62a0 (247 B)
panorama::CUIEvent1<EventChallengeSlotID_t>*
CreateUIEvent_DACActiveChallengeUpdated(
    panorama::IUIPanelClient* pTarget,
    EventChallengeSlotID_t nSlotID) {
    return new panorama::CUIEvent1<EventChallengeSlotID_t>(
        panorama::g_EventType_DACActiveChallengeUpdated,
        pTarget ? pTarget->UIPanel() : nullptr,
        nSlotID);
}

// client.dll:0x136410 (246 B)
panorama::CUIEvent1<PlayerSlot_t>*
CreateUIEvent_DACPublicPlayerStateUpdated(
    panorama::IUIPanelClient* pTarget,
    PlayerSlot_t nSlot) {
    return new panorama::CUIEvent1<PlayerSlot_t>(
        panorama::g_EventType_DACPublicPlayerStateUpdated,
        pTarget ? pTarget->UIPanel() : nullptr,
        nSlot);
}

// client.dll:0x137d60 (246 B)
panorama::CUIEvent1<PlayerSlot_t>*
CreateUIEvent_DACSpectatePlayer(
    panorama::IUIPanelClient* pTarget,
    PlayerSlot_t nSlot) {
    return new panorama::CUIEvent1<PlayerSlot_t>(
        panorama::g_EventType_DACSpectatePlayer,
        pTarget ? pTarget->UIPanel() : nullptr,
        nSlot);
}

// client.dll:0x13f630 (245 B)
panorama::CUIPanelEvent1<item_definition_index_t>*
CreateUIEvent_DACEquipLoadoutItem(
    panorama::IUIPanelClient* pTarget,
    item_definition_index_t nDefIndex) {
    return new panorama::CUIPanelEvent1<item_definition_index_t>(
        panorama::g_EventType_DACEquipLoadoutItem,
        pTarget ? pTarget->UIPanel() : nullptr,
        nDefIndex);
}

// client.dll:0x13f730 (245 B)
panorama::CUIPanelEvent1<item_definition_index_t>*
CreateUIEvent_DACPreviewLoadoutItem(
    panorama::IUIPanelClient* pTarget,
    item_definition_index_t nDefIndex) {
    return new panorama::CUIPanelEvent1<item_definition_index_t>(
        panorama::g_EventType_DACPreviewLoadoutItem,
        pTarget ? pTarget->UIPanel() : nullptr,
        nDefIndex);
}

// client.dll:0x175ef0 (246 B)
panorama::CUIEvent1<PlayerSlot_t>*
CreateUIEvent_DACShowLeaderboardGoldDelta(
    panorama::IUIPanelClient* pTarget,
    PlayerSlot_t nSlot) {
    return new panorama::CUIEvent1<PlayerSlot_t>(
        panorama::g_EventType_DACShowLeaderboardGoldDelta,
        pTarget ? pTarget->UIPanel() : nullptr,
        nSlot);
}

// client.dll:0x1760e0 (246 B)
panorama::CUIEvent1<PlayerSlot_t>*
CreateUIEvent_DACHideLeaderboardDeltas(
    panorama::IUIPanelClient* pTarget,
    PlayerSlot_t nSlot) {
    return new panorama::CUIEvent1<PlayerSlot_t>(
        panorama::g_EventType_DACHideLeaderboardDeltas,
        pTarget ? pTarget->UIPanel() : nullptr,
        nSlot);
}

// client.dll:0x210310 (246 B)
panorama::CUIPanelEvent1<PlayerSlot_t>*
CreateUIEvent_DACShowPlayerTooltip(
    panorama::IUIPanelClient* pTarget,
    PlayerSlot_t nSlot) {
    return new panorama::CUIPanelEvent1<PlayerSlot_t>(
        panorama::g_EventType_DACShowPlayerTooltip,
        pTarget ? pTarget->UIPanel() : nullptr,
        nSlot);
}
