// src: RTTI class hierarchies and scalar deleting destructors of the listed classes (client/server/host game modules).
// Each instance below derives from its RTTI base chain; member layout past the nearest base with a known size is not
// recovered, so the bytes between are typed unk<offset> members checked by static_assert against the shipped delete size.
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);

// src: RTTI CTraceFilter
class CTraceFilter {
public:
  virtual ~CTraceFilter() {}
  CTraceFilter();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
};
// src: RTTI panorama::IUIPanelClient
namespace panorama {
class IUIPanelClient {
public:
  virtual ~IUIPanelClient();
};
}
// src: RTTI panorama::CPanel2D
namespace panorama {
class CPanel2D : public panorama::IUIPanelClient {
public:
  virtual ~CPanel2D();
};
}
// src: RTTI CUI_Page
class CUI_Page : public panorama::CPanel2D {
public:
  virtual ~CUI_Page() {}
};
// src: RTTI CDAC_DB_Page
class CDAC_DB_Page : public CUI_Page {
public:
  virtual ~CDAC_DB_Page() {}
};
// src: RTTI CDAC_DB_Page_Heropedia
class CDAC_DB_Page_Heropedia : public CDAC_DB_Page {
public:
  virtual ~CDAC_DB_Page_Heropedia() {}
  CDAC_DB_Page_Heropedia();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
};
// src: RTTI CDAC_DB_Page_Heropedia_Items_ByName
class CDAC_DB_Page_Heropedia_Items_ByName : public CDAC_DB_Page {
public:
  virtual ~CDAC_DB_Page_Heropedia_Items_ByName() {}
  CDAC_DB_Page_Heropedia_Items_ByName();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
};
// src: RTTI panorama::CRenderPanel
namespace panorama {
class CRenderPanel : public panorama::CPanel2D {
public:
  virtual ~CRenderPanel();
};
}
// src: RTTI CDAC_UI_ScenePanel
class CDAC_UI_ScenePanel : public panorama::CRenderPanel {
public:
  virtual ~CDAC_UI_ScenePanel();
};
// src: RTTI CDAC_UI_BannerPreviewScenePanel
class CDAC_UI_BannerPreviewScenePanel : public CDAC_UI_ScenePanel {
public:
  virtual ~CDAC_UI_BannerPreviewScenePanel() {}
  CDAC_UI_BannerPreviewScenePanel();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
  uint64_t unk80;
  uint64_t unk88;
  uint64_t unk90;
  uint64_t unk98;
  uint64_t unka0;
  uint64_t unka8;
  uint64_t unkb0;
  uint64_t unkb8;
};
// src: RTTI CDAC_DB_Page_Profile
class CDAC_DB_Page_Profile : public CDAC_DB_Page {
public:
  virtual ~CDAC_DB_Page_Profile() {}
  CDAC_DB_Page_Profile();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
};
// src: RTTI CDAC_DB_Page_Zoo
class CDAC_DB_Page_Zoo : public CDAC_DB_Page {
public:
  virtual ~CDAC_DB_Page_Zoo() {}
  CDAC_DB_Page_Zoo();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
};
// src: RTTI panorama::CContextMenu
namespace panorama {
class CContextMenu : public panorama::CPanel2D {
public:
  virtual ~CContextMenu();
};
}
// src: RTTI CUI_ContextMenu_Base
class CUI_ContextMenu_Base : public panorama::CContextMenu {
public:
  virtual ~CUI_ContextMenu_Base() {}
};
// src: RTTI CUI_ContextMenu_Script
class CUI_ContextMenu_Script : public CUI_ContextMenu_Base {
public:
  virtual ~CUI_ContextMenu_Script() {}
  CUI_ContextMenu_Script();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
};
// src: RTTI CDAC_UI_HudPlayerIcons
class CDAC_UI_HudPlayerIcons : public panorama::CPanel2D {
public:
  virtual ~CDAC_UI_HudPlayerIcons() {}
  CDAC_UI_HudPlayerIcons();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
  uint64_t unk80;
  uint64_t unk88;
  uint64_t unk90;
  uint64_t unk98;
  uint64_t unka0;
};
// src: RTTI CDAC_UI_LeaderboardEntry
class CDAC_UI_LeaderboardEntry : public panorama::CPanel2D {
public:
  virtual ~CDAC_UI_LeaderboardEntry() {}
  CDAC_UI_LeaderboardEntry();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
};
// src: RTTI CDAC_UI_MiniProfile
class CDAC_UI_MiniProfile : public panorama::CPanel2D {
public:
  virtual ~CDAC_UI_MiniProfile() {}
  CDAC_UI_MiniProfile();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
};
// src: RTTI CDAC_UI_ParticleProgressBar
class CDAC_UI_ParticleProgressBar : public panorama::CPanel2D {
public:
  virtual ~CDAC_UI_ParticleProgressBar() {}
  CDAC_UI_ParticleProgressBar();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
};
// src: RTTI CDAC_UI_PartyMember
class CDAC_UI_PartyMember : public panorama::CPanel2D {
public:
  virtual ~CDAC_UI_PartyMember() {}
  CDAC_UI_PartyMember();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
};
// src: RTTI CUI_Popup
class CUI_Popup : public panorama::CPanel2D {
public:
  virtual ~CUI_Popup();
};
// src: RTTI CDAC_UI_Popup_Ability
class CDAC_UI_Popup_Ability : public CUI_Popup {
public:
  virtual ~CDAC_UI_Popup_Ability() {}
  CDAC_UI_Popup_Ability();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
};
// src: RTTI CDAC_UI_Popup_Battlepass_S1_Intro
class CDAC_UI_Popup_Battlepass_S1_Intro : public CUI_Popup {
public:
  virtual ~CDAC_UI_Popup_Battlepass_S1_Intro() {}
  CDAC_UI_Popup_Battlepass_S1_Intro();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
};
// src: RTTI CDAC_UI_Popup_CityCrawl_Prestige
class CDAC_UI_Popup_CityCrawl_Prestige : public CUI_Popup {
public:
  virtual ~CDAC_UI_Popup_CityCrawl_Prestige() {}
  CDAC_UI_Popup_CityCrawl_Prestige();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
};
// src: RTTI CDAC_UI_Popup_CityCrawl_Zone_Reward
class CDAC_UI_Popup_CityCrawl_Zone_Reward : public CUI_Popup {
public:
  virtual ~CDAC_UI_Popup_CityCrawl_Zone_Reward() {}
  CDAC_UI_Popup_CityCrawl_Zone_Reward();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
};
// src: RTTI CDAC_UI_Popup_FriendCode
class CDAC_UI_Popup_FriendCode : public CUI_Popup {
public:
  virtual ~CDAC_UI_Popup_FriendCode() {}
  CDAC_UI_Popup_FriendCode();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
};
// src: RTTI CDAC_UI_Popup_FriendCodeAddPopup
class CDAC_UI_Popup_FriendCodeAddPopup : public CUI_Popup {
public:
  virtual ~CDAC_UI_Popup_FriendCodeAddPopup() {}
  CDAC_UI_Popup_FriendCodeAddPopup();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
};
// src: RTTI CDAC_UI_Popup_Map_Challenge
class CDAC_UI_Popup_Map_Challenge : public CUI_Popup {
public:
  virtual ~CDAC_UI_Popup_Map_Challenge() {}
  CDAC_UI_Popup_Map_Challenge();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
  uint64_t unk80;
  uint64_t unk88;
  uint64_t unk90;
  uint64_t unk98;
};
// src: RTTI CDAC_UI_Popup_PartyInviteFriend
class CDAC_UI_Popup_PartyInviteFriend : public CUI_Popup {
public:
  virtual ~CDAC_UI_Popup_PartyInviteFriend() {}
  CDAC_UI_Popup_PartyInviteFriend();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
};
// src: RTTI CDAC_UI_Popup_Player_State
class CDAC_UI_Popup_Player_State : public CUI_Popup {
public:
  virtual ~CDAC_UI_Popup_Player_State() {}
  CDAC_UI_Popup_Player_State();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
};
// src: RTTI CDAC_UI_Popup_Support_Grant
class CDAC_UI_Popup_Support_Grant : public CUI_Popup {
public:
  virtual ~CDAC_UI_Popup_Support_Grant() {}
  CDAC_UI_Popup_Support_Grant();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
};
// src: RTTI CDAC_UI_Rank_Icon
class CDAC_UI_Rank_Icon : public panorama::CPanel2D {
public:
  virtual ~CDAC_UI_Rank_Icon() {}
  CDAC_UI_Rank_Icon();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
};
// src: RTTI CDAC_UI_SwipePanel
class CDAC_UI_SwipePanel : public panorama::CPanel2D {
public:
  virtual ~CDAC_UI_SwipePanel() {}
  CDAC_UI_SwipePanel();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
};
// src: RTTI panorama::CTooltip
namespace panorama {
class CTooltip : public panorama::CPanel2D {
public:
  virtual ~CTooltip();
};
}
// src: RTTI CUI_Tooltip_Base
class CUI_Tooltip_Base : public panorama::CTooltip {
public:
  virtual ~CUI_Tooltip_Base() {}
};
// src: RTTI CDAC_UI_Tooltip_Player
class CDAC_UI_Tooltip_Player : public CUI_Tooltip_Base {
public:
  virtual ~CDAC_UI_Tooltip_Player() {}
  CDAC_UI_Tooltip_Player();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
};
// src: RTTI CDAC_UI_Tooltip_Synergy
class CDAC_UI_Tooltip_Synergy : public CUI_Tooltip_Base {
public:
  virtual ~CDAC_UI_Tooltip_Synergy() {}
  CDAC_UI_Tooltip_Synergy();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
};
// src: RTTI CDAC_UI_UnderlordConfig
class CDAC_UI_UnderlordConfig : public panorama::CPanel2D {
public:
  virtual ~CDAC_UI_UnderlordConfig() {}
  CDAC_UI_UnderlordConfig();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
};
// src: RTTI CDAC_UI_UnderlordStatus
class CDAC_UI_UnderlordStatus : public panorama::CPanel2D {
public:
  virtual ~CDAC_UI_UnderlordStatus() {}
  CDAC_UI_UnderlordStatus();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
  uint64_t unk80;
  uint64_t unk88;
  uint64_t unk90;
  uint64_t unk98;
  uint64_t unka0;
  uint64_t unka8;
  uint64_t unkb0;
  uint64_t unkb8;
  uint64_t unkc0;
  uint64_t unkc8;
  uint64_t unkd0;
  uint64_t unkd8;
  uint64_t unke0;
  uint64_t unke8;
  uint64_t unkf0;
  uint64_t unkf8;
  uint64_t unk100;
  uint64_t unk108;
  uint64_t unk110;
  uint64_t unk118;
  uint64_t unk120;
  uint64_t unk128;
};
// src: RTTI CTimeOfDayDynamicKeys
class CTimeOfDayDynamicKeys {
public:
  virtual ~CTimeOfDayDynamicKeys() {}
  CTimeOfDayDynamicKeys();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
  uint64_t unk80;
};
// src: RTTI CTimeOfDayDynamicValues
class CTimeOfDayDynamicValues {
public:
  virtual ~CTimeOfDayDynamicValues() {}
  CTimeOfDayDynamicValues();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
  uint64_t unk80;
  uint64_t unk88;
  uint64_t unk90;
  uint64_t unk98;
  uint64_t unka0;
  uint64_t unka8;
  uint64_t unkb0;
  uint64_t unkb8;
  uint64_t unkc0;
  uint64_t unkc8;
  uint64_t unkd0;
  uint64_t unkd8;
  uint64_t unke0;
  uint64_t unke8;
  uint64_t unkf0;
  uint64_t unkf8;
  uint64_t unk100;
  uint64_t unk108;
  uint64_t unk110;
};
// src: RTTI CTraceFilterSimple
class CTraceFilterSimple : public CTraceFilter {
public:
  virtual ~CTraceFilterSimple() {}
};
// src: RTTI CTraceFilterNoCombatCharacters
class CTraceFilterNoCombatCharacters : public CTraceFilterSimple {
public:
  virtual ~CTraceFilterNoCombatCharacters() {}
  CTraceFilterNoCombatCharacters();
  uint64_t unk30;
  uint64_t unk38;
};
// src: RTTI IGameEventListener2
class IGameEventListener2 {
public:
  virtual ~IGameEventListener2();
};
// src: RTTI CGameEventListener
class CGameEventListener : public IGameEventListener2 {
public:
  virtual ~CGameEventListener();
};
// src: RTTI CGameParticleManager
class CGameParticleManager : public CGameEventListener {
public:
  virtual ~CGameParticleManager();
};
// src: RTTI CDAC_ParticleManager
class CDAC_ParticleManager : public CGameParticleManager {
public:
  virtual ~CDAC_ParticleManager() {}
  CDAC_ParticleManager();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
  uint64_t unk80;
  uint64_t unk88;
  uint64_t unk90;
  uint64_t unk98;
  uint64_t unka0;
};
// src: RTTI CTraceFilterSkipPlayerAndViewModel
class CTraceFilterSkipPlayerAndViewModel : public CTraceFilter {
public:
  virtual ~CTraceFilterSkipPlayerAndViewModel() {}
  CTraceFilterSkipPlayerAndViewModel();
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
};
// src: RTTI IProceduralLayerRenderer
class IProceduralLayerRenderer {
public:
  virtual ~IProceduralLayerRenderer() {}
};
// src: RTTI CDotaSunShadowRenderer
class CDotaSunShadowRenderer : public IProceduralLayerRenderer {
public:
  virtual ~CDotaSunShadowRenderer() {}
  CDotaSunShadowRenderer();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
  uint64_t unk80;
  uint64_t unk88;
  uint64_t unk90;
  uint64_t unk98;
  uint64_t unka0;
  uint64_t unka8;
  uint64_t unkb0;
  uint64_t unkb8;
  uint64_t unkc0;
  uint64_t unkc8;
  uint64_t unkd0;
  uint64_t unkd8;
  uint64_t unke0;
  uint64_t unke8;
  uint64_t unkf0;
  uint64_t unkf8;
  uint64_t unk100;
  uint64_t unk108;
  uint64_t unk110;
  uint64_t unk118;
  uint64_t unk120;
  uint64_t unk128;
  uint64_t unk130;
  uint64_t unk138;
  uint64_t unk140;
  uint64_t unk148;
  uint64_t unk150;
  uint64_t unk158;
  uint64_t unk160;
  uint64_t unk168;
  uint64_t unk170;
  uint64_t unk178;
  uint64_t unk180;
  uint64_t unk188;
  uint64_t unk190;
  uint64_t unk198;
  uint64_t unk1a0;
  uint64_t unk1a8;
  uint64_t unk1b0;
  uint64_t unk1b8;
  uint64_t unk1c0;
  uint64_t unk1c8;
  uint64_t unk1d0;
  uint64_t unk1d8;
  uint64_t unk1e0;
  uint64_t unk1e8;
  uint64_t unk1f0;
  uint64_t unk1f8;
  uint64_t unk200;
  uint64_t unk208;
  uint64_t unk210;
  uint64_t unk218;
  uint64_t unk220;
  uint64_t unk228;
  uint64_t unk230;
  uint64_t unk238;
  uint64_t unk240;
  uint64_t unk248;
  uint64_t unk250;
  uint64_t unk258;
  uint64_t unk260;
  uint64_t unk268;
  uint64_t unk270;
  uint64_t unk278;
  uint64_t unk280;
  uint64_t unk288;
  uint64_t unk290;
  uint64_t unk298;
  uint64_t unk2a0;
  uint64_t unk2a8;
  uint64_t unk2b0;
  uint64_t unk2b8;
  uint64_t unk2c0;
  uint64_t unk2c8;
  uint64_t unk2d0;
  uint64_t unk2d8;
  uint64_t unk2e0;
  uint64_t unk2e8;
  uint64_t unk2f0;
  uint64_t unk2f8;
  uint64_t unk300;
  uint64_t unk308;
  uint64_t unk310;
  uint64_t unk318;
  uint64_t unk320;
  uint64_t unk328;
  uint64_t unk330;
  uint64_t unk338;
  uint64_t unk340;
  uint64_t unk348;
  uint64_t unk350;
  uint64_t unk358;
  uint64_t unk360;
  uint64_t unk368;
  uint64_t unk370;
  uint64_t unk378;
  uint64_t unk380;
  uint64_t unk388;
  uint64_t unk390;
  uint64_t unk398;
  uint64_t unk3a0;
  uint64_t unk3a8;
  uint64_t unk3b0;
  uint64_t unk3b8;
};
// src: RTTI CDACHealthBarRenderer
class CDACHealthBarRenderer : public IProceduralLayerRenderer {
public:
  virtual ~CDACHealthBarRenderer() {}
  CDACHealthBarRenderer();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
};
// src: RTTI IGameSystem
class IGameSystem {
public:
  virtual ~IGameSystem() {}
};
// src: RTTI CAutoGameSystem
class CAutoGameSystem : public IGameSystem {
public:
  virtual ~CAutoGameSystem() {}
};
// src: RTTI CDACShadowBoundarySystem
class CDACShadowBoundarySystem : public CAutoGameSystem {
public:
  virtual ~CDACShadowBoundarySystem() {}
  CDACShadowBoundarySystem();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
};
// src: RTTI CTraceFilterEntity
class CTraceFilterEntity : public CTraceFilterSimple {
public:
  virtual ~CTraceFilterEntity() {}
  CTraceFilterEntity();
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
};
// src: RTTI ICamera
class ICamera {
public:
  virtual ~ICamera();
};
// src: RTTI CBaseCamera
class CBaseCamera : public ICamera {
public:
  virtual ~CBaseCamera();
};
// src: RTTI CBaseAnimatingCamera
class CBaseAnimatingCamera : public CBaseCamera {
public:
  virtual ~CBaseAnimatingCamera() {}
  CBaseAnimatingCamera();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
  uint64_t unk80;
};
// src: RTTI CFreeCamera
class CFreeCamera : public CBaseCamera {
public:
  virtual ~CFreeCamera() {}
};
// src: RTTI CNoClipCamera
class CNoClipCamera : public CFreeCamera {
public:
  virtual ~CNoClipCamera() {}
  CNoClipCamera();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
  uint64_t unk80;
  uint64_t unk88;
  uint64_t unk90;
  uint64_t unk98;
  uint64_t unka0;
  uint64_t unka8;
  uint64_t unkb0;
  uint64_t unkb8;
  uint64_t unkc0;
  uint64_t unkc8;
  uint64_t unkd0;
};
// src: RTTI IPredictionSystem
class IPredictionSystem {
public:
  virtual ~IPredictionSystem() {}
};
// src: RTTI ITempEntsSystem
class ITempEntsSystem : public IPredictionSystem {
public:
  virtual ~ITempEntsSystem() {}
};
// src: RTTI C_TempEntsSystem
class C_TempEntsSystem : public ITempEntsSystem {
public:
  virtual ~C_TempEntsSystem() {}
  C_TempEntsSystem();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
};
// src: RTTI panorama::CImagePanel
namespace panorama {
class CImagePanel : public panorama::CPanel2D {
public:
  virtual ~CImagePanel();
};
}
// src: RTTI CUI_EconItemImage
class CUI_EconItemImage : public panorama::CImagePanel {
public:
  virtual ~CUI_EconItemImage() {}
  CUI_EconItemImage();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
  uint64_t unk80;
  uint64_t unk88;
  uint64_t unk90;
  uint64_t unk98;
  uint64_t unka0;
  uint64_t unka8;
  uint64_t unkb0;
  uint64_t unkb8;
  uint64_t unkc0;
  uint64_t unkc8;
  uint64_t unkd0;
  uint64_t unkd8;
  uint64_t unke0;
  uint64_t unke8;
  uint64_t unkf0;
};
// src: RTTI CUI_Tooltip_Text
class CUI_Tooltip_Text : public CUI_Tooltip_Base {
public:
  virtual ~CUI_Tooltip_Text() {}
  CUI_Tooltip_Text();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
};
// src: RTTI CUI_Tooltip_TitleText
class CUI_Tooltip_TitleText : public CUI_Tooltip_Base {
public:
  virtual ~CUI_Tooltip_TitleText() {}
  CUI_Tooltip_TitleText();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
};

