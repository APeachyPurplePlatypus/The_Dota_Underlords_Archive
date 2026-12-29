#pragma once
// CDAC_UI_UnderlordStatus (client.dll): the underlord portrait / hype meter / talent strip of one player.
// src: RTTI .?AVCDAC_UI_UnderlordStatus@@ (vtable client.dll:0xd538e0; base panorama::CPanel2D; overrides slot 2
//      GetPanelType client.dll:0x22abc0 and the destructor slot 57 client.dll:0x22f710), factory client.dll:0x22f140
//      (allocation 0x130), constructor client.dll:0x22f1d0 (str "file://{resources}/layout/dac_ui_underlord_status.xml";
//      seven handler registrations; it loads the next child id before storing the previous result).
// Owner: p7 (2026-11-29).
#include <stddef.h>
#include <stdint.h>
#include "panorama_panel2d.h"
#include "tier1/configvalue.h"
#include "client_panorama_uievent_factories_ext.h"
#include "client_dac_ui_underlord_scene_panel.h"

// src: client.dll:0x014000 (str "dac_ui_input_mode", "Set UI Input Mode ( 0 = touch, 1 = cursor )")
extern CConfigValue<int> dac_ui_input_mode; // src: client.dll:0x1149a78

// src: client.dll:0x210500 (event "DACHidePlayerTooltip"); also declared by client_panorama_swipe_talent_event_parsers.h
extern panorama::IUIEvent* CreateUIEvent_DACHidePlayerTooltip(panorama::IUIPanelClient* pPanel);

struct DACMatchStateChange_t; // client_dac_match_state.h
class C_DAC_Underlord;      // client_dac_underlord.h
class CDAC_UI_PlayerAvatar; // src: RTTI .?AVCDAC_UI_PlayerAvatar@@ (client_dac_ui_player_avatar.h)

// p9: event symbols the constructor registers for (registration order; names from the event-type initialisers).
extern panorama::CPanoramaSymbol g_Event_DACMatchStateChanged;          // src: client.dll:0x10a8f10
extern panorama::CPanoramaSymbol g_Event_DACPlayerCombatResult;         // src: client.dll:0x10a8c80
extern panorama::CPanoramaSymbol g_Event_DACSettingsChanged;            // src: client.dll:0x10a95d8
extern panorama::CPanoramaSymbol g_Event_DACSelectedPlayerChanged;      // src: client.dll:0x10a8f20
extern panorama::CPanoramaSymbol g_Event_DACRefreshUnderlordDisplay;    // src: client.dll:0x10a9634
extern panorama::CPanoramaSymbol g_Event_DACUnderlordStatusShowTooltip; // src: client.dll:0x10a9638
extern panorama::CPanoramaSymbol g_Event_DACUnderlordStatusHideTooltip; // src: client.dll:0x10a963c

// src: RTTI .?AVCDAC_UI_UnderlordStatus@@
class CDAC_UI_UnderlordStatus : public panorama::CPanel2D {
public:
    static const int k_nTalentAbilities = 4; // src: constructor loop "TalentAbility%d", 1..4

