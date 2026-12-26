#pragma once
// src: RTTI (.?AV?$CUIEvent1@V?$CPanelPtr@VCPanel2D@panorama@@@panorama@@@panorama@@,
//            .?AV?$CUIEvent2@IV?$CPanelPtr@VCPanel2D@panorama@@@panorama@@@panorama@@,
//            .?AV?$CUIEvent2@HVPlayerSlot_t@@@panorama@@,
//            .?AV?$CUIEvent3@IVPlayerSlot_t@@I@panorama@@,
//            .?AV?$CUIEvent4@IW4EDuosMessageType@@W4EDuosMessageTargetType@@I@panorama@@,
//            .?AV?$CUIPanelEvent2@W4EUnitKeyword@@VPlayerSlot_t@@@panorama@@,
//            .?AV?$CUIPanelEvent3@HVPlayerSlot_t@@_N@panorama@@,
//            .?AVCUIEvent0@panorama@@ in client.dll)
//      str ("VRTouchApproachStart", "VRTouchApproachStop",
//           "DACShowBattlePassRewardInspector", "DACAttachRewardLineProgressParticle",
//           "DACRewardLineItemDestroyed", "DACTeammateDuosMessage",
//           "DACPlayerWinStreak", "DACPlayerLevelUp", "DACPlayerAcquiredItem",
//           "DACShowRoundOverScreen", "DACShowSynergyPopup", "DACShowSynergyTooltip",
//           "ScoreboardVisible", "Visible")
// Canonical Panorama UI event factories & panel-class toggle dispatchers
// (reads panorama_event.h and panorama_panel2d.h 100% read-only).

#include "panorama_event.h"
#include "panorama_panel2d.h"
#include "client_player_slot.h" // PlayerSlot_t

#ifndef PROTOBUF_dac_5fgamemessages_2eproto__INCLUDED // the generated dac_gamemessages.pb.h defines it
enum EDuosMessageType : int32_t {};
enum EDuosMessageTargetType : int32_t {};
#endif
enum EUnitKeyword : int;

namespace panorama {

// Matches work/src/tus/panorama_uievent_instances.cpp identically (0 ODR)
template <typename T0, typename T1, typename T2, typename T3>
class CUIEvent4 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    typename CUIEventArgTraits<T2>::StorageType m_Arg2;
    typename CUIEventArgTraits<T3>::StorageType m_Arg3;
    CUIEvent4(CUIEventType eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2, T3 a3)
        : CUIEventBase(eventType, pTarget) { UIEventArgSet(m_Arg0, a0); UIEventArgSet(m_Arg1, a1); UIEventArgSet(m_Arg2, a2); UIEventArgSet(m_Arg3, a3); }
    virtual ~CUIEvent4() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0); CUIEventArgTraits<T1>::Clear(m_Arg1);
        CUIEventArgTraits<T2>::Clear(m_Arg2); CUIEventArgTraits<T3>::Clear(m_Arg3);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIEvent4<T0, T1, T2, T3>(GetEventType(), GetTargetPanelPtr().Get(),
                                             CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                             CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1, T2, T3)> fn(del);
        return fn(CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                  CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3));
    }
};

// The event target argument of the CreateUIEvent_* factories is the panel's client interface: panorama::IUIPanelClient
// (panorama/panel2d.h; slot 0 = UIPanel(), the panel the event targets).

// The engine (client.dll:0x1121670) is ::g_pUIEngine (panorama/iuiengine.h); IUIEngine slot 50 is DispatchEvent.

// Registered event type IDs (client.dll .bss)
extern CUIEventType g_EventType_VRTouchApproachStart;                   // src: client.dll:0x10a8264
extern CUIEventType g_EventType_VRTouchApproachStop;                    // src: client.dll:0x10a8268
extern CUIEventType g_EventType_DACShowBattlePassRewardInspector;       // src: client.dll:0x10a8580
extern CUIEventType g_EventType_DACAttachRewardLineProgressParticle;    // src: client.dll:0x10a8588
extern CUIEventType g_EventType_DACRewardLineItemDestroyed;             // src: client.dll:0x10a858c
extern CUIEventType g_EventType_DACTeammateDuosMessage;                 // src: client.dll:0x10a8bd0
extern CUIEventType g_EventType_DACPlayerWinStreak;                     // src: client.dll:0x10a8c84
extern CUIEventType g_EventType_DACPlayerLevelUp;                       // src: client.dll:0x10a8c88
extern CUIEventType g_EventType_DACPlayerAcquiredItem;                  // src: client.dll:0x10a8c90
extern CUIEventType g_EventType_DACShowRoundOverScreen;                 // src: client.dll:0x10a8ba8
extern CUIEventType g_EventType_DACShowSynergyPopup;                    // src: client.dll:0x10a9160
extern CUIEventType g_EventType_DACShowSynergyTooltip;                  // src: client.dll:0x10a9570
extern CUIEventType g_EventType_DACShowScoreboard;                      // src: client.dll:0x10a8f74
extern CUIEventType g_EventType_DACHideScoreboard;                      // src: client.dll:0x10a8f78
extern CUIEventType g_EventType_DACOpenPuzzleShop;                      // src: client.dll:0x10a92fc
extern CUIEventType g_EventType_DACClosePuzzleShop;                     // src: client.dll:0x10a9300
extern CUIEventType g_EventType_DACOpenShop;                            // src: client.dll:0x10a95c8
extern CUIEventType g_EventType_DACCloseShop;                           // src: client.dll:0x10a95cc

} // namespace panorama

