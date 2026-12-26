// src: RTTI .?AVCDAC_UI_PartyMember@@ (client.dll): constructor;
//      str "file://{resources}/layout/dac_ui_party_member.xml", "PlayerInfo", "SoloFriend", "PartyMember".
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_panels.h"

using namespace panorama;

// client.dll:0x1ab080
CDAC_UI_PartyMember::CDAC_UI_PartyMember(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID), m_pPlayerInfo(nullptr), m_pMember(nullptr), m_nMemberIndex(0)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_party_member.xml", false, false);
    RegisterEventHandler(g_Event_DACPartyMemberToggleType, this, this, &CDAC_UI_PartyMember::OnToggleType);
    RegisterForUnhandledEvent(g_Event_DACPartyMemberToggleReady, this, &CDAC_UI_PartyMember::OnToggleReady);
    RegisterEventHandler(g_Event_DACPartyMemberReportInvalidVersion, this, this,
                         &CDAC_UI_PartyMember::OnReportInvalidVersion);
    IUIPanel* pPlayerInfo = m_pPanel->FindChildInLayoutFileRequired("PlayerInfo");
    m_pPlayerInfo = pPlayerInfo ? static_cast<CPanel2D*>(pPlayerInfo->ClientPtr()) : nullptr;
    m_pPlayerInfo->m_pPanel->AddClass("SoloFriend");
    m_pPlayerInfo->m_pPanel->AddClass("PartyMember");
}