    CDAC_UI_UnderlordStatus(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x22f1d0 (factory 0x22f140)
    virtual ~CDAC_UI_UnderlordStatus();                                            // src: client.dll:0x22f710

    // p9: the other handlers the constructor registers (guess: names from the events).
    bool OnMatchStateChanged(const DACMatchStateChange_t& change); // src: client.dll:0x22f840 event "DACMatchStateChanged"
    bool OnPlayerCombatResult(PlayerSlot_t nPlayerSlot, const class CMsgPlayerCombatResult& msgResult); // src: client.dll:0x22f8a0 event "DACPlayerCombatResult"
    bool OnSettingsChanged();         // src: client.dll:0x74430 event "DACSettingsChanged" (body shared with other classes by the linker)
    bool OnRefreshUnderlordDisplay(); // src: client.dll:0x22f870 event "DACRefreshUnderlordDisplay"
    bool OnShowTooltip();           // src: client.dll:0x22f750 event "DACUnderlordStatusShowTooltip"
    bool OnHideTooltip();           // src: client.dll:0x22f7d0 event "DACUnderlordStatusHideTooltip"
    bool OnSelectedPlayerChanged(); // src: client.dll:0x22f810 event "DACSelectedPlayerChanged"
    void Update(const class CMsgPublicPlayerState* pPlayerState); // src: client.dll:0x230110; guess: name (nothing for a null state)

    // The underlord shown in the portrait, null without a portrait. guess: name; expanded in client.dll:0x6caaa6, 0x6cabe6, 0x6cac51
    // (defined in work/src/client.dll/include/dac_underlord_portrait_lookup.h, which needs the entity list)
    C_DAC_Underlord* GetUnderlord() const;

    bool m_bInitialized;                          // +0x20 guess: name (byte written by the update function client.dll:0x230162)
    int m_nLastHype;                              // +0x24 guess: name (compared and stored by client.dll:0x230162)
    bool m_bHasUnderlord;                         // +0x28 guess: name
    bool m_bHypeActive;                           // +0x29 guess: name
    bool m_bTalentsShown;                         // +0x2a guess: name
    int m_nUnderlordID;                           // +0x2c guess: name (constructed as -1)
    PlayerSlot_t m_nPlayerSlot;                   // +0x30 passed to the "DACShowPlayerTooltip" event; compared with the event slot in client.dll:0x22f8a0
    bool m_bLocalPlayer;                          // +0x31 guess: name
    CDAC_UI_UnderlordScenePanel* m_pUnderlordPortrait; // +0x38 src: child id "UnderlordPortrait"
    panorama::CPanel2D* m_pTooltipTarget;         // +0x40 src: child id "TooltipTarget"
    panorama::CPanel2D* m_pTalentAbility[k_nTalentAbilities];      // +0x48 src: child id "TalentAbility%d"
    panorama::CPanel2D* m_pTalentAbilityImage[k_nTalentAbilities]; // +0x68 src: child id "TalentAbilityImage"
    panorama::CPanel2D* m_pCooldownOverlay[k_nTalentAbilities];    // +0x88 src: child id "CooldownOverlay"
    panorama::CPanel2D* m_pHypeMeter;             // +0xa8 src: child id "HypeMeter"
    panorama::CPanel2D* m_pHypeMeterActive;       // +0xb0 src: child id "HypeMeterActive"
    panorama::CPanel2D* m_pHypeBarBackground;     // +0xb8 src: child id "HypeBarBackground"
    CDAC_UI_PlayerAvatar* m_pUnknownUnderlordPortrait; // +0xc0 src: child id "UnknownUnderlordPortrait" (dynamic_cast to .?AVCDAC_UI_PlayerAvatar@@ in the constructor, client.dll:0x22f43d)
    float m_flTalentAlpha[k_nTalentAbilities];        // +0xc8 guess: name (zero in the constructor, 1.0 on "DACSelectedPlayerChanged")
    float m_flTalentCooldown[k_nTalentAbilities];     // +0xd8 guess: name and element type (zero in the constructor)
    float m_flTalentCooldownEnd[k_nTalentAbilities];  // +0xe8 guess: name (constructed as -1.0)
    float m_flTalentCharge[k_nTalentAbilities];       // +0xf8 guess: name and element type (zero in the constructor)
    float m_flTalentChargeEnd[k_nTalentAbilities];    // +0x108 guess: name and element type (zero in the constructor)
    float m_flTalentFlash[k_nTalentAbilities];        // +0x118 guess: name and element type (zero in the constructor)
    bool m_bDuos;                                 // +0x128 guess: name (zeroed before the "duos_team_name" dialog variable is set)
};
static_assert(offsetof(CDAC_UI_UnderlordStatus, m_nPlayerSlot) == 0x30, "CDAC_UI_UnderlordStatus::m_nPlayerSlot");
static_assert(offsetof(CDAC_UI_UnderlordStatus, m_pTalentAbility) == 0x48, "CDAC_UI_UnderlordStatus::m_pTalentAbility");
static_assert(offsetof(CDAC_UI_UnderlordStatus, m_pHypeMeter) == 0xa8, "CDAC_UI_UnderlordStatus::m_pHypeMeter");
static_assert(offsetof(CDAC_UI_UnderlordStatus, m_flTalentAlpha) == 0xc8, "CDAC_UI_UnderlordStatus::m_flTalentAlpha");
static_assert(offsetof(CDAC_UI_UnderlordStatus, m_bDuos) == 0x128, "CDAC_UI_UnderlordStatus::m_bDuos");
static_assert(sizeof(CDAC_UI_UnderlordStatus) == 0x130, "CDAC_UI_UnderlordStatus size");