// src: RTTI CTraceFilter, scalar deleting destructor FUN_08f070
CTraceFilter::CTraceFilter() {}
static_assert(sizeof(CTraceFilter) == 48, "CTraceFilter size");
static_assert(offsetof(CTraceFilter, unk08) == 8, "CTraceFilter::unk08");
static_assert(offsetof(CTraceFilter, unk10) == 16, "CTraceFilter::unk10");
static_assert(offsetof(CTraceFilter, unk18) == 24, "CTraceFilter::unk18");
static_assert(offsetof(CTraceFilter, unk20) == 32, "CTraceFilter::unk20");
static_assert(offsetof(CTraceFilter, unk28) == 40, "CTraceFilter::unk28");
// src: RTTI CDAC_DB_Page_Heropedia, scalar deleting destructor FUN_0b6840
CDAC_DB_Page_Heropedia::CDAC_DB_Page_Heropedia() {}
static_assert(sizeof(CDAC_DB_Page_Heropedia) == 96, "CDAC_DB_Page_Heropedia size");
static_assert(offsetof(CDAC_DB_Page_Heropedia, unk08) == 8, "CDAC_DB_Page_Heropedia::unk08");
static_assert(offsetof(CDAC_DB_Page_Heropedia, unk10) == 16, "CDAC_DB_Page_Heropedia::unk10");
static_assert(offsetof(CDAC_DB_Page_Heropedia, unk18) == 24, "CDAC_DB_Page_Heropedia::unk18");
static_assert(offsetof(CDAC_DB_Page_Heropedia, unk20) == 32, "CDAC_DB_Page_Heropedia::unk20");
static_assert(offsetof(CDAC_DB_Page_Heropedia, unk28) == 40, "CDAC_DB_Page_Heropedia::unk28");
static_assert(offsetof(CDAC_DB_Page_Heropedia, unk30) == 48, "CDAC_DB_Page_Heropedia::unk30");
static_assert(offsetof(CDAC_DB_Page_Heropedia, unk38) == 56, "CDAC_DB_Page_Heropedia::unk38");
static_assert(offsetof(CDAC_DB_Page_Heropedia, unk40) == 64, "CDAC_DB_Page_Heropedia::unk40");
static_assert(offsetof(CDAC_DB_Page_Heropedia, unk48) == 72, "CDAC_DB_Page_Heropedia::unk48");
static_assert(offsetof(CDAC_DB_Page_Heropedia, unk50) == 80, "CDAC_DB_Page_Heropedia::unk50");
static_assert(offsetof(CDAC_DB_Page_Heropedia, unk58) == 88, "CDAC_DB_Page_Heropedia::unk58");
// src: RTTI CDAC_DB_Page_Heropedia_Items_ByName, scalar deleting destructor FUN_0b75b0
CDAC_DB_Page_Heropedia_Items_ByName::CDAC_DB_Page_Heropedia_Items_ByName() {}
static_assert(sizeof(CDAC_DB_Page_Heropedia_Items_ByName) == 56, "CDAC_DB_Page_Heropedia_Items_ByName size");
static_assert(offsetof(CDAC_DB_Page_Heropedia_Items_ByName, unk08) == 8, "CDAC_DB_Page_Heropedia_Items_ByName::unk08");
static_assert(offsetof(CDAC_DB_Page_Heropedia_Items_ByName, unk10) == 16, "CDAC_DB_Page_Heropedia_Items_ByName::unk10");
static_assert(offsetof(CDAC_DB_Page_Heropedia_Items_ByName, unk18) == 24, "CDAC_DB_Page_Heropedia_Items_ByName::unk18");
static_assert(offsetof(CDAC_DB_Page_Heropedia_Items_ByName, unk20) == 32, "CDAC_DB_Page_Heropedia_Items_ByName::unk20");
static_assert(offsetof(CDAC_DB_Page_Heropedia_Items_ByName, unk28) == 40, "CDAC_DB_Page_Heropedia_Items_ByName::unk28");
static_assert(offsetof(CDAC_DB_Page_Heropedia_Items_ByName, unk30) == 48, "CDAC_DB_Page_Heropedia_Items_ByName::unk30");
// src: RTTI CDAC_UI_BannerPreviewScenePanel, scalar deleting destructor FUN_0cd820
CDAC_UI_BannerPreviewScenePanel::CDAC_UI_BannerPreviewScenePanel() {}
static_assert(sizeof(CDAC_UI_BannerPreviewScenePanel) == 192, "CDAC_UI_BannerPreviewScenePanel size");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk08) == 8, "CDAC_UI_BannerPreviewScenePanel::unk08");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk10) == 16, "CDAC_UI_BannerPreviewScenePanel::unk10");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk18) == 24, "CDAC_UI_BannerPreviewScenePanel::unk18");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk20) == 32, "CDAC_UI_BannerPreviewScenePanel::unk20");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk28) == 40, "CDAC_UI_BannerPreviewScenePanel::unk28");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk30) == 48, "CDAC_UI_BannerPreviewScenePanel::unk30");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk38) == 56, "CDAC_UI_BannerPreviewScenePanel::unk38");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk40) == 64, "CDAC_UI_BannerPreviewScenePanel::unk40");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk48) == 72, "CDAC_UI_BannerPreviewScenePanel::unk48");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk50) == 80, "CDAC_UI_BannerPreviewScenePanel::unk50");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk58) == 88, "CDAC_UI_BannerPreviewScenePanel::unk58");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk60) == 96, "CDAC_UI_BannerPreviewScenePanel::unk60");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk68) == 104, "CDAC_UI_BannerPreviewScenePanel::unk68");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk70) == 112, "CDAC_UI_BannerPreviewScenePanel::unk70");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk78) == 120, "CDAC_UI_BannerPreviewScenePanel::unk78");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk80) == 128, "CDAC_UI_BannerPreviewScenePanel::unk80");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk88) == 136, "CDAC_UI_BannerPreviewScenePanel::unk88");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk90) == 144, "CDAC_UI_BannerPreviewScenePanel::unk90");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unk98) == 152, "CDAC_UI_BannerPreviewScenePanel::unk98");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unka0) == 160, "CDAC_UI_BannerPreviewScenePanel::unka0");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unka8) == 168, "CDAC_UI_BannerPreviewScenePanel::unka8");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unkb0) == 176, "CDAC_UI_BannerPreviewScenePanel::unkb0");
static_assert(offsetof(CDAC_UI_BannerPreviewScenePanel, unkb8) == 184, "CDAC_UI_BannerPreviewScenePanel::unkb8");
// src: RTTI CDAC_DB_Page_Profile, scalar deleting destructor FUN_0de100
CDAC_DB_Page_Profile::CDAC_DB_Page_Profile() {}
static_assert(sizeof(CDAC_DB_Page_Profile) == 72, "CDAC_DB_Page_Profile size");
static_assert(offsetof(CDAC_DB_Page_Profile, unk08) == 8, "CDAC_DB_Page_Profile::unk08");
static_assert(offsetof(CDAC_DB_Page_Profile, unk10) == 16, "CDAC_DB_Page_Profile::unk10");
static_assert(offsetof(CDAC_DB_Page_Profile, unk18) == 24, "CDAC_DB_Page_Profile::unk18");
static_assert(offsetof(CDAC_DB_Page_Profile, unk20) == 32, "CDAC_DB_Page_Profile::unk20");
static_assert(offsetof(CDAC_DB_Page_Profile, unk28) == 40, "CDAC_DB_Page_Profile::unk28");
static_assert(offsetof(CDAC_DB_Page_Profile, unk30) == 48, "CDAC_DB_Page_Profile::unk30");
static_assert(offsetof(CDAC_DB_Page_Profile, unk38) == 56, "CDAC_DB_Page_Profile::unk38");
static_assert(offsetof(CDAC_DB_Page_Profile, unk40) == 64, "CDAC_DB_Page_Profile::unk40");
// src: RTTI CDAC_DB_Page_Zoo, scalar deleting destructor FUN_0e3c50
CDAC_DB_Page_Zoo::CDAC_DB_Page_Zoo() {}
static_assert(sizeof(CDAC_DB_Page_Zoo) == 128, "CDAC_DB_Page_Zoo size");
static_assert(offsetof(CDAC_DB_Page_Zoo, unk08) == 8, "CDAC_DB_Page_Zoo::unk08");
static_assert(offsetof(CDAC_DB_Page_Zoo, unk10) == 16, "CDAC_DB_Page_Zoo::unk10");
static_assert(offsetof(CDAC_DB_Page_Zoo, unk18) == 24, "CDAC_DB_Page_Zoo::unk18");
static_assert(offsetof(CDAC_DB_Page_Zoo, unk20) == 32, "CDAC_DB_Page_Zoo::unk20");
static_assert(offsetof(CDAC_DB_Page_Zoo, unk28) == 40, "CDAC_DB_Page_Zoo::unk28");
static_assert(offsetof(CDAC_DB_Page_Zoo, unk30) == 48, "CDAC_DB_Page_Zoo::unk30");
static_assert(offsetof(CDAC_DB_Page_Zoo, unk38) == 56, "CDAC_DB_Page_Zoo::unk38");
static_assert(offsetof(CDAC_DB_Page_Zoo, unk40) == 64, "CDAC_DB_Page_Zoo::unk40");
static_assert(offsetof(CDAC_DB_Page_Zoo, unk48) == 72, "CDAC_DB_Page_Zoo::unk48");
static_assert(offsetof(CDAC_DB_Page_Zoo, unk50) == 80, "CDAC_DB_Page_Zoo::unk50");
static_assert(offsetof(CDAC_DB_Page_Zoo, unk58) == 88, "CDAC_DB_Page_Zoo::unk58");
static_assert(offsetof(CDAC_DB_Page_Zoo, unk60) == 96, "CDAC_DB_Page_Zoo::unk60");
static_assert(offsetof(CDAC_DB_Page_Zoo, unk68) == 104, "CDAC_DB_Page_Zoo::unk68");
static_assert(offsetof(CDAC_DB_Page_Zoo, unk70) == 112, "CDAC_DB_Page_Zoo::unk70");
static_assert(offsetof(CDAC_DB_Page_Zoo, unk78) == 120, "CDAC_DB_Page_Zoo::unk78");
// src: RTTI CUI_ContextMenu_Script, scalar deleting destructor FUN_11aa60
CUI_ContextMenu_Script::CUI_ContextMenu_Script() {}
static_assert(sizeof(CUI_ContextMenu_Script) == 80, "CUI_ContextMenu_Script size");
static_assert(offsetof(CUI_ContextMenu_Script, unk08) == 8, "CUI_ContextMenu_Script::unk08");
static_assert(offsetof(CUI_ContextMenu_Script, unk10) == 16, "CUI_ContextMenu_Script::unk10");
static_assert(offsetof(CUI_ContextMenu_Script, unk18) == 24, "CUI_ContextMenu_Script::unk18");
static_assert(offsetof(CUI_ContextMenu_Script, unk20) == 32, "CUI_ContextMenu_Script::unk20");
static_assert(offsetof(CUI_ContextMenu_Script, unk28) == 40, "CUI_ContextMenu_Script::unk28");
static_assert(offsetof(CUI_ContextMenu_Script, unk30) == 48, "CUI_ContextMenu_Script::unk30");
static_assert(offsetof(CUI_ContextMenu_Script, unk38) == 56, "CUI_ContextMenu_Script::unk38");
static_assert(offsetof(CUI_ContextMenu_Script, unk40) == 64, "CUI_ContextMenu_Script::unk40");
static_assert(offsetof(CUI_ContextMenu_Script, unk48) == 72, "CUI_ContextMenu_Script::unk48");
// src: RTTI CDAC_UI_HudPlayerIcons, scalar deleting destructor FUN_162fb0
CDAC_UI_HudPlayerIcons::CDAC_UI_HudPlayerIcons() {}
static_assert(sizeof(CDAC_UI_HudPlayerIcons) == 168, "CDAC_UI_HudPlayerIcons size");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk08) == 8, "CDAC_UI_HudPlayerIcons::unk08");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk10) == 16, "CDAC_UI_HudPlayerIcons::unk10");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk18) == 24, "CDAC_UI_HudPlayerIcons::unk18");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk20) == 32, "CDAC_UI_HudPlayerIcons::unk20");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk28) == 40, "CDAC_UI_HudPlayerIcons::unk28");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk30) == 48, "CDAC_UI_HudPlayerIcons::unk30");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk38) == 56, "CDAC_UI_HudPlayerIcons::unk38");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk40) == 64, "CDAC_UI_HudPlayerIcons::unk40");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk48) == 72, "CDAC_UI_HudPlayerIcons::unk48");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk50) == 80, "CDAC_UI_HudPlayerIcons::unk50");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk58) == 88, "CDAC_UI_HudPlayerIcons::unk58");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk60) == 96, "CDAC_UI_HudPlayerIcons::unk60");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk68) == 104, "CDAC_UI_HudPlayerIcons::unk68");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk70) == 112, "CDAC_UI_HudPlayerIcons::unk70");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk78) == 120, "CDAC_UI_HudPlayerIcons::unk78");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk80) == 128, "CDAC_UI_HudPlayerIcons::unk80");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk88) == 136, "CDAC_UI_HudPlayerIcons::unk88");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk90) == 144, "CDAC_UI_HudPlayerIcons::unk90");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unk98) == 152, "CDAC_UI_HudPlayerIcons::unk98");
static_assert(offsetof(CDAC_UI_HudPlayerIcons, unka0) == 160, "CDAC_UI_HudPlayerIcons::unka0");
// src: RTTI CDAC_UI_LeaderboardEntry, scalar deleting destructor FUN_176710
CDAC_UI_LeaderboardEntry::CDAC_UI_LeaderboardEntry() {}
static_assert(sizeof(CDAC_UI_LeaderboardEntry) == 72, "CDAC_UI_LeaderboardEntry size");
static_assert(offsetof(CDAC_UI_LeaderboardEntry, unk08) == 8, "CDAC_UI_LeaderboardEntry::unk08");
static_assert(offsetof(CDAC_UI_LeaderboardEntry, unk10) == 16, "CDAC_UI_LeaderboardEntry::unk10");
static_assert(offsetof(CDAC_UI_LeaderboardEntry, unk18) == 24, "CDAC_UI_LeaderboardEntry::unk18");
static_assert(offsetof(CDAC_UI_LeaderboardEntry, unk20) == 32, "CDAC_UI_LeaderboardEntry::unk20");
static_assert(offsetof(CDAC_UI_LeaderboardEntry, unk28) == 40, "CDAC_UI_LeaderboardEntry::unk28");
static_assert(offsetof(CDAC_UI_LeaderboardEntry, unk30) == 48, "CDAC_UI_LeaderboardEntry::unk30");
static_assert(offsetof(CDAC_UI_LeaderboardEntry, unk38) == 56, "CDAC_UI_LeaderboardEntry::unk38");
static_assert(offsetof(CDAC_UI_LeaderboardEntry, unk40) == 64, "CDAC_UI_LeaderboardEntry::unk40");
// src: RTTI CDAC_UI_MiniProfile, scalar deleting destructor FUN_187370
CDAC_UI_MiniProfile::CDAC_UI_MiniProfile() {}
static_assert(sizeof(CDAC_UI_MiniProfile) == 104, "CDAC_UI_MiniProfile size");
static_assert(offsetof(CDAC_UI_MiniProfile, unk08) == 8, "CDAC_UI_MiniProfile::unk08");
static_assert(offsetof(CDAC_UI_MiniProfile, unk10) == 16, "CDAC_UI_MiniProfile::unk10");
static_assert(offsetof(CDAC_UI_MiniProfile, unk18) == 24, "CDAC_UI_MiniProfile::unk18");
static_assert(offsetof(CDAC_UI_MiniProfile, unk20) == 32, "CDAC_UI_MiniProfile::unk20");
static_assert(offsetof(CDAC_UI_MiniProfile, unk28) == 40, "CDAC_UI_MiniProfile::unk28");
static_assert(offsetof(CDAC_UI_MiniProfile, unk30) == 48, "CDAC_UI_MiniProfile::unk30");
static_assert(offsetof(CDAC_UI_MiniProfile, unk38) == 56, "CDAC_UI_MiniProfile::unk38");
static_assert(offsetof(CDAC_UI_MiniProfile, unk40) == 64, "CDAC_UI_MiniProfile::unk40");
static_assert(offsetof(CDAC_UI_MiniProfile, unk48) == 72, "CDAC_UI_MiniProfile::unk48");
static_assert(offsetof(CDAC_UI_MiniProfile, unk50) == 80, "CDAC_UI_MiniProfile::unk50");
static_assert(offsetof(CDAC_UI_MiniProfile, unk58) == 88, "CDAC_UI_MiniProfile::unk58");
static_assert(offsetof(CDAC_UI_MiniProfile, unk60) == 96, "CDAC_UI_MiniProfile::unk60");
// src: RTTI CDAC_UI_ParticleProgressBar, scalar deleting destructor FUN_1a2120
CDAC_UI_ParticleProgressBar::CDAC_UI_ParticleProgressBar() {}
static_assert(sizeof(CDAC_UI_ParticleProgressBar) == 80, "CDAC_UI_ParticleProgressBar size");
static_assert(offsetof(CDAC_UI_ParticleProgressBar, unk08) == 8, "CDAC_UI_ParticleProgressBar::unk08");
static_assert(offsetof(CDAC_UI_ParticleProgressBar, unk10) == 16, "CDAC_UI_ParticleProgressBar::unk10");
static_assert(offsetof(CDAC_UI_ParticleProgressBar, unk18) == 24, "CDAC_UI_ParticleProgressBar::unk18");
static_assert(offsetof(CDAC_UI_ParticleProgressBar, unk20) == 32, "CDAC_UI_ParticleProgressBar::unk20");
static_assert(offsetof(CDAC_UI_ParticleProgressBar, unk28) == 40, "CDAC_UI_ParticleProgressBar::unk28");
static_assert(offsetof(CDAC_UI_ParticleProgressBar, unk30) == 48, "CDAC_UI_ParticleProgressBar::unk30");
static_assert(offsetof(CDAC_UI_ParticleProgressBar, unk38) == 56, "CDAC_UI_ParticleProgressBar::unk38");
static_assert(offsetof(CDAC_UI_ParticleProgressBar, unk40) == 64, "CDAC_UI_ParticleProgressBar::unk40");
static_assert(offsetof(CDAC_UI_ParticleProgressBar, unk48) == 72, "CDAC_UI_ParticleProgressBar::unk48");
// src: RTTI CDAC_UI_PartyMember, scalar deleting destructor FUN_1ab1f0
CDAC_UI_PartyMember::CDAC_UI_PartyMember() {}
static_assert(sizeof(CDAC_UI_PartyMember) == 56, "CDAC_UI_PartyMember size");
static_assert(offsetof(CDAC_UI_PartyMember, unk08) == 8, "CDAC_UI_PartyMember::unk08");
static_assert(offsetof(CDAC_UI_PartyMember, unk10) == 16, "CDAC_UI_PartyMember::unk10");
static_assert(offsetof(CDAC_UI_PartyMember, unk18) == 24, "CDAC_UI_PartyMember::unk18");
static_assert(offsetof(CDAC_UI_PartyMember, unk20) == 32, "CDAC_UI_PartyMember::unk20");
static_assert(offsetof(CDAC_UI_PartyMember, unk28) == 40, "CDAC_UI_PartyMember::unk28");
static_assert(offsetof(CDAC_UI_PartyMember, unk30) == 48, "CDAC_UI_PartyMember::unk30");
// src: RTTI CDAC_UI_Popup_Ability, scalar deleting destructor FUN_1ac930
CDAC_UI_Popup_Ability::CDAC_UI_Popup_Ability() {}
static_assert(sizeof(CDAC_UI_Popup_Ability) == 104, "CDAC_UI_Popup_Ability size");
static_assert(offsetof(CDAC_UI_Popup_Ability, unk08) == 8, "CDAC_UI_Popup_Ability::unk08");
static_assert(offsetof(CDAC_UI_Popup_Ability, unk10) == 16, "CDAC_UI_Popup_Ability::unk10");
static_assert(offsetof(CDAC_UI_Popup_Ability, unk18) == 24, "CDAC_UI_Popup_Ability::unk18");
static_assert(offsetof(CDAC_UI_Popup_Ability, unk20) == 32, "CDAC_UI_Popup_Ability::unk20");
static_assert(offsetof(CDAC_UI_Popup_Ability, unk28) == 40, "CDAC_UI_Popup_Ability::unk28");
static_assert(offsetof(CDAC_UI_Popup_Ability, unk30) == 48, "CDAC_UI_Popup_Ability::unk30");
static_assert(offsetof(CDAC_UI_Popup_Ability, unk38) == 56, "CDAC_UI_Popup_Ability::unk38");
static_assert(offsetof(CDAC_UI_Popup_Ability, unk40) == 64, "CDAC_UI_Popup_Ability::unk40");
static_assert(offsetof(CDAC_UI_Popup_Ability, unk48) == 72, "CDAC_UI_Popup_Ability::unk48");
static_assert(offsetof(CDAC_UI_Popup_Ability, unk50) == 80, "CDAC_UI_Popup_Ability::unk50");
static_assert(offsetof(CDAC_UI_Popup_Ability, unk58) == 88, "CDAC_UI_Popup_Ability::unk58");
static_assert(offsetof(CDAC_UI_Popup_Ability, unk60) == 96, "CDAC_UI_Popup_Ability::unk60");
// src: RTTI CDAC_UI_Popup_Battlepass_S1_Intro, scalar deleting destructor FUN_1b2990
CDAC_UI_Popup_Battlepass_S1_Intro::CDAC_UI_Popup_Battlepass_S1_Intro() {}
static_assert(sizeof(CDAC_UI_Popup_Battlepass_S1_Intro) == 120, "CDAC_UI_Popup_Battlepass_S1_Intro size");
static_assert(offsetof(CDAC_UI_Popup_Battlepass_S1_Intro, unk08) == 8, "CDAC_UI_Popup_Battlepass_S1_Intro::unk08");
static_assert(offsetof(CDAC_UI_Popup_Battlepass_S1_Intro, unk10) == 16, "CDAC_UI_Popup_Battlepass_S1_Intro::unk10");
static_assert(offsetof(CDAC_UI_Popup_Battlepass_S1_Intro, unk18) == 24, "CDAC_UI_Popup_Battlepass_S1_Intro::unk18");
static_assert(offsetof(CDAC_UI_Popup_Battlepass_S1_Intro, unk20) == 32, "CDAC_UI_Popup_Battlepass_S1_Intro::unk20");
static_assert(offsetof(CDAC_UI_Popup_Battlepass_S1_Intro, unk28) == 40, "CDAC_UI_Popup_Battlepass_S1_Intro::unk28");
static_assert(offsetof(CDAC_UI_Popup_Battlepass_S1_Intro, unk30) == 48, "CDAC_UI_Popup_Battlepass_S1_Intro::unk30");
static_assert(offsetof(CDAC_UI_Popup_Battlepass_S1_Intro, unk38) == 56, "CDAC_UI_Popup_Battlepass_S1_Intro::unk38");
static_assert(offsetof(CDAC_UI_Popup_Battlepass_S1_Intro, unk40) == 64, "CDAC_UI_Popup_Battlepass_S1_Intro::unk40");
static_assert(offsetof(CDAC_UI_Popup_Battlepass_S1_Intro, unk48) == 72, "CDAC_UI_Popup_Battlepass_S1_Intro::unk48");
static_assert(offsetof(CDAC_UI_Popup_Battlepass_S1_Intro, unk50) == 80, "CDAC_UI_Popup_Battlepass_S1_Intro::unk50");
static_assert(offsetof(CDAC_UI_Popup_Battlepass_S1_Intro, unk58) == 88, "CDAC_UI_Popup_Battlepass_S1_Intro::unk58");
static_assert(offsetof(CDAC_UI_Popup_Battlepass_S1_Intro, unk60) == 96, "CDAC_UI_Popup_Battlepass_S1_Intro::unk60");
static_assert(offsetof(CDAC_UI_Popup_Battlepass_S1_Intro, unk68) == 104, "CDAC_UI_Popup_Battlepass_S1_Intro::unk68");
static_assert(offsetof(CDAC_UI_Popup_Battlepass_S1_Intro, unk70) == 112, "CDAC_UI_Popup_Battlepass_S1_Intro::unk70");
// src: RTTI CDAC_UI_Popup_CityCrawl_Prestige, scalar deleting destructor FUN_1b3300
CDAC_UI_Popup_CityCrawl_Prestige::CDAC_UI_Popup_CityCrawl_Prestige() {}
static_assert(sizeof(CDAC_UI_Popup_CityCrawl_Prestige) == 96, "CDAC_UI_Popup_CityCrawl_Prestige size");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Prestige, unk08) == 8, "CDAC_UI_Popup_CityCrawl_Prestige::unk08");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Prestige, unk10) == 16, "CDAC_UI_Popup_CityCrawl_Prestige::unk10");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Prestige, unk18) == 24, "CDAC_UI_Popup_CityCrawl_Prestige::unk18");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Prestige, unk20) == 32, "CDAC_UI_Popup_CityCrawl_Prestige::unk20");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Prestige, unk28) == 40, "CDAC_UI_Popup_CityCrawl_Prestige::unk28");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Prestige, unk30) == 48, "CDAC_UI_Popup_CityCrawl_Prestige::unk30");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Prestige, unk38) == 56, "CDAC_UI_Popup_CityCrawl_Prestige::unk38");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Prestige, unk40) == 64, "CDAC_UI_Popup_CityCrawl_Prestige::unk40");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Prestige, unk48) == 72, "CDAC_UI_Popup_CityCrawl_Prestige::unk48");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Prestige, unk50) == 80, "CDAC_UI_Popup_CityCrawl_Prestige::unk50");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Prestige, unk58) == 88, "CDAC_UI_Popup_CityCrawl_Prestige::unk58");
// src: RTTI CDAC_UI_Popup_CityCrawl_Zone_Reward, scalar deleting destructor FUN_1b3640
CDAC_UI_Popup_CityCrawl_Zone_Reward::CDAC_UI_Popup_CityCrawl_Zone_Reward() {}
static_assert(sizeof(CDAC_UI_Popup_CityCrawl_Zone_Reward) == 96, "CDAC_UI_Popup_CityCrawl_Zone_Reward size");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Zone_Reward, unk08) == 8, "CDAC_UI_Popup_CityCrawl_Zone_Reward::unk08");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Zone_Reward, unk10) == 16, "CDAC_UI_Popup_CityCrawl_Zone_Reward::unk10");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Zone_Reward, unk18) == 24, "CDAC_UI_Popup_CityCrawl_Zone_Reward::unk18");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Zone_Reward, unk20) == 32, "CDAC_UI_Popup_CityCrawl_Zone_Reward::unk20");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Zone_Reward, unk28) == 40, "CDAC_UI_Popup_CityCrawl_Zone_Reward::unk28");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Zone_Reward, unk30) == 48, "CDAC_UI_Popup_CityCrawl_Zone_Reward::unk30");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Zone_Reward, unk38) == 56, "CDAC_UI_Popup_CityCrawl_Zone_Reward::unk38");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Zone_Reward, unk40) == 64, "CDAC_UI_Popup_CityCrawl_Zone_Reward::unk40");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Zone_Reward, unk48) == 72, "CDAC_UI_Popup_CityCrawl_Zone_Reward::unk48");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Zone_Reward, unk50) == 80, "CDAC_UI_Popup_CityCrawl_Zone_Reward::unk50");
static_assert(offsetof(CDAC_UI_Popup_CityCrawl_Zone_Reward, unk58) == 88, "CDAC_UI_Popup_CityCrawl_Zone_Reward::unk58");
// src: RTTI CDAC_UI_Popup_FriendCode, scalar deleting destructor FUN_1b4840
CDAC_UI_Popup_FriendCode::CDAC_UI_Popup_FriendCode() {}
static_assert(sizeof(CDAC_UI_Popup_FriendCode) == 128, "CDAC_UI_Popup_FriendCode size");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, unk08) == 8, "CDAC_UI_Popup_FriendCode::unk08");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, unk10) == 16, "CDAC_UI_Popup_FriendCode::unk10");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, unk18) == 24, "CDAC_UI_Popup_FriendCode::unk18");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, unk20) == 32, "CDAC_UI_Popup_FriendCode::unk20");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, unk28) == 40, "CDAC_UI_Popup_FriendCode::unk28");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, unk30) == 48, "CDAC_UI_Popup_FriendCode::unk30");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, unk38) == 56, "CDAC_UI_Popup_FriendCode::unk38");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, unk40) == 64, "CDAC_UI_Popup_FriendCode::unk40");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, unk48) == 72, "CDAC_UI_Popup_FriendCode::unk48");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, unk50) == 80, "CDAC_UI_Popup_FriendCode::unk50");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, unk58) == 88, "CDAC_UI_Popup_FriendCode::unk58");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, unk60) == 96, "CDAC_UI_Popup_FriendCode::unk60");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, unk68) == 104, "CDAC_UI_Popup_FriendCode::unk68");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, unk70) == 112, "CDAC_UI_Popup_FriendCode::unk70");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, unk78) == 120, "CDAC_UI_Popup_FriendCode::unk78");
// src: RTTI CDAC_UI_Popup_FriendCodeAddPopup, scalar deleting destructor FUN_1b8a00
CDAC_UI_Popup_FriendCodeAddPopup::CDAC_UI_Popup_FriendCodeAddPopup() {}
static_assert(sizeof(CDAC_UI_Popup_FriendCodeAddPopup) == 112, "CDAC_UI_Popup_FriendCodeAddPopup size");
static_assert(offsetof(CDAC_UI_Popup_FriendCodeAddPopup, unk08) == 8, "CDAC_UI_Popup_FriendCodeAddPopup::unk08");
static_assert(offsetof(CDAC_UI_Popup_FriendCodeAddPopup, unk10) == 16, "CDAC_UI_Popup_FriendCodeAddPopup::unk10");
static_assert(offsetof(CDAC_UI_Popup_FriendCodeAddPopup, unk18) == 24, "CDAC_UI_Popup_FriendCodeAddPopup::unk18");
static_assert(offsetof(CDAC_UI_Popup_FriendCodeAddPopup, unk20) == 32, "CDAC_UI_Popup_FriendCodeAddPopup::unk20");
static_assert(offsetof(CDAC_UI_Popup_FriendCodeAddPopup, unk28) == 40, "CDAC_UI_Popup_FriendCodeAddPopup::unk28");
static_assert(offsetof(CDAC_UI_Popup_FriendCodeAddPopup, unk30) == 48, "CDAC_UI_Popup_FriendCodeAddPopup::unk30");
static_assert(offsetof(CDAC_UI_Popup_FriendCodeAddPopup, unk38) == 56, "CDAC_UI_Popup_FriendCodeAddPopup::unk38");
static_assert(offsetof(CDAC_UI_Popup_FriendCodeAddPopup, unk40) == 64, "CDAC_UI_Popup_FriendCodeAddPopup::unk40");
static_assert(offsetof(CDAC_UI_Popup_FriendCodeAddPopup, unk48) == 72, "CDAC_UI_Popup_FriendCodeAddPopup::unk48");
static_assert(offsetof(CDAC_UI_Popup_FriendCodeAddPopup, unk50) == 80, "CDAC_UI_Popup_FriendCodeAddPopup::unk50");
static_assert(offsetof(CDAC_UI_Popup_FriendCodeAddPopup, unk58) == 88, "CDAC_UI_Popup_FriendCodeAddPopup::unk58");
static_assert(offsetof(CDAC_UI_Popup_FriendCodeAddPopup, unk60) == 96, "CDAC_UI_Popup_FriendCodeAddPopup::unk60");
static_assert(offsetof(CDAC_UI_Popup_FriendCodeAddPopup, unk68) == 104, "CDAC_UI_Popup_FriendCodeAddPopup::unk68");
// src: RTTI CDAC_UI_Popup_Map_Challenge, scalar deleting destructor FUN_1c5050
CDAC_UI_Popup_Map_Challenge::CDAC_UI_Popup_Map_Challenge() {}
static_assert(sizeof(CDAC_UI_Popup_Map_Challenge) == 160, "CDAC_UI_Popup_Map_Challenge size");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk08) == 8, "CDAC_UI_Popup_Map_Challenge::unk08");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk10) == 16, "CDAC_UI_Popup_Map_Challenge::unk10");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk18) == 24, "CDAC_UI_Popup_Map_Challenge::unk18");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk20) == 32, "CDAC_UI_Popup_Map_Challenge::unk20");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk28) == 40, "CDAC_UI_Popup_Map_Challenge::unk28");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk30) == 48, "CDAC_UI_Popup_Map_Challenge::unk30");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk38) == 56, "CDAC_UI_Popup_Map_Challenge::unk38");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk40) == 64, "CDAC_UI_Popup_Map_Challenge::unk40");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk48) == 72, "CDAC_UI_Popup_Map_Challenge::unk48");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk50) == 80, "CDAC_UI_Popup_Map_Challenge::unk50");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk58) == 88, "CDAC_UI_Popup_Map_Challenge::unk58");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk60) == 96, "CDAC_UI_Popup_Map_Challenge::unk60");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk68) == 104, "CDAC_UI_Popup_Map_Challenge::unk68");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk70) == 112, "CDAC_UI_Popup_Map_Challenge::unk70");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk78) == 120, "CDAC_UI_Popup_Map_Challenge::unk78");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk80) == 128, "CDAC_UI_Popup_Map_Challenge::unk80");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk88) == 136, "CDAC_UI_Popup_Map_Challenge::unk88");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk90) == 144, "CDAC_UI_Popup_Map_Challenge::unk90");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, unk98) == 152, "CDAC_UI_Popup_Map_Challenge::unk98");
// src: RTTI CDAC_UI_Popup_PartyInviteFriend, scalar deleting destructor FUN_1c9170
CDAC_UI_Popup_PartyInviteFriend::CDAC_UI_Popup_PartyInviteFriend() {}
static_assert(sizeof(CDAC_UI_Popup_PartyInviteFriend) == 96, "CDAC_UI_Popup_PartyInviteFriend size");
static_assert(offsetof(CDAC_UI_Popup_PartyInviteFriend, unk08) == 8, "CDAC_UI_Popup_PartyInviteFriend::unk08");
static_assert(offsetof(CDAC_UI_Popup_PartyInviteFriend, unk10) == 16, "CDAC_UI_Popup_PartyInviteFriend::unk10");
static_assert(offsetof(CDAC_UI_Popup_PartyInviteFriend, unk18) == 24, "CDAC_UI_Popup_PartyInviteFriend::unk18");
static_assert(offsetof(CDAC_UI_Popup_PartyInviteFriend, unk20) == 32, "CDAC_UI_Popup_PartyInviteFriend::unk20");
static_assert(offsetof(CDAC_UI_Popup_PartyInviteFriend, unk28) == 40, "CDAC_UI_Popup_PartyInviteFriend::unk28");
static_assert(offsetof(CDAC_UI_Popup_PartyInviteFriend, unk30) == 48, "CDAC_UI_Popup_PartyInviteFriend::unk30");
static_assert(offsetof(CDAC_UI_Popup_PartyInviteFriend, unk38) == 56, "CDAC_UI_Popup_PartyInviteFriend::unk38");
static_assert(offsetof(CDAC_UI_Popup_PartyInviteFriend, unk40) == 64, "CDAC_UI_Popup_PartyInviteFriend::unk40");
static_assert(offsetof(CDAC_UI_Popup_PartyInviteFriend, unk48) == 72, "CDAC_UI_Popup_PartyInviteFriend::unk48");
static_assert(offsetof(CDAC_UI_Popup_PartyInviteFriend, unk50) == 80, "CDAC_UI_Popup_PartyInviteFriend::unk50");
static_assert(offsetof(CDAC_UI_Popup_PartyInviteFriend, unk58) == 88, "CDAC_UI_Popup_PartyInviteFriend::unk58");
// src: RTTI CDAC_UI_Popup_Player_State, scalar deleting destructor FUN_1cbdf0
CDAC_UI_Popup_Player_State::CDAC_UI_Popup_Player_State() {}
static_assert(sizeof(CDAC_UI_Popup_Player_State) == 120, "CDAC_UI_Popup_Player_State size");
static_assert(offsetof(CDAC_UI_Popup_Player_State, unk08) == 8, "CDAC_UI_Popup_Player_State::unk08");
static_assert(offsetof(CDAC_UI_Popup_Player_State, unk10) == 16, "CDAC_UI_Popup_Player_State::unk10");
static_assert(offsetof(CDAC_UI_Popup_Player_State, unk18) == 24, "CDAC_UI_Popup_Player_State::unk18");
static_assert(offsetof(CDAC_UI_Popup_Player_State, unk20) == 32, "CDAC_UI_Popup_Player_State::unk20");
static_assert(offsetof(CDAC_UI_Popup_Player_State, unk28) == 40, "CDAC_UI_Popup_Player_State::unk28");
static_assert(offsetof(CDAC_UI_Popup_Player_State, unk30) == 48, "CDAC_UI_Popup_Player_State::unk30");
static_assert(offsetof(CDAC_UI_Popup_Player_State, unk38) == 56, "CDAC_UI_Popup_Player_State::unk38");
static_assert(offsetof(CDAC_UI_Popup_Player_State, unk40) == 64, "CDAC_UI_Popup_Player_State::unk40");
static_assert(offsetof(CDAC_UI_Popup_Player_State, unk48) == 72, "CDAC_UI_Popup_Player_State::unk48");
static_assert(offsetof(CDAC_UI_Popup_Player_State, unk50) == 80, "CDAC_UI_Popup_Player_State::unk50");
static_assert(offsetof(CDAC_UI_Popup_Player_State, unk58) == 88, "CDAC_UI_Popup_Player_State::unk58");
static_assert(offsetof(CDAC_UI_Popup_Player_State, unk60) == 96, "CDAC_UI_Popup_Player_State::unk60");
static_assert(offsetof(CDAC_UI_Popup_Player_State, unk68) == 104, "CDAC_UI_Popup_Player_State::unk68");
static_assert(offsetof(CDAC_UI_Popup_Player_State, unk70) == 112, "CDAC_UI_Popup_Player_State::unk70");
// src: RTTI CDAC_UI_Popup_Support_Grant, scalar deleting destructor FUN_1d1480
CDAC_UI_Popup_Support_Grant::CDAC_UI_Popup_Support_Grant() {}
static_assert(sizeof(CDAC_UI_Popup_Support_Grant) == 96, "CDAC_UI_Popup_Support_Grant size");
static_assert(offsetof(CDAC_UI_Popup_Support_Grant, unk08) == 8, "CDAC_UI_Popup_Support_Grant::unk08");
static_assert(offsetof(CDAC_UI_Popup_Support_Grant, unk10) == 16, "CDAC_UI_Popup_Support_Grant::unk10");
static_assert(offsetof(CDAC_UI_Popup_Support_Grant, unk18) == 24, "CDAC_UI_Popup_Support_Grant::unk18");
static_assert(offsetof(CDAC_UI_Popup_Support_Grant, unk20) == 32, "CDAC_UI_Popup_Support_Grant::unk20");
static_assert(offsetof(CDAC_UI_Popup_Support_Grant, unk28) == 40, "CDAC_UI_Popup_Support_Grant::unk28");
static_assert(offsetof(CDAC_UI_Popup_Support_Grant, unk30) == 48, "CDAC_UI_Popup_Support_Grant::unk30");
static_assert(offsetof(CDAC_UI_Popup_Support_Grant, unk38) == 56, "CDAC_UI_Popup_Support_Grant::unk38");
static_assert(offsetof(CDAC_UI_Popup_Support_Grant, unk40) == 64, "CDAC_UI_Popup_Support_Grant::unk40");
static_assert(offsetof(CDAC_UI_Popup_Support_Grant, unk48) == 72, "CDAC_UI_Popup_Support_Grant::unk48");
static_assert(offsetof(CDAC_UI_Popup_Support_Grant, unk50) == 80, "CDAC_UI_Popup_Support_Grant::unk50");
static_assert(offsetof(CDAC_UI_Popup_Support_Grant, unk58) == 88, "CDAC_UI_Popup_Support_Grant::unk58");
// src: RTTI CDAC_UI_Rank_Icon, scalar deleting destructor FUN_1d5680
CDAC_UI_Rank_Icon::CDAC_UI_Rank_Icon() {}
static_assert(sizeof(CDAC_UI_Rank_Icon) == 72, "CDAC_UI_Rank_Icon size");
static_assert(offsetof(CDAC_UI_Rank_Icon, unk08) == 8, "CDAC_UI_Rank_Icon::unk08");
static_assert(offsetof(CDAC_UI_Rank_Icon, unk10) == 16, "CDAC_UI_Rank_Icon::unk10");
static_assert(offsetof(CDAC_UI_Rank_Icon, unk18) == 24, "CDAC_UI_Rank_Icon::unk18");
static_assert(offsetof(CDAC_UI_Rank_Icon, unk20) == 32, "CDAC_UI_Rank_Icon::unk20");
static_assert(offsetof(CDAC_UI_Rank_Icon, unk28) == 40, "CDAC_UI_Rank_Icon::unk28");
static_assert(offsetof(CDAC_UI_Rank_Icon, unk30) == 48, "CDAC_UI_Rank_Icon::unk30");
static_assert(offsetof(CDAC_UI_Rank_Icon, unk38) == 56, "CDAC_UI_Rank_Icon::unk38");
static_assert(offsetof(CDAC_UI_Rank_Icon, unk40) == 64, "CDAC_UI_Rank_Icon::unk40");
// src: RTTI CDAC_UI_SwipePanel, scalar deleting destructor FUN_21a1d0
CDAC_UI_SwipePanel::CDAC_UI_SwipePanel() {}
static_assert(sizeof(CDAC_UI_SwipePanel) == 80, "CDAC_UI_SwipePanel size");
static_assert(offsetof(CDAC_UI_SwipePanel, unk08) == 8, "CDAC_UI_SwipePanel::unk08");
static_assert(offsetof(CDAC_UI_SwipePanel, unk10) == 16, "CDAC_UI_SwipePanel::unk10");
static_assert(offsetof(CDAC_UI_SwipePanel, unk18) == 24, "CDAC_UI_SwipePanel::unk18");
static_assert(offsetof(CDAC_UI_SwipePanel, unk20) == 32, "CDAC_UI_SwipePanel::unk20");
static_assert(offsetof(CDAC_UI_SwipePanel, unk28) == 40, "CDAC_UI_SwipePanel::unk28");
static_assert(offsetof(CDAC_UI_SwipePanel, unk30) == 48, "CDAC_UI_SwipePanel::unk30");
static_assert(offsetof(CDAC_UI_SwipePanel, unk38) == 56, "CDAC_UI_SwipePanel::unk38");
static_assert(offsetof(CDAC_UI_SwipePanel, unk40) == 64, "CDAC_UI_SwipePanel::unk40");
static_assert(offsetof(CDAC_UI_SwipePanel, unk48) == 72, "CDAC_UI_SwipePanel::unk48");
// src: RTTI CDAC_UI_Tooltip_Player, scalar deleting destructor FUN_21f730
CDAC_UI_Tooltip_Player::CDAC_UI_Tooltip_Player() {}
static_assert(sizeof(CDAC_UI_Tooltip_Player) == 96, "CDAC_UI_Tooltip_Player size");
static_assert(offsetof(CDAC_UI_Tooltip_Player, unk08) == 8, "CDAC_UI_Tooltip_Player::unk08");
static_assert(offsetof(CDAC_UI_Tooltip_Player, unk10) == 16, "CDAC_UI_Tooltip_Player::unk10");
static_assert(offsetof(CDAC_UI_Tooltip_Player, unk18) == 24, "CDAC_UI_Tooltip_Player::unk18");
static_assert(offsetof(CDAC_UI_Tooltip_Player, unk20) == 32, "CDAC_UI_Tooltip_Player::unk20");
static_assert(offsetof(CDAC_UI_Tooltip_Player, unk28) == 40, "CDAC_UI_Tooltip_Player::unk28");
static_assert(offsetof(CDAC_UI_Tooltip_Player, unk30) == 48, "CDAC_UI_Tooltip_Player::unk30");
static_assert(offsetof(CDAC_UI_Tooltip_Player, unk38) == 56, "CDAC_UI_Tooltip_Player::unk38");
static_assert(offsetof(CDAC_UI_Tooltip_Player, unk40) == 64, "CDAC_UI_Tooltip_Player::unk40");
static_assert(offsetof(CDAC_UI_Tooltip_Player, unk48) == 72, "CDAC_UI_Tooltip_Player::unk48");
static_assert(offsetof(CDAC_UI_Tooltip_Player, unk50) == 80, "CDAC_UI_Tooltip_Player::unk50");
static_assert(offsetof(CDAC_UI_Tooltip_Player, unk58) == 88, "CDAC_UI_Tooltip_Player::unk58");
// src: RTTI CDAC_UI_Tooltip_Synergy, scalar deleting destructor FUN_21f780
CDAC_UI_Tooltip_Synergy::CDAC_UI_Tooltip_Synergy() {}
static_assert(sizeof(CDAC_UI_Tooltip_Synergy) == 104, "CDAC_UI_Tooltip_Synergy size");
static_assert(offsetof(CDAC_UI_Tooltip_Synergy, unk08) == 8, "CDAC_UI_Tooltip_Synergy::unk08");
static_assert(offsetof(CDAC_UI_Tooltip_Synergy, unk10) == 16, "CDAC_UI_Tooltip_Synergy::unk10");
static_assert(offsetof(CDAC_UI_Tooltip_Synergy, unk18) == 24, "CDAC_UI_Tooltip_Synergy::unk18");
static_assert(offsetof(CDAC_UI_Tooltip_Synergy, unk20) == 32, "CDAC_UI_Tooltip_Synergy::unk20");
static_assert(offsetof(CDAC_UI_Tooltip_Synergy, unk28) == 40, "CDAC_UI_Tooltip_Synergy::unk28");
static_assert(offsetof(CDAC_UI_Tooltip_Synergy, unk30) == 48, "CDAC_UI_Tooltip_Synergy::unk30");
static_assert(offsetof(CDAC_UI_Tooltip_Synergy, unk38) == 56, "CDAC_UI_Tooltip_Synergy::unk38");
static_assert(offsetof(CDAC_UI_Tooltip_Synergy, unk40) == 64, "CDAC_UI_Tooltip_Synergy::unk40");
static_assert(offsetof(CDAC_UI_Tooltip_Synergy, unk48) == 72, "CDAC_UI_Tooltip_Synergy::unk48");
static_assert(offsetof(CDAC_UI_Tooltip_Synergy, unk50) == 80, "CDAC_UI_Tooltip_Synergy::unk50");
static_assert(offsetof(CDAC_UI_Tooltip_Synergy, unk58) == 88, "CDAC_UI_Tooltip_Synergy::unk58");
static_assert(offsetof(CDAC_UI_Tooltip_Synergy, unk60) == 96, "CDAC_UI_Tooltip_Synergy::unk60");
// src: RTTI CDAC_UI_UnderlordConfig, scalar deleting destructor FUN_229760
CDAC_UI_UnderlordConfig::CDAC_UI_UnderlordConfig() {}
static_assert(sizeof(CDAC_UI_UnderlordConfig) == 56, "CDAC_UI_UnderlordConfig size");
static_assert(offsetof(CDAC_UI_UnderlordConfig, unk08) == 8, "CDAC_UI_UnderlordConfig::unk08");
static_assert(offsetof(CDAC_UI_UnderlordConfig, unk10) == 16, "CDAC_UI_UnderlordConfig::unk10");
static_assert(offsetof(CDAC_UI_UnderlordConfig, unk18) == 24, "CDAC_UI_UnderlordConfig::unk18");
static_assert(offsetof(CDAC_UI_UnderlordConfig, unk20) == 32, "CDAC_UI_UnderlordConfig::unk20");
static_assert(offsetof(CDAC_UI_UnderlordConfig, unk28) == 40, "CDAC_UI_UnderlordConfig::unk28");
static_assert(offsetof(CDAC_UI_UnderlordConfig, unk30) == 48, "CDAC_UI_UnderlordConfig::unk30");
// src: RTTI CDAC_UI_UnderlordStatus, scalar deleting destructor FUN_22f710
CDAC_UI_UnderlordStatus::CDAC_UI_UnderlordStatus() {}
static_assert(sizeof(CDAC_UI_UnderlordStatus) == 304, "CDAC_UI_UnderlordStatus size");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk08) == 8, "CDAC_UI_UnderlordStatus::unk08");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk10) == 16, "CDAC_UI_UnderlordStatus::unk10");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk18) == 24, "CDAC_UI_UnderlordStatus::unk18");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk20) == 32, "CDAC_UI_UnderlordStatus::unk20");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk28) == 40, "CDAC_UI_UnderlordStatus::unk28");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk30) == 48, "CDAC_UI_UnderlordStatus::unk30");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk38) == 56, "CDAC_UI_UnderlordStatus::unk38");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk40) == 64, "CDAC_UI_UnderlordStatus::unk40");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk48) == 72, "CDAC_UI_UnderlordStatus::unk48");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk50) == 80, "CDAC_UI_UnderlordStatus::unk50");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk58) == 88, "CDAC_UI_UnderlordStatus::unk58");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk60) == 96, "CDAC_UI_UnderlordStatus::unk60");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk68) == 104, "CDAC_UI_UnderlordStatus::unk68");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk70) == 112, "CDAC_UI_UnderlordStatus::unk70");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk78) == 120, "CDAC_UI_UnderlordStatus::unk78");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk80) == 128, "CDAC_UI_UnderlordStatus::unk80");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk88) == 136, "CDAC_UI_UnderlordStatus::unk88");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk90) == 144, "CDAC_UI_UnderlordStatus::unk90");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk98) == 152, "CDAC_UI_UnderlordStatus::unk98");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unka0) == 160, "CDAC_UI_UnderlordStatus::unka0");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unka8) == 168, "CDAC_UI_UnderlordStatus::unka8");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unkb0) == 176, "CDAC_UI_UnderlordStatus::unkb0");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unkb8) == 184, "CDAC_UI_UnderlordStatus::unkb8");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unkc0) == 192, "CDAC_UI_UnderlordStatus::unkc0");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unkc8) == 200, "CDAC_UI_UnderlordStatus::unkc8");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unkd0) == 208, "CDAC_UI_UnderlordStatus::unkd0");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unkd8) == 216, "CDAC_UI_UnderlordStatus::unkd8");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unke0) == 224, "CDAC_UI_UnderlordStatus::unke0");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unke8) == 232, "CDAC_UI_UnderlordStatus::unke8");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unkf0) == 240, "CDAC_UI_UnderlordStatus::unkf0");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unkf8) == 248, "CDAC_UI_UnderlordStatus::unkf8");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk100) == 256, "CDAC_UI_UnderlordStatus::unk100");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk108) == 264, "CDAC_UI_UnderlordStatus::unk108");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk110) == 272, "CDAC_UI_UnderlordStatus::unk110");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk118) == 280, "CDAC_UI_UnderlordStatus::unk118");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk120) == 288, "CDAC_UI_UnderlordStatus::unk120");
static_assert(offsetof(CDAC_UI_UnderlordStatus, unk128) == 296, "CDAC_UI_UnderlordStatus::unk128");
// src: RTTI CTimeOfDayDynamicKeys, scalar deleting destructor FUN_27ad80
CTimeOfDayDynamicKeys::CTimeOfDayDynamicKeys() {}
static_assert(sizeof(CTimeOfDayDynamicKeys) == 136, "CTimeOfDayDynamicKeys size");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk08) == 8, "CTimeOfDayDynamicKeys::unk08");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk10) == 16, "CTimeOfDayDynamicKeys::unk10");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk18) == 24, "CTimeOfDayDynamicKeys::unk18");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk20) == 32, "CTimeOfDayDynamicKeys::unk20");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk28) == 40, "CTimeOfDayDynamicKeys::unk28");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk30) == 48, "CTimeOfDayDynamicKeys::unk30");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk38) == 56, "CTimeOfDayDynamicKeys::unk38");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk40) == 64, "CTimeOfDayDynamicKeys::unk40");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk48) == 72, "CTimeOfDayDynamicKeys::unk48");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk50) == 80, "CTimeOfDayDynamicKeys::unk50");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk58) == 88, "CTimeOfDayDynamicKeys::unk58");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk60) == 96, "CTimeOfDayDynamicKeys::unk60");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk68) == 104, "CTimeOfDayDynamicKeys::unk68");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk70) == 112, "CTimeOfDayDynamicKeys::unk70");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk78) == 120, "CTimeOfDayDynamicKeys::unk78");
static_assert(offsetof(CTimeOfDayDynamicKeys, unk80) == 128, "CTimeOfDayDynamicKeys::unk80");
// src: RTTI CTimeOfDayDynamicValues, scalar deleting destructor FUN_27b260
CTimeOfDayDynamicValues::CTimeOfDayDynamicValues() {}
static_assert(sizeof(CTimeOfDayDynamicValues) == 280, "CTimeOfDayDynamicValues size");
static_assert(offsetof(CTimeOfDayDynamicValues, unk08) == 8, "CTimeOfDayDynamicValues::unk08");
static_assert(offsetof(CTimeOfDayDynamicValues, unk10) == 16, "CTimeOfDayDynamicValues::unk10");
static_assert(offsetof(CTimeOfDayDynamicValues, unk18) == 24, "CTimeOfDayDynamicValues::unk18");
static_assert(offsetof(CTimeOfDayDynamicValues, unk20) == 32, "CTimeOfDayDynamicValues::unk20");
static_assert(offsetof(CTimeOfDayDynamicValues, unk28) == 40, "CTimeOfDayDynamicValues::unk28");
static_assert(offsetof(CTimeOfDayDynamicValues, unk30) == 48, "CTimeOfDayDynamicValues::unk30");
static_assert(offsetof(CTimeOfDayDynamicValues, unk38) == 56, "CTimeOfDayDynamicValues::unk38");
static_assert(offsetof(CTimeOfDayDynamicValues, unk40) == 64, "CTimeOfDayDynamicValues::unk40");
static_assert(offsetof(CTimeOfDayDynamicValues, unk48) == 72, "CTimeOfDayDynamicValues::unk48");
static_assert(offsetof(CTimeOfDayDynamicValues, unk50) == 80, "CTimeOfDayDynamicValues::unk50");
static_assert(offsetof(CTimeOfDayDynamicValues, unk58) == 88, "CTimeOfDayDynamicValues::unk58");
static_assert(offsetof(CTimeOfDayDynamicValues, unk60) == 96, "CTimeOfDayDynamicValues::unk60");
static_assert(offsetof(CTimeOfDayDynamicValues, unk68) == 104, "CTimeOfDayDynamicValues::unk68");
static_assert(offsetof(CTimeOfDayDynamicValues, unk70) == 112, "CTimeOfDayDynamicValues::unk70");
static_assert(offsetof(CTimeOfDayDynamicValues, unk78) == 120, "CTimeOfDayDynamicValues::unk78");
static_assert(offsetof(CTimeOfDayDynamicValues, unk80) == 128, "CTimeOfDayDynamicValues::unk80");
static_assert(offsetof(CTimeOfDayDynamicValues, unk88) == 136, "CTimeOfDayDynamicValues::unk88");
static_assert(offsetof(CTimeOfDayDynamicValues, unk90) == 144, "CTimeOfDayDynamicValues::unk90");
static_assert(offsetof(CTimeOfDayDynamicValues, unk98) == 152, "CTimeOfDayDynamicValues::unk98");
static_assert(offsetof(CTimeOfDayDynamicValues, unka0) == 160, "CTimeOfDayDynamicValues::unka0");
static_assert(offsetof(CTimeOfDayDynamicValues, unka8) == 168, "CTimeOfDayDynamicValues::unka8");
static_assert(offsetof(CTimeOfDayDynamicValues, unkb0) == 176, "CTimeOfDayDynamicValues::unkb0");
static_assert(offsetof(CTimeOfDayDynamicValues, unkb8) == 184, "CTimeOfDayDynamicValues::unkb8");
static_assert(offsetof(CTimeOfDayDynamicValues, unkc0) == 192, "CTimeOfDayDynamicValues::unkc0");
static_assert(offsetof(CTimeOfDayDynamicValues, unkc8) == 200, "CTimeOfDayDynamicValues::unkc8");
static_assert(offsetof(CTimeOfDayDynamicValues, unkd0) == 208, "CTimeOfDayDynamicValues::unkd0");
static_assert(offsetof(CTimeOfDayDynamicValues, unkd8) == 216, "CTimeOfDayDynamicValues::unkd8");
static_assert(offsetof(CTimeOfDayDynamicValues, unke0) == 224, "CTimeOfDayDynamicValues::unke0");
static_assert(offsetof(CTimeOfDayDynamicValues, unke8) == 232, "CTimeOfDayDynamicValues::unke8");
static_assert(offsetof(CTimeOfDayDynamicValues, unkf0) == 240, "CTimeOfDayDynamicValues::unkf0");
static_assert(offsetof(CTimeOfDayDynamicValues, unkf8) == 248, "CTimeOfDayDynamicValues::unkf8");
static_assert(offsetof(CTimeOfDayDynamicValues, unk100) == 256, "CTimeOfDayDynamicValues::unk100");
static_assert(offsetof(CTimeOfDayDynamicValues, unk108) == 264, "CTimeOfDayDynamicValues::unk108");
static_assert(offsetof(CTimeOfDayDynamicValues, unk110) == 272, "CTimeOfDayDynamicValues::unk110");
// src: RTTI CTraceFilterNoCombatCharacters, scalar deleting destructor FUN_2a94a0
CTraceFilterNoCombatCharacters::CTraceFilterNoCombatCharacters() {}
static_assert(sizeof(CTraceFilterNoCombatCharacters) == 64, "CTraceFilterNoCombatCharacters size");
static_assert(offsetof(CTraceFilterNoCombatCharacters, unk30) == 48, "CTraceFilterNoCombatCharacters::unk30");
static_assert(offsetof(CTraceFilterNoCombatCharacters, unk38) == 56, "CTraceFilterNoCombatCharacters::unk38");
// src: RTTI CDAC_ParticleManager, scalar deleting destructor FUN_6c2410
CDAC_ParticleManager::CDAC_ParticleManager() {}
static_assert(sizeof(CDAC_ParticleManager) == 168, "CDAC_ParticleManager size");
static_assert(offsetof(CDAC_ParticleManager, unk08) == 8, "CDAC_ParticleManager::unk08");
static_assert(offsetof(CDAC_ParticleManager, unk10) == 16, "CDAC_ParticleManager::unk10");
static_assert(offsetof(CDAC_ParticleManager, unk18) == 24, "CDAC_ParticleManager::unk18");
static_assert(offsetof(CDAC_ParticleManager, unk20) == 32, "CDAC_ParticleManager::unk20");
static_assert(offsetof(CDAC_ParticleManager, unk28) == 40, "CDAC_ParticleManager::unk28");
static_assert(offsetof(CDAC_ParticleManager, unk30) == 48, "CDAC_ParticleManager::unk30");
static_assert(offsetof(CDAC_ParticleManager, unk38) == 56, "CDAC_ParticleManager::unk38");
static_assert(offsetof(CDAC_ParticleManager, unk40) == 64, "CDAC_ParticleManager::unk40");
static_assert(offsetof(CDAC_ParticleManager, unk48) == 72, "CDAC_ParticleManager::unk48");
static_assert(offsetof(CDAC_ParticleManager, unk50) == 80, "CDAC_ParticleManager::unk50");
static_assert(offsetof(CDAC_ParticleManager, unk58) == 88, "CDAC_ParticleManager::unk58");
static_assert(offsetof(CDAC_ParticleManager, unk60) == 96, "CDAC_ParticleManager::unk60");
static_assert(offsetof(CDAC_ParticleManager, unk68) == 104, "CDAC_ParticleManager::unk68");
static_assert(offsetof(CDAC_ParticleManager, unk70) == 112, "CDAC_ParticleManager::unk70");
static_assert(offsetof(CDAC_ParticleManager, unk78) == 120, "CDAC_ParticleManager::unk78");
static_assert(offsetof(CDAC_ParticleManager, unk80) == 128, "CDAC_ParticleManager::unk80");
static_assert(offsetof(CDAC_ParticleManager, unk88) == 136, "CDAC_ParticleManager::unk88");
static_assert(offsetof(CDAC_ParticleManager, unk90) == 144, "CDAC_ParticleManager::unk90");
static_assert(offsetof(CDAC_ParticleManager, unk98) == 152, "CDAC_ParticleManager::unk98");
static_assert(offsetof(CDAC_ParticleManager, unka0) == 160, "CDAC_ParticleManager::unka0");
// src: RTTI CTraceFilterSkipPlayerAndViewModel, scalar deleting destructor FUN_70dcf0
CTraceFilterSkipPlayerAndViewModel::CTraceFilterSkipPlayerAndViewModel() {}
static_assert(sizeof(CTraceFilterSkipPlayerAndViewModel) == 72, "CTraceFilterSkipPlayerAndViewModel size");
static_assert(offsetof(CTraceFilterSkipPlayerAndViewModel, unk30) == 48, "CTraceFilterSkipPlayerAndViewModel::unk30");
static_assert(offsetof(CTraceFilterSkipPlayerAndViewModel, unk38) == 56, "CTraceFilterSkipPlayerAndViewModel::unk38");
static_assert(offsetof(CTraceFilterSkipPlayerAndViewModel, unk40) == 64, "CTraceFilterSkipPlayerAndViewModel::unk40");
// src: RTTI CDotaSunShadowRenderer, scalar deleting destructor FUN_75e280
CDotaSunShadowRenderer::CDotaSunShadowRenderer() {}
static_assert(sizeof(CDotaSunShadowRenderer) == 960, "CDotaSunShadowRenderer size");
static_assert(offsetof(CDotaSunShadowRenderer, unk08) == 8, "CDotaSunShadowRenderer::unk08");
static_assert(offsetof(CDotaSunShadowRenderer, unk10) == 16, "CDotaSunShadowRenderer::unk10");
static_assert(offsetof(CDotaSunShadowRenderer, unk18) == 24, "CDotaSunShadowRenderer::unk18");
static_assert(offsetof(CDotaSunShadowRenderer, unk20) == 32, "CDotaSunShadowRenderer::unk20");
static_assert(offsetof(CDotaSunShadowRenderer, unk28) == 40, "CDotaSunShadowRenderer::unk28");
static_assert(offsetof(CDotaSunShadowRenderer, unk30) == 48, "CDotaSunShadowRenderer::unk30");
static_assert(offsetof(CDotaSunShadowRenderer, unk38) == 56, "CDotaSunShadowRenderer::unk38");
static_assert(offsetof(CDotaSunShadowRenderer, unk40) == 64, "CDotaSunShadowRenderer::unk40");
static_assert(offsetof(CDotaSunShadowRenderer, unk48) == 72, "CDotaSunShadowRenderer::unk48");
static_assert(offsetof(CDotaSunShadowRenderer, unk50) == 80, "CDotaSunShadowRenderer::unk50");
static_assert(offsetof(CDotaSunShadowRenderer, unk58) == 88, "CDotaSunShadowRenderer::unk58");
static_assert(offsetof(CDotaSunShadowRenderer, unk60) == 96, "CDotaSunShadowRenderer::unk60");
static_assert(offsetof(CDotaSunShadowRenderer, unk68) == 104, "CDotaSunShadowRenderer::unk68");
static_assert(offsetof(CDotaSunShadowRenderer, unk70) == 112, "CDotaSunShadowRenderer::unk70");
static_assert(offsetof(CDotaSunShadowRenderer, unk78) == 120, "CDotaSunShadowRenderer::unk78");
static_assert(offsetof(CDotaSunShadowRenderer, unk80) == 128, "CDotaSunShadowRenderer::unk80");
static_assert(offsetof(CDotaSunShadowRenderer, unk88) == 136, "CDotaSunShadowRenderer::unk88");
static_assert(offsetof(CDotaSunShadowRenderer, unk90) == 144, "CDotaSunShadowRenderer::unk90");
static_assert(offsetof(CDotaSunShadowRenderer, unk98) == 152, "CDotaSunShadowRenderer::unk98");
static_assert(offsetof(CDotaSunShadowRenderer, unka0) == 160, "CDotaSunShadowRenderer::unka0");
static_assert(offsetof(CDotaSunShadowRenderer, unka8) == 168, "CDotaSunShadowRenderer::unka8");
static_assert(offsetof(CDotaSunShadowRenderer, unkb0) == 176, "CDotaSunShadowRenderer::unkb0");
static_assert(offsetof(CDotaSunShadowRenderer, unkb8) == 184, "CDotaSunShadowRenderer::unkb8");
static_assert(offsetof(CDotaSunShadowRenderer, unkc0) == 192, "CDotaSunShadowRenderer::unkc0");
static_assert(offsetof(CDotaSunShadowRenderer, unkc8) == 200, "CDotaSunShadowRenderer::unkc8");
static_assert(offsetof(CDotaSunShadowRenderer, unkd0) == 208, "CDotaSunShadowRenderer::unkd0");
static_assert(offsetof(CDotaSunShadowRenderer, unkd8) == 216, "CDotaSunShadowRenderer::unkd8");
static_assert(offsetof(CDotaSunShadowRenderer, unke0) == 224, "CDotaSunShadowRenderer::unke0");
static_assert(offsetof(CDotaSunShadowRenderer, unke8) == 232, "CDotaSunShadowRenderer::unke8");
static_assert(offsetof(CDotaSunShadowRenderer, unkf0) == 240, "CDotaSunShadowRenderer::unkf0");
static_assert(offsetof(CDotaSunShadowRenderer, unkf8) == 248, "CDotaSunShadowRenderer::unkf8");
static_assert(offsetof(CDotaSunShadowRenderer, unk100) == 256, "CDotaSunShadowRenderer::unk100");
static_assert(offsetof(CDotaSunShadowRenderer, unk108) == 264, "CDotaSunShadowRenderer::unk108");
static_assert(offsetof(CDotaSunShadowRenderer, unk110) == 272, "CDotaSunShadowRenderer::unk110");
static_assert(offsetof(CDotaSunShadowRenderer, unk118) == 280, "CDotaSunShadowRenderer::unk118");
static_assert(offsetof(CDotaSunShadowRenderer, unk120) == 288, "CDotaSunShadowRenderer::unk120");
static_assert(offsetof(CDotaSunShadowRenderer, unk128) == 296, "CDotaSunShadowRenderer::unk128");
static_assert(offsetof(CDotaSunShadowRenderer, unk130) == 304, "CDotaSunShadowRenderer::unk130");
static_assert(offsetof(CDotaSunShadowRenderer, unk138) == 312, "CDotaSunShadowRenderer::unk138");
static_assert(offsetof(CDotaSunShadowRenderer, unk140) == 320, "CDotaSunShadowRenderer::unk140");
static_assert(offsetof(CDotaSunShadowRenderer, unk148) == 328, "CDotaSunShadowRenderer::unk148");
static_assert(offsetof(CDotaSunShadowRenderer, unk150) == 336, "CDotaSunShadowRenderer::unk150");
static_assert(offsetof(CDotaSunShadowRenderer, unk158) == 344, "CDotaSunShadowRenderer::unk158");
static_assert(offsetof(CDotaSunShadowRenderer, unk160) == 352, "CDotaSunShadowRenderer::unk160");
static_assert(offsetof(CDotaSunShadowRenderer, unk168) == 360, "CDotaSunShadowRenderer::unk168");
static_assert(offsetof(CDotaSunShadowRenderer, unk170) == 368, "CDotaSunShadowRenderer::unk170");
static_assert(offsetof(CDotaSunShadowRenderer, unk178) == 376, "CDotaSunShadowRenderer::unk178");
static_assert(offsetof(CDotaSunShadowRenderer, unk180) == 384, "CDotaSunShadowRenderer::unk180");
static_assert(offsetof(CDotaSunShadowRenderer, unk188) == 392, "CDotaSunShadowRenderer::unk188");
static_assert(offsetof(CDotaSunShadowRenderer, unk190) == 400, "CDotaSunShadowRenderer::unk190");
static_assert(offsetof(CDotaSunShadowRenderer, unk198) == 408, "CDotaSunShadowRenderer::unk198");
static_assert(offsetof(CDotaSunShadowRenderer, unk1a0) == 416, "CDotaSunShadowRenderer::unk1a0");
static_assert(offsetof(CDotaSunShadowRenderer, unk1a8) == 424, "CDotaSunShadowRenderer::unk1a8");
static_assert(offsetof(CDotaSunShadowRenderer, unk1b0) == 432, "CDotaSunShadowRenderer::unk1b0");
static_assert(offsetof(CDotaSunShadowRenderer, unk1b8) == 440, "CDotaSunShadowRenderer::unk1b8");
static_assert(offsetof(CDotaSunShadowRenderer, unk1c0) == 448, "CDotaSunShadowRenderer::unk1c0");
static_assert(offsetof(CDotaSunShadowRenderer, unk1c8) == 456, "CDotaSunShadowRenderer::unk1c8");
static_assert(offsetof(CDotaSunShadowRenderer, unk1d0) == 464, "CDotaSunShadowRenderer::unk1d0");
static_assert(offsetof(CDotaSunShadowRenderer, unk1d8) == 472, "CDotaSunShadowRenderer::unk1d8");
static_assert(offsetof(CDotaSunShadowRenderer, unk1e0) == 480, "CDotaSunShadowRenderer::unk1e0");
static_assert(offsetof(CDotaSunShadowRenderer, unk1e8) == 488, "CDotaSunShadowRenderer::unk1e8");
static_assert(offsetof(CDotaSunShadowRenderer, unk1f0) == 496, "CDotaSunShadowRenderer::unk1f0");
static_assert(offsetof(CDotaSunShadowRenderer, unk1f8) == 504, "CDotaSunShadowRenderer::unk1f8");
static_assert(offsetof(CDotaSunShadowRenderer, unk200) == 512, "CDotaSunShadowRenderer::unk200");
static_assert(offsetof(CDotaSunShadowRenderer, unk208) == 520, "CDotaSunShadowRenderer::unk208");
static_assert(offsetof(CDotaSunShadowRenderer, unk210) == 528, "CDotaSunShadowRenderer::unk210");
static_assert(offsetof(CDotaSunShadowRenderer, unk218) == 536, "CDotaSunShadowRenderer::unk218");
static_assert(offsetof(CDotaSunShadowRenderer, unk220) == 544, "CDotaSunShadowRenderer::unk220");
static_assert(offsetof(CDotaSunShadowRenderer, unk228) == 552, "CDotaSunShadowRenderer::unk228");
static_assert(offsetof(CDotaSunShadowRenderer, unk230) == 560, "CDotaSunShadowRenderer::unk230");
static_assert(offsetof(CDotaSunShadowRenderer, unk238) == 568, "CDotaSunShadowRenderer::unk238");
static_assert(offsetof(CDotaSunShadowRenderer, unk240) == 576, "CDotaSunShadowRenderer::unk240");
static_assert(offsetof(CDotaSunShadowRenderer, unk248) == 584, "CDotaSunShadowRenderer::unk248");
static_assert(offsetof(CDotaSunShadowRenderer, unk250) == 592, "CDotaSunShadowRenderer::unk250");
static_assert(offsetof(CDotaSunShadowRenderer, unk258) == 600, "CDotaSunShadowRenderer::unk258");
static_assert(offsetof(CDotaSunShadowRenderer, unk260) == 608, "CDotaSunShadowRenderer::unk260");
static_assert(offsetof(CDotaSunShadowRenderer, unk268) == 616, "CDotaSunShadowRenderer::unk268");
static_assert(offsetof(CDotaSunShadowRenderer, unk270) == 624, "CDotaSunShadowRenderer::unk270");
static_assert(offsetof(CDotaSunShadowRenderer, unk278) == 632, "CDotaSunShadowRenderer::unk278");
static_assert(offsetof(CDotaSunShadowRenderer, unk280) == 640, "CDotaSunShadowRenderer::unk280");
static_assert(offsetof(CDotaSunShadowRenderer, unk288) == 648, "CDotaSunShadowRenderer::unk288");
static_assert(offsetof(CDotaSunShadowRenderer, unk290) == 656, "CDotaSunShadowRenderer::unk290");
static_assert(offsetof(CDotaSunShadowRenderer, unk298) == 664, "CDotaSunShadowRenderer::unk298");
static_assert(offsetof(CDotaSunShadowRenderer, unk2a0) == 672, "CDotaSunShadowRenderer::unk2a0");
static_assert(offsetof(CDotaSunShadowRenderer, unk2a8) == 680, "CDotaSunShadowRenderer::unk2a8");
static_assert(offsetof(CDotaSunShadowRenderer, unk2b0) == 688, "CDotaSunShadowRenderer::unk2b0");
static_assert(offsetof(CDotaSunShadowRenderer, unk2b8) == 696, "CDotaSunShadowRenderer::unk2b8");
static_assert(offsetof(CDotaSunShadowRenderer, unk2c0) == 704, "CDotaSunShadowRenderer::unk2c0");
static_assert(offsetof(CDotaSunShadowRenderer, unk2c8) == 712, "CDotaSunShadowRenderer::unk2c8");
static_assert(offsetof(CDotaSunShadowRenderer, unk2d0) == 720, "CDotaSunShadowRenderer::unk2d0");
static_assert(offsetof(CDotaSunShadowRenderer, unk2d8) == 728, "CDotaSunShadowRenderer::unk2d8");
static_assert(offsetof(CDotaSunShadowRenderer, unk2e0) == 736, "CDotaSunShadowRenderer::unk2e0");
static_assert(offsetof(CDotaSunShadowRenderer, unk2e8) == 744, "CDotaSunShadowRenderer::unk2e8");
static_assert(offsetof(CDotaSunShadowRenderer, unk2f0) == 752, "CDotaSunShadowRenderer::unk2f0");
static_assert(offsetof(CDotaSunShadowRenderer, unk2f8) == 760, "CDotaSunShadowRenderer::unk2f8");
static_assert(offsetof(CDotaSunShadowRenderer, unk300) == 768, "CDotaSunShadowRenderer::unk300");
static_assert(offsetof(CDotaSunShadowRenderer, unk308) == 776, "CDotaSunShadowRenderer::unk308");
static_assert(offsetof(CDotaSunShadowRenderer, unk310) == 784, "CDotaSunShadowRenderer::unk310");
static_assert(offsetof(CDotaSunShadowRenderer, unk318) == 792, "CDotaSunShadowRenderer::unk318");
static_assert(offsetof(CDotaSunShadowRenderer, unk320) == 800, "CDotaSunShadowRenderer::unk320");
static_assert(offsetof(CDotaSunShadowRenderer, unk328) == 808, "CDotaSunShadowRenderer::unk328");
static_assert(offsetof(CDotaSunShadowRenderer, unk330) == 816, "CDotaSunShadowRenderer::unk330");
static_assert(offsetof(CDotaSunShadowRenderer, unk338) == 824, "CDotaSunShadowRenderer::unk338");
static_assert(offsetof(CDotaSunShadowRenderer, unk340) == 832, "CDotaSunShadowRenderer::unk340");
static_assert(offsetof(CDotaSunShadowRenderer, unk348) == 840, "CDotaSunShadowRenderer::unk348");
static_assert(offsetof(CDotaSunShadowRenderer, unk350) == 848, "CDotaSunShadowRenderer::unk350");
static_assert(offsetof(CDotaSunShadowRenderer, unk358) == 856, "CDotaSunShadowRenderer::unk358");
static_assert(offsetof(CDotaSunShadowRenderer, unk360) == 864, "CDotaSunShadowRenderer::unk360");
static_assert(offsetof(CDotaSunShadowRenderer, unk368) == 872, "CDotaSunShadowRenderer::unk368");
static_assert(offsetof(CDotaSunShadowRenderer, unk370) == 880, "CDotaSunShadowRenderer::unk370");
static_assert(offsetof(CDotaSunShadowRenderer, unk378) == 888, "CDotaSunShadowRenderer::unk378");
static_assert(offsetof(CDotaSunShadowRenderer, unk380) == 896, "CDotaSunShadowRenderer::unk380");
static_assert(offsetof(CDotaSunShadowRenderer, unk388) == 904, "CDotaSunShadowRenderer::unk388");
static_assert(offsetof(CDotaSunShadowRenderer, unk390) == 912, "CDotaSunShadowRenderer::unk390");
static_assert(offsetof(CDotaSunShadowRenderer, unk398) == 920, "CDotaSunShadowRenderer::unk398");
static_assert(offsetof(CDotaSunShadowRenderer, unk3a0) == 928, "CDotaSunShadowRenderer::unk3a0");
static_assert(offsetof(CDotaSunShadowRenderer, unk3a8) == 936, "CDotaSunShadowRenderer::unk3a8");
static_assert(offsetof(CDotaSunShadowRenderer, unk3b0) == 944, "CDotaSunShadowRenderer::unk3b0");
static_assert(offsetof(CDotaSunShadowRenderer, unk3b8) == 952, "CDotaSunShadowRenderer::unk3b8");
// src: RTTI CDACHealthBarRenderer, scalar deleting destructor FUN_760be0
CDACHealthBarRenderer::CDACHealthBarRenderer() {}
static_assert(sizeof(CDACHealthBarRenderer) == 48, "CDACHealthBarRenderer size");
static_assert(offsetof(CDACHealthBarRenderer, unk08) == 8, "CDACHealthBarRenderer::unk08");
static_assert(offsetof(CDACHealthBarRenderer, unk10) == 16, "CDACHealthBarRenderer::unk10");
static_assert(offsetof(CDACHealthBarRenderer, unk18) == 24, "CDACHealthBarRenderer::unk18");
static_assert(offsetof(CDACHealthBarRenderer, unk20) == 32, "CDACHealthBarRenderer::unk20");
static_assert(offsetof(CDACHealthBarRenderer, unk28) == 40, "CDACHealthBarRenderer::unk28");
// src: RTTI CDACShadowBoundarySystem, scalar deleting destructor FUN_761460
CDACShadowBoundarySystem::CDACShadowBoundarySystem() {}
static_assert(sizeof(CDACShadowBoundarySystem) == 48, "CDACShadowBoundarySystem size");
static_assert(offsetof(CDACShadowBoundarySystem, unk08) == 8, "CDACShadowBoundarySystem::unk08");
static_assert(offsetof(CDACShadowBoundarySystem, unk10) == 16, "CDACShadowBoundarySystem::unk10");
static_assert(offsetof(CDACShadowBoundarySystem, unk18) == 24, "CDACShadowBoundarySystem::unk18");
static_assert(offsetof(CDACShadowBoundarySystem, unk20) == 32, "CDACShadowBoundarySystem::unk20");
static_assert(offsetof(CDACShadowBoundarySystem, unk28) == 40, "CDACShadowBoundarySystem::unk28");
// src: RTTI CTraceFilterEntity, scalar deleting destructor FUN_79f090
CTraceFilterEntity::CTraceFilterEntity() {}
static_assert(sizeof(CTraceFilterEntity) == 88, "CTraceFilterEntity size");
static_assert(offsetof(CTraceFilterEntity, unk30) == 48, "CTraceFilterEntity::unk30");
static_assert(offsetof(CTraceFilterEntity, unk38) == 56, "CTraceFilterEntity::unk38");
static_assert(offsetof(CTraceFilterEntity, unk40) == 64, "CTraceFilterEntity::unk40");
static_assert(offsetof(CTraceFilterEntity, unk48) == 72, "CTraceFilterEntity::unk48");
static_assert(offsetof(CTraceFilterEntity, unk50) == 80, "CTraceFilterEntity::unk50");
// src: RTTI CBaseAnimatingCamera, scalar deleting destructor FUN_811680
CBaseAnimatingCamera::CBaseAnimatingCamera() {}
static_assert(sizeof(CBaseAnimatingCamera) == 136, "CBaseAnimatingCamera size");
static_assert(offsetof(CBaseAnimatingCamera, unk08) == 8, "CBaseAnimatingCamera::unk08");
static_assert(offsetof(CBaseAnimatingCamera, unk10) == 16, "CBaseAnimatingCamera::unk10");
static_assert(offsetof(CBaseAnimatingCamera, unk18) == 24, "CBaseAnimatingCamera::unk18");
static_assert(offsetof(CBaseAnimatingCamera, unk20) == 32, "CBaseAnimatingCamera::unk20");
static_assert(offsetof(CBaseAnimatingCamera, unk28) == 40, "CBaseAnimatingCamera::unk28");
static_assert(offsetof(CBaseAnimatingCamera, unk30) == 48, "CBaseAnimatingCamera::unk30");
static_assert(offsetof(CBaseAnimatingCamera, unk38) == 56, "CBaseAnimatingCamera::unk38");
static_assert(offsetof(CBaseAnimatingCamera, unk40) == 64, "CBaseAnimatingCamera::unk40");
static_assert(offsetof(CBaseAnimatingCamera, unk48) == 72, "CBaseAnimatingCamera::unk48");
static_assert(offsetof(CBaseAnimatingCamera, unk50) == 80, "CBaseAnimatingCamera::unk50");
static_assert(offsetof(CBaseAnimatingCamera, unk58) == 88, "CBaseAnimatingCamera::unk58");
static_assert(offsetof(CBaseAnimatingCamera, unk60) == 96, "CBaseAnimatingCamera::unk60");
static_assert(offsetof(CBaseAnimatingCamera, unk68) == 104, "CBaseAnimatingCamera::unk68");
static_assert(offsetof(CBaseAnimatingCamera, unk70) == 112, "CBaseAnimatingCamera::unk70");
static_assert(offsetof(CBaseAnimatingCamera, unk78) == 120, "CBaseAnimatingCamera::unk78");
static_assert(offsetof(CBaseAnimatingCamera, unk80) == 128, "CBaseAnimatingCamera::unk80");
// src: RTTI CNoClipCamera, scalar deleting destructor FUN_811a80
CNoClipCamera::CNoClipCamera() {}
static_assert(sizeof(CNoClipCamera) == 216, "CNoClipCamera size");
static_assert(offsetof(CNoClipCamera, unk08) == 8, "CNoClipCamera::unk08");
static_assert(offsetof(CNoClipCamera, unk10) == 16, "CNoClipCamera::unk10");
static_assert(offsetof(CNoClipCamera, unk18) == 24, "CNoClipCamera::unk18");
static_assert(offsetof(CNoClipCamera, unk20) == 32, "CNoClipCamera::unk20");
static_assert(offsetof(CNoClipCamera, unk28) == 40, "CNoClipCamera::unk28");
static_assert(offsetof(CNoClipCamera, unk30) == 48, "CNoClipCamera::unk30");
static_assert(offsetof(CNoClipCamera, unk38) == 56, "CNoClipCamera::unk38");
static_assert(offsetof(CNoClipCamera, unk40) == 64, "CNoClipCamera::unk40");
static_assert(offsetof(CNoClipCamera, unk48) == 72, "CNoClipCamera::unk48");
static_assert(offsetof(CNoClipCamera, unk50) == 80, "CNoClipCamera::unk50");
static_assert(offsetof(CNoClipCamera, unk58) == 88, "CNoClipCamera::unk58");
static_assert(offsetof(CNoClipCamera, unk60) == 96, "CNoClipCamera::unk60");
static_assert(offsetof(CNoClipCamera, unk68) == 104, "CNoClipCamera::unk68");
static_assert(offsetof(CNoClipCamera, unk70) == 112, "CNoClipCamera::unk70");
static_assert(offsetof(CNoClipCamera, unk78) == 120, "CNoClipCamera::unk78");
static_assert(offsetof(CNoClipCamera, unk80) == 128, "CNoClipCamera::unk80");
static_assert(offsetof(CNoClipCamera, unk88) == 136, "CNoClipCamera::unk88");
static_assert(offsetof(CNoClipCamera, unk90) == 144, "CNoClipCamera::unk90");
static_assert(offsetof(CNoClipCamera, unk98) == 152, "CNoClipCamera::unk98");
static_assert(offsetof(CNoClipCamera, unka0) == 160, "CNoClipCamera::unka0");
static_assert(offsetof(CNoClipCamera, unka8) == 168, "CNoClipCamera::unka8");
static_assert(offsetof(CNoClipCamera, unkb0) == 176, "CNoClipCamera::unkb0");
static_assert(offsetof(CNoClipCamera, unkb8) == 184, "CNoClipCamera::unkb8");
static_assert(offsetof(CNoClipCamera, unkc0) == 192, "CNoClipCamera::unkc0");
static_assert(offsetof(CNoClipCamera, unkc8) == 200, "CNoClipCamera::unkc8");
static_assert(offsetof(CNoClipCamera, unkd0) == 208, "CNoClipCamera::unkd0");
// src: RTTI C_TempEntsSystem, scalar deleting destructor FUN_8c2020
C_TempEntsSystem::C_TempEntsSystem() {}
static_assert(sizeof(C_TempEntsSystem) == 48, "C_TempEntsSystem size");
static_assert(offsetof(C_TempEntsSystem, unk08) == 8, "C_TempEntsSystem::unk08");
static_assert(offsetof(C_TempEntsSystem, unk10) == 16, "C_TempEntsSystem::unk10");
static_assert(offsetof(C_TempEntsSystem, unk18) == 24, "C_TempEntsSystem::unk18");
static_assert(offsetof(C_TempEntsSystem, unk20) == 32, "C_TempEntsSystem::unk20");
static_assert(offsetof(C_TempEntsSystem, unk28) == 40, "C_TempEntsSystem::unk28");
// src: RTTI CUI_EconItemImage, scalar deleting destructor FUN_93c200
CUI_EconItemImage::CUI_EconItemImage() {}
static_assert(sizeof(CUI_EconItemImage) == 248, "CUI_EconItemImage size");
static_assert(offsetof(CUI_EconItemImage, unk08) == 8, "CUI_EconItemImage::unk08");
static_assert(offsetof(CUI_EconItemImage, unk10) == 16, "CUI_EconItemImage::unk10");
static_assert(offsetof(CUI_EconItemImage, unk18) == 24, "CUI_EconItemImage::unk18");
static_assert(offsetof(CUI_EconItemImage, unk20) == 32, "CUI_EconItemImage::unk20");
static_assert(offsetof(CUI_EconItemImage, unk28) == 40, "CUI_EconItemImage::unk28");
static_assert(offsetof(CUI_EconItemImage, unk30) == 48, "CUI_EconItemImage::unk30");
static_assert(offsetof(CUI_EconItemImage, unk38) == 56, "CUI_EconItemImage::unk38");
static_assert(offsetof(CUI_EconItemImage, unk40) == 64, "CUI_EconItemImage::unk40");
static_assert(offsetof(CUI_EconItemImage, unk48) == 72, "CUI_EconItemImage::unk48");
static_assert(offsetof(CUI_EconItemImage, unk50) == 80, "CUI_EconItemImage::unk50");
static_assert(offsetof(CUI_EconItemImage, unk58) == 88, "CUI_EconItemImage::unk58");
static_assert(offsetof(CUI_EconItemImage, unk60) == 96, "CUI_EconItemImage::unk60");
static_assert(offsetof(CUI_EconItemImage, unk68) == 104, "CUI_EconItemImage::unk68");
static_assert(offsetof(CUI_EconItemImage, unk70) == 112, "CUI_EconItemImage::unk70");
static_assert(offsetof(CUI_EconItemImage, unk78) == 120, "CUI_EconItemImage::unk78");
static_assert(offsetof(CUI_EconItemImage, unk80) == 128, "CUI_EconItemImage::unk80");
static_assert(offsetof(CUI_EconItemImage, unk88) == 136, "CUI_EconItemImage::unk88");
static_assert(offsetof(CUI_EconItemImage, unk90) == 144, "CUI_EconItemImage::unk90");
static_assert(offsetof(CUI_EconItemImage, unk98) == 152, "CUI_EconItemImage::unk98");
static_assert(offsetof(CUI_EconItemImage, unka0) == 160, "CUI_EconItemImage::unka0");
static_assert(offsetof(CUI_EconItemImage, unka8) == 168, "CUI_EconItemImage::unka8");
static_assert(offsetof(CUI_EconItemImage, unkb0) == 176, "CUI_EconItemImage::unkb0");
static_assert(offsetof(CUI_EconItemImage, unkb8) == 184, "CUI_EconItemImage::unkb8");
static_assert(offsetof(CUI_EconItemImage, unkc0) == 192, "CUI_EconItemImage::unkc0");
static_assert(offsetof(CUI_EconItemImage, unkc8) == 200, "CUI_EconItemImage::unkc8");
static_assert(offsetof(CUI_EconItemImage, unkd0) == 208, "CUI_EconItemImage::unkd0");
static_assert(offsetof(CUI_EconItemImage, unkd8) == 216, "CUI_EconItemImage::unkd8");
static_assert(offsetof(CUI_EconItemImage, unke0) == 224, "CUI_EconItemImage::unke0");
static_assert(offsetof(CUI_EconItemImage, unke8) == 232, "CUI_EconItemImage::unke8");
static_assert(offsetof(CUI_EconItemImage, unkf0) == 240, "CUI_EconItemImage::unkf0");
// src: RTTI CUI_Tooltip_Text, scalar deleting destructor FUN_9476b0
CUI_Tooltip_Text::CUI_Tooltip_Text() {}
static_assert(sizeof(CUI_Tooltip_Text) == 72, "CUI_Tooltip_Text size");
static_assert(offsetof(CUI_Tooltip_Text, unk08) == 8, "CUI_Tooltip_Text::unk08");
static_assert(offsetof(CUI_Tooltip_Text, unk10) == 16, "CUI_Tooltip_Text::unk10");
static_assert(offsetof(CUI_Tooltip_Text, unk18) == 24, "CUI_Tooltip_Text::unk18");
static_assert(offsetof(CUI_Tooltip_Text, unk20) == 32, "CUI_Tooltip_Text::unk20");
static_assert(offsetof(CUI_Tooltip_Text, unk28) == 40, "CUI_Tooltip_Text::unk28");
static_assert(offsetof(CUI_Tooltip_Text, unk30) == 48, "CUI_Tooltip_Text::unk30");
static_assert(offsetof(CUI_Tooltip_Text, unk38) == 56, "CUI_Tooltip_Text::unk38");
static_assert(offsetof(CUI_Tooltip_Text, unk40) == 64, "CUI_Tooltip_Text::unk40");
// src: RTTI CUI_Tooltip_TitleText, scalar deleting destructor FUN_94a530
CUI_Tooltip_TitleText::CUI_Tooltip_TitleText() {}
static_assert(sizeof(CUI_Tooltip_TitleText) == 80, "CUI_Tooltip_TitleText size");
static_assert(offsetof(CUI_Tooltip_TitleText, unk08) == 8, "CUI_Tooltip_TitleText::unk08");
static_assert(offsetof(CUI_Tooltip_TitleText, unk10) == 16, "CUI_Tooltip_TitleText::unk10");
static_assert(offsetof(CUI_Tooltip_TitleText, unk18) == 24, "CUI_Tooltip_TitleText::unk18");
static_assert(offsetof(CUI_Tooltip_TitleText, unk20) == 32, "CUI_Tooltip_TitleText::unk20");
static_assert(offsetof(CUI_Tooltip_TitleText, unk28) == 40, "CUI_Tooltip_TitleText::unk28");
static_assert(offsetof(CUI_Tooltip_TitleText, unk30) == 48, "CUI_Tooltip_TitleText::unk30");
static_assert(offsetof(CUI_Tooltip_TitleText, unk38) == 56, "CUI_Tooltip_TitleText::unk38");
static_assert(offsetof(CUI_Tooltip_TitleText, unk40) == 64, "CUI_Tooltip_TitleText::unk40");
static_assert(offsetof(CUI_Tooltip_TitleText, unk48) == 72, "CUI_Tooltip_TitleText::unk48");
