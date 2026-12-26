// src: RTTI + str (12 Panorama UIEvent/UIPanelEvent factories + 3 HasClass->DispatchEvent(CUIEvent0)
//                  toggle dispatchers in client.dll:0x0775e0..0x217bd0, 15 rows / 3,864 B)
//      reads panorama_event.h and panorama_panel2d.h 100% read-only.
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_panorama_uievent_factories.h"

// client.dll:0x0775e0 (252 B)
panorama::CUIEvent2<uint32_t, panorama::CPanelPtr<panorama::CPanel2D>>*
CreateUIEvent_VRTouchApproachStart(
    panorama::IUIPanelClient* pTarget,
    uint32_t nHand,
    panorama::CPanelPtr<panorama::CPanel2D> hPanel) {
    return new panorama::CUIEvent2<uint32_t, panorama::CPanelPtr<panorama::CPanel2D>>(
        panorama::g_EventType_VRTouchApproachStart,
        pTarget ? pTarget->UIPanel() : nullptr,
        nHand, hPanel);
}

// client.dll:0x077740 (252 B)
panorama::CUIEvent2<uint32_t, panorama::CPanelPtr<panorama::CPanel2D>>*
CreateUIEvent_VRTouchApproachStop(
    panorama::IUIPanelClient* pTarget,
    uint32_t nHand,
    panorama::CPanelPtr<panorama::CPanel2D> hPanel) {
    return new panorama::CUIEvent2<uint32_t, panorama::CPanelPtr<panorama::CPanel2D>>(
        panorama::g_EventType_VRTouchApproachStop,
        pTarget ? pTarget->UIPanel() : nullptr,
        nHand, hPanel);
}

// client.dll:0x095680 (253 B)
panorama::CUIEvent1<panorama::CPanelPtr<panorama::CPanel2D>>*
CreateUIEvent_DACShowBattlePassRewardInspector(
    panorama::IUIPanelClient* pTarget,
    panorama::CPanelPtr<panorama::CPanel2D> hPanel) {
    return new panorama::CUIEvent1<panorama::CPanelPtr<panorama::CPanel2D>>(
        panorama::g_EventType_DACShowBattlePassRewardInspector,
        pTarget ? pTarget->UIPanel() : nullptr,
        hPanel);
}

// client.dll:0x095ea0 (253 B)
panorama::CUIEvent1<panorama::CPanelPtr<panorama::CPanel2D>>*
CreateUIEvent_DACAttachRewardLineProgressParticle(
    panorama::IUIPanelClient* pTarget,
    panorama::CPanelPtr<panorama::CPanel2D> hPanel) {
    return new panorama::CUIEvent1<panorama::CPanelPtr<panorama::CPanel2D>>(
        panorama::g_EventType_DACAttachRewardLineProgressParticle,
        pTarget ? pTarget->UIPanel() : nullptr,
        hPanel);
}

// client.dll:0x095fa0 (253 B)
panorama::CUIEvent1<panorama::CPanelPtr<panorama::CPanel2D>>*
CreateUIEvent_DACRewardLineItemDestroyed(
    panorama::IUIPanelClient* pTarget,
    panorama::CPanelPtr<panorama::CPanel2D> hPanel) {
    return new panorama::CUIEvent1<panorama::CPanelPtr<panorama::CPanel2D>>(
        panorama::g_EventType_DACRewardLineItemDestroyed,
        pTarget ? pTarget->UIPanel() : nullptr,
        hPanel);
}

// client.dll:0x131130 (272 B)
panorama::CUIEvent4<uint32_t, EDuosMessageType, EDuosMessageTargetType, uint32_t>*
CreateUIEvent_DACTeammateDuosMessage(
    panorama::IUIPanelClient* pTarget,
    uint32_t nSender,
    EDuosMessageType eMsgType,
    EDuosMessageTargetType eTargetType,
    uint32_t nValue) {
    return new panorama::CUIEvent4<uint32_t, EDuosMessageType, EDuosMessageTargetType, uint32_t>(
        panorama::g_EventType_DACTeammateDuosMessage,
        pTarget ? pTarget->UIPanel() : nullptr,
        nSender, eMsgType, eTargetType, nValue);
}

// client.dll:0x133f90 (266 B)
panorama::CUIEvent3<uint32_t, PlayerSlot_t, uint32_t>*
CreateUIEvent_DACPlayerWinStreak(
    panorama::IUIPanelClient* pTarget,
    uint32_t nNotificationID,
    PlayerSlot_t nSlot,
    uint32_t nStreak) {
    return new panorama::CUIEvent3<uint32_t, PlayerSlot_t, uint32_t>(
        panorama::g_EventType_DACPlayerWinStreak,
        pTarget ? pTarget->UIPanel() : nullptr,
        nNotificationID, nSlot, nStreak);
}

