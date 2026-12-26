// src: RTTI .?AVCDAC_UI_Party@@ (client.dll): constructor; str "PartyContextMenu".
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_party.h"
#include "../../include/source2/client_panorama_profile_popup_event_parsers.h" // CreateUIEvent_DACPartyShowContextMenu

using namespace panorama;

// client.dll:0x1a5f40
CDAC_UI_Party::CDAC_UI_Party(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID), m_pMemberList(0), m_pInviteList(0)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_party.xml", false, false);
    RegisterForUnhandledEvent(g_Event_DACPartyJoined, this, &CDAC_UI_Party::OnPartyJoined);
    RegisterForUnhandledEvent(g_Event_DACPartyUpdated, this, &CDAC_UI_Party::OnPartyUpdated);
    RegisterForUnhandledEvent(g_Event_DACPartyLeft, this, &CDAC_UI_Party::OnPartyLeft);
    RegisterForUnhandledEvent(g_Event_DACPartyInviteUpdated, this, &CDAC_UI_Party::OnPartyInviteUpdated);
    RegisterForUnhandledEvent(g_Event_DACPartyInvited, this, &CDAC_UI_Party::OnPartyInvited);
    RegisterForUnhandledEvent(g_Event_DACPartyOpenParty, this, &CDAC_UI_Party::OnPartyOpenParty);
    RegisterForUnhandledEvent(g_Event_DACPartyCloseParty, this, &CDAC_UI_Party::OnPartyCloseParty);
    RegisterForUnhandledEvent(g_Event_DACPartyInviteUsers, this, &CDAC_UI_Party::OnPartyInviteUsers);
    RegisterForUnhandledEvent(g_Event_DACCopyPartyCode, this, &CDAC_UI_Party::OnCopyPartyCode);
    RegisterForUnhandledEvent(g_Event_DACShowPartyCode, this, &CDAC_UI_Party::OnShowPartyCode);
    RegisterForUnhandledEvent(g_Event_DACPartyAcceptInvite, this, &CDAC_UI_Party::OnPartyAcceptInvite);
    RegisterForUnhandledEvent(g_Event_DACPartyRefresh, this, &CDAC_UI_Party::OnPartyRefresh);
    RegisterEventHandler(g_Event_DACCreatePartyPreMatchDetails, this, this, &CDAC_UI_Party::OnCreatePartyPreMatchDetails);
    RegisterForUnhandledEvent(g_Event_DACCreateParty, this, &CDAC_UI_Party::OnCreatePartyPreMatchDetails);
    RegisterEventHandler(g_Event_DACJoinPartyCode, this, this, &CDAC_UI_Party::OnJoinPartyCode);
    RegisterEventHandler(g_Event_DACPartyInviteUsers, this, this, &CDAC_UI_Party::OnPartyInviteUsers);
    RegisterEventHandler(g_Event_DACPartyCancelMM, this, this, &CDAC_UI_Party::OnPartyCancelMM);
    RegisterEventHandler(g_Event_DACPartyTeamRename, this, this, &CDAC_UI_Party::OnPartyTeamRename);
    panorama::IUIPanel* pMemberList = m_pPanel->FindChildInLayoutFileRequired("MemberList");
    m_pMemberList = pMemberList ? static_cast<CPanel2D*>(pMemberList->ClientPtr()) : nullptr;
    panorama::IUIPanel* pInviteList = m_pPanel->FindChildInLayoutFileRequired("InviteList");
    m_pInviteList = pInviteList ? static_cast<CPanel2D*>(pInviteList->ClientPtr()) : nullptr;
    panorama::IUIPanel* pPartyContextMenuPanel = m_pPanel->FindChildInLayoutFile("PartyContextMenu");
    CPanel2D* pPartyContextMenu = pPartyContextMenuPanel ? static_cast<CPanel2D*>(pPartyContextMenuPanel->ClientPtr()) : nullptr;
    if (pPartyContextMenu) {
        pPartyContextMenu->SetOnActivate(CreateUIEvent_DACPartyShowContextMenu(pPartyContextMenu));
        pPartyContextMenu->m_pPanel->SetAcceptsFocus(true);
    }
}
