// src: RTTI .?AVCDAC_UI_Friend@@ (client.dll): constructor; str "FriendRichPresence".
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_friend.h"

using namespace panorama;

// client.dll:0x141dd0
CDAC_UI_Friend::CDAC_UI_Friend(CPanel2D* pParent, const char* pchPanelID)
    : CDAC_UI_UserControl(pParent, pchPanelID), m_nPartyState(0)
{
    m_pPanel->BLoadLayout("file://{resources}/layout/dac_ui_friend.xml", false, false);
    m_pPanel->SetAcceptsInput(true);
    panorama::IUIPanel* pFriendAvatarImage = m_pPanel->FindChildInLayoutFileRequired("FriendAvatarImage");
    m_pFriendAvatarImage = pFriendAvatarImage ? static_cast<CPanel2D*>(pFriendAvatarImage->ClientPtr()) : nullptr;
    panorama::IUIPanel* pEmptyPanel = m_pPanel->FindChildInLayoutFileRequired("EmptyPanel");
    m_pEmptyPanel = pEmptyPanel ? static_cast<CPanel2D*>(pEmptyPanel->ClientPtr()) : nullptr;
    panorama::IUIPanel* pFriendName = m_pPanel->FindChildInLayoutFileRequired("FriendName");
    m_pFriendName = pFriendName ? static_cast<CPanel2D*>(pFriendName->ClientPtr()) : nullptr;
    panorama::IUIPanel* pFriendNickname = m_pPanel->FindChildInLayoutFileRequired("FriendNickname");
    m_pFriendNickname = pFriendNickname ? static_cast<CPanel2D*>(pFriendNickname->ClientPtr()) : nullptr;
    panorama::IUIPanel* pFriendRichPresence = m_pPanel->FindChildInLayoutFileRequired("FriendRichPresence");
    m_pFriendRichPresence = pFriendRichPresence ? static_cast<CPanel2D*>(pFriendRichPresence->ClientPtr()) : nullptr;
    UpdateFriend();
    RegisterForUnhandledEvent(g_Event_DACFriendStatusChanged, this, &CDAC_UI_Friend::OnFriendStatusChanged);
    RegisterForUnhandledEvent(g_Event_DACPartyUpdated, this, &CDAC_UI_Friend::OnPartyChanged);
    RegisterForUnhandledEvent(g_Event_DACPartyLeft, this, &CDAC_UI_Friend::OnPartyChanged);
    RegisterForUnhandledEvent(g_Event_DACPartyJoined, this, &CDAC_UI_Friend::OnPartyChanged);
}