// client.dll:0x134240 (266 B)
panorama::CUIEvent3<uint32_t, PlayerSlot_t, uint32_t>*
CreateUIEvent_DACPlayerLevelUp(
    panorama::IUIPanelClient* pTarget,
    uint32_t nNotificationID,
    PlayerSlot_t nSlot,
    uint32_t nLevel) {
    return new panorama::CUIEvent3<uint32_t, PlayerSlot_t, uint32_t>(
        panorama::g_EventType_DACPlayerLevelUp,
        pTarget ? pTarget->UIPanel() : nullptr,
        nNotificationID, nSlot, nLevel);
}

// client.dll:0x134780 (266 B)
panorama::CUIEvent3<uint32_t, PlayerSlot_t, uint32_t>*
CreateUIEvent_DACPlayerAcquiredItem(
    panorama::IUIPanelClient* pTarget,
    uint32_t nNotificationID,
    PlayerSlot_t nSlot,
    uint32_t nItemID) {
    return new panorama::CUIEvent3<uint32_t, PlayerSlot_t, uint32_t>(
        panorama::g_EventType_DACPlayerAcquiredItem,
        pTarget ? pTarget->UIPanel() : nullptr,
        nNotificationID, nSlot, nItemID);
}

// client.dll:0x139720 (246 B)
panorama::CUIEvent2<int32_t, PlayerSlot_t>*
CreateUIEvent_DACShowRoundOverScreen(
    panorama::IUIPanelClient* pTarget,
    int32_t nRound,
    PlayerSlot_t nSlot) {
    return new panorama::CUIEvent2<int32_t, PlayerSlot_t>(
        panorama::g_EventType_DACShowRoundOverScreen,
        pTarget ? pTarget->UIPanel() : nullptr,
        nRound, nSlot);
}

// client.dll:0x1b8d00 (246 B)
panorama::CUIPanelEvent2<EUnitKeyword, PlayerSlot_t>*
CreateUIEvent_DACShowSynergyPopup(
    panorama::IUIPanelClient* pTarget,
    EUnitKeyword eKeyword,
    PlayerSlot_t nSlot) {
    return new panorama::CUIPanelEvent2<EUnitKeyword, PlayerSlot_t>(
        panorama::g_EventType_DACShowSynergyPopup,
        pTarget ? pTarget->UIPanel() : nullptr,
        eKeyword, nSlot);
}

// client.dll:0x20f560 (268 B)
panorama::CUIPanelEvent3<int32_t, PlayerSlot_t, bool>*
CreateUIEvent_DACShowSynergyTooltip(
    panorama::IUIPanelClient* pTarget,
    int32_t nKeyword,
    PlayerSlot_t nSlot,
    bool bHighlightNext) {
    return new panorama::CUIPanelEvent3<int32_t, PlayerSlot_t, bool>(
        panorama::g_EventType_DACShowSynergyTooltip,
        pTarget ? pTarget->UIPanel() : nullptr,
        nKeyword, nSlot, bHighlightNext);
}

// client.dll:0x157220 (239 B)
bool OnToggleScoreboardVisibility(panorama::CPanel2D* pPanel) {
    if (pPanel->m_pPanel->HasClass("ScoreboardVisible")) {
        panorama::IUIEngine* pEngine = g_pUIEngine;
        pEngine->DispatchEvent(new panorama::CUIEvent0(panorama::g_EventType_DACHideScoreboard, nullptr));
    } else {
        panorama::IUIEngine* pEngine = g_pUIEngine;
        pEngine->DispatchEvent(new panorama::CUIEvent0(panorama::g_EventType_DACShowScoreboard, nullptr));
    }
    return true;
}

// client.dll:0x1df380 (239 B)
bool OnTogglePuzzleShopVisibility(panorama::CPanel2D* pPanel) {
    if (pPanel->m_pPanel->HasClass("Visible")) {
        panorama::IUIEngine* pEngine = g_pUIEngine;
        pEngine->DispatchEvent(new panorama::CUIEvent0(panorama::g_EventType_DACClosePuzzleShop, nullptr));
    } else {
        panorama::IUIEngine* pEngine = g_pUIEngine;
        pEngine->DispatchEvent(new panorama::CUIEvent0(panorama::g_EventType_DACOpenPuzzleShop, nullptr));
    }
    return true;
}

// client.dll:0x217bd0 (239 B)
bool OnToggleShopVisibility(panorama::CPanel2D* pPanel) {
    if (pPanel->m_pPanel->HasClass("Visible")) {
        panorama::IUIEngine* pEngine = g_pUIEngine;
        pEngine->DispatchEvent(new panorama::CUIEvent0(panorama::g_EventType_DACCloseShop, nullptr));
    } else {
        panorama::IUIEngine* pEngine = g_pUIEngine;
        pEngine->DispatchEvent(new panorama::CUIEvent0(panorama::g_EventType_DACOpenShop, nullptr));
    }
    return true;
}
