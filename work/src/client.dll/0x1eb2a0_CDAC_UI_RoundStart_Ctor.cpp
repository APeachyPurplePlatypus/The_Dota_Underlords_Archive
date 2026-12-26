// src: RTTI (.?AVCDAC_UI_RoundStart@@) + str "file://{resources}/layout/dac_ui_round_start.xml"
// client.dll:0x1eb2a0 (772 B) - CDAC_UI_RoundStart::CDAC_UI_RoundStart
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"
#include "source2/client_ui_round_start.h"

struct IUIPanelFindTraverseView {
    panorama::IUIPanel* FindChildTraverse(const char* pszID) {
        using Fn = panorama::IUIPanel* (*)(IUIPanelFindTraverseView*, const char*);
        return (*reinterpret_cast<Fn**>(this))[47](this, pszID); // slot 47 (+0x178)
    }
};

extern panorama::CPanoramaSymbol g_Event_RoundStart_10a8f10; // src: client.dll:0x10a8f10
extern panorama::CPanoramaSymbol g_Event_RoundStart_10a9358; // src: client.dll:0x10a9358
extern panorama::CPanoramaSymbol g_Event_RoundStart_10a935c; // src: client.dll:0x10a935c
extern panorama::CPanoramaSymbol g_Event_RoundStart_10a9360; // src: client.dll:0x10a9360
extern panorama::CPanoramaSymbol g_Event_RoundStart_10a9368; // src: client.dll:0x10a9368
extern panorama::CPanoramaSymbol g_Event_RoundStart_10a9364; // src: client.dll:0x10a9364
extern panorama::CPanoramaSymbol g_Event_RoundStart_10a8c80; // src: client.dll:0x10a8c80
extern panorama::CPanoramaSymbol g_Event_RoundStart_10a936c; // src: client.dll:0x10a936c
extern panorama::CPanoramaSymbol g_Event_RoundStart_10a8d54; // src: client.dll:0x10a8d54
extern panorama::CPanoramaSymbol g_Event_RoundStart_10a9370; // src: client.dll:0x10a9370

// guess: helper matching client.dll:0xafe6d0 (CPanel2D::SetDialogVariableInt(const char*, int))
extern void CPanel2D_SetDialogVariableInt(panorama::CPanel2D* pPanel, const char* pszVar, int nValue); // src: client.dll:0xafe6d0

CDAC_UI_RoundStart::CDAC_UI_RoundStart(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_flStartTime(-1.0f)
    , m_bShowing(false)
    , m_bDevRoundStart(false)
    , m_pRoundStartAnim(nullptr)
    , m_nNextTickup(0)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_round_start.xml", false, false);
    m_flDuration = 4.0f;
    panorama::IUIPanel* pChild = reinterpret_cast<IUIPanelFindTraverseView*>(m_pPanel)->FindChildTraverse("RoundStartAnimation");
    m_pRoundStartAnim = pChild ? static_cast<CDAC_UI_Banner_Paintin*>(pChild->ClientPtr()) : nullptr;
    RegisterForUnhandledEvent(g_Event_RoundStart_10a8f10, this, &CDAC_UI_RoundStart::OnMatchStateChanged);
    RegisterForUnhandledEvent(g_Event_RoundStart_10a9358, this, &CDAC_UI_RoundStart::OnShowRoundStartBanner);
    RegisterForUnhandledEvent(g_Event_RoundStart_10a935c, this, &CDAC_UI_RoundStart::OnAddNextGoldPanel);
    RegisterForUnhandledEvent(g_Event_RoundStart_10a9360, this, &CDAC_UI_RoundStart::OnRoundStartEnd);
    RegisterForUnhandledEvent(g_Event_RoundStart_10a9368, this, &CDAC_UI_RoundStart::OnRoundStartDismiss);
    RegisterForUnhandledEvent(g_Event_RoundStart_10a9364, this, &CDAC_UI_RoundStart::OnDevShowRoundStart);
    RegisterForUnhandledEvent(g_Event_RoundStart_10a8c80, this, &CDAC_UI_RoundStart::OnPlayerCombatResult);
    RegisterForUnhandledEvent(g_Event_RoundStart_10a936c, this, &CDAC_UI_RoundStart::OnRoundStartKill);
    RegisterForUnhandledEvent(g_Event_RoundStart_10a8d54, this, &CDAC_UI_RoundStart::OnClosePopOvers);
    RegisterForUnhandledEvent(g_Event_RoundStart_10a9370, this, &CDAC_UI_RoundStart::OnStartTickupSequence);
    CPanel2D_SetDialogVariableInt(this, "roundnum", 1);
}