// 12 typed UIEvent factories (client.dll:0x0775e0..0x20f560)
panorama::CUIEvent2<uint32_t, panorama::CPanelPtr<panorama::CPanel2D>>*
CreateUIEvent_VRTouchApproachStart(panorama::IUIPanelClient* pTarget, uint32_t nHand, panorama::CPanelPtr<panorama::CPanel2D> hPanel); // src: client.dll:0x0775e0

panorama::CUIEvent2<uint32_t, panorama::CPanelPtr<panorama::CPanel2D>>*
CreateUIEvent_VRTouchApproachStop(panorama::IUIPanelClient* pTarget, uint32_t nHand, panorama::CPanelPtr<panorama::CPanel2D> hPanel); // src: client.dll:0x077740

panorama::CUIEvent1<panorama::CPanelPtr<panorama::CPanel2D>>*
CreateUIEvent_DACShowBattlePassRewardInspector(panorama::IUIPanelClient* pTarget, panorama::CPanelPtr<panorama::CPanel2D> hPanel); // src: client.dll:0x095680

panorama::CUIEvent1<panorama::CPanelPtr<panorama::CPanel2D>>*
CreateUIEvent_DACAttachRewardLineProgressParticle(panorama::IUIPanelClient* pTarget, panorama::CPanelPtr<panorama::CPanel2D> hPanel); // src: client.dll:0x095ea0

panorama::CUIEvent1<panorama::CPanelPtr<panorama::CPanel2D>>*
CreateUIEvent_DACRewardLineItemDestroyed(panorama::IUIPanelClient* pTarget, panorama::CPanelPtr<panorama::CPanel2D> hPanel); // src: client.dll:0x095fa0

panorama::CUIEvent4<uint32_t, EDuosMessageType, EDuosMessageTargetType, uint32_t>*
CreateUIEvent_DACTeammateDuosMessage(panorama::IUIPanelClient* pTarget, uint32_t nSender, EDuosMessageType eMsgType, EDuosMessageTargetType eTargetType, uint32_t nValue); // src: client.dll:0x131130

panorama::CUIEvent3<uint32_t, PlayerSlot_t, uint32_t>*
CreateUIEvent_DACPlayerWinStreak(panorama::IUIPanelClient* pTarget, uint32_t nNotificationID, PlayerSlot_t nSlot, uint32_t nStreak); // src: client.dll:0x133f90

panorama::CUIEvent3<uint32_t, PlayerSlot_t, uint32_t>*
CreateUIEvent_DACPlayerLevelUp(panorama::IUIPanelClient* pTarget, uint32_t nNotificationID, PlayerSlot_t nSlot, uint32_t nLevel); // src: client.dll:0x134240

panorama::CUIEvent3<uint32_t, PlayerSlot_t, uint32_t>*
CreateUIEvent_DACPlayerAcquiredItem(panorama::IUIPanelClient* pTarget, uint32_t nNotificationID, PlayerSlot_t nSlot, uint32_t nItemID); // src: client.dll:0x134780

panorama::CUIEvent2<int32_t, PlayerSlot_t>*
CreateUIEvent_DACShowRoundOverScreen(panorama::IUIPanelClient* pTarget, int32_t nRound, PlayerSlot_t nSlot); // src: client.dll:0x139720

panorama::CUIPanelEvent2<EUnitKeyword, PlayerSlot_t>*
CreateUIEvent_DACShowSynergyPopup(panorama::IUIPanelClient* pTarget, EUnitKeyword eKeyword, PlayerSlot_t nSlot); // src: client.dll:0x1b8d00

panorama::CUIPanelEvent3<int32_t, PlayerSlot_t, bool>*
CreateUIEvent_DACShowSynergyTooltip(panorama::IUIPanelClient* pTarget, int32_t nKeyword, PlayerSlot_t nSlot, bool bHighlightNext); // src: client.dll:0x20f560

// 3 panel-class toggle event dispatchers (client.dll:0x157220, 0x1df380, 0x217bd0)
bool OnToggleScoreboardVisibility(panorama::CPanel2D* pPanel); // src: client.dll:0x157220
bool OnTogglePuzzleShopVisibility(panorama::CPanel2D* pPanel); // src: client.dll:0x1df380
bool OnToggleShopVisibility(panorama::CPanel2D* pPanel);       // src: client.dll:0x217bd0
