#pragma once
// src: RTTI .?AVCDAC_UI_Shop@@ (bases CUI_Root, CGameEventListener at +0x20), constructor client.dll:0x211b00,
//      factory 0x210bf0 (0x190 bytes)
#include <stddef.h>
#include <stdint.h>

#include "client_ui_root.h"
#include "panorama/panelptr.h"
#include "tier1/utlobjectreference.h"
#include "tier1/utlvector.h"

class CMsgPrivatePlayerState;
class CNewParticleEffect;
struct DACMatchStateChange_t; // client_dac_match_state.h

class CDAC_UI_Shop : public CUI_Root {
public:
    // Handlers registered by the constructor. guess: names from the events.
    bool OnCloseShop();                                    // src: client.dll:0x217ee0 event "DACCloseShop"
    bool OnMatchStateChanged(const DACMatchStateChange_t& change); // src: client.dll:0x218790 event "DACMatchStateChanged"
    bool OnHudUpdate();                                    // src: client.dll:0x2188e0 (lambda 0x218970)
    bool OnSetShopSlotEnabled(int32_t nSlot, bool bEnabled); // src: client.dll:0x218f60 event "DACSetShopSlotEnabled"

    // guess: name. The private state of the local player, or null. The function does not use its object; other panels
    // call the same address (0x16ee39 passes its own this).
    const CMsgPrivatePlayerState* GetLocalPrivatePlayerState(); // src: client.dll:0x16ed60
    const class CMsgPublicPlayerState* GetLocalPlayerState();   // src: client.dll:0x212a90; guess: name (does not use its object either)

    bool OnBuyEXP(); // src: client.dll:0x219640 event "DACBuyEXP" (0x10a8b88)
    bool OnTimerChanged(); // src: client.dll:0x218010 event "DACTimerChanged"
    bool OnPlayerLevelUp(); // src: client.dll:0x219810 (registered by the constructor); guess: name, str "DAC_UI.LevelUp"
    void UpdatePlayerXP();     // src: client.dll:0x2193f0; guess: name (sets the "PlayerEXPGraph" values)
    void UpdateLevelUpState(); // src: client.dll:0x2190b0; guess: name

    bool OnToggleLockShop();       // src: client.dll:0x216860 event "DACToggleLockShop"
    bool OnLockShop(bool bLock);   // src: client.dll:0x217690 event "DACLockShop"
    void UpdateShop();         // src: client.dll:0x212db0; guess: name

    bool m_bNeedsRefresh;                                   // +0x50
    bool m_bCanAffordRoll;                                  // +0x51
    bool m_bCanAffordLevelUp;                               // +0x52
    panorama::CPanel2D* m_pGameStatePanel;                  // +0x58 guess: name (dialog variables "gameStateRound", "gameStateRoundPhase", "gameStateGamePhase")
    panorama::CPanel2D* m_pTimerBar;                        // +0x60
    panorama::CPanel2D* m_pLevelUpButton;                   // +0x68 guess: name (class "WillLevelUp")
    panorama::CPanel2D* m_pRerollShopButton;                // +0x70
    panorama::CPanel2D* m_pLevelUpText;                     // +0x78 guess: name (class "LevelUpFlashText"; its parent has the class "LevelUp")
    panorama::CPanelPtr<panorama::IUIPanel> m_hDragTip;     // +0x80
    bool m_bDragActive;                                     // +0x88
    bool m_bDragStarted;                                    // +0x89
    bool m_bDragValid;                                      // +0x8a
    int32_t m_nDragSlot;                                    // +0x8c
    panorama::CPanel2D* m_pShopSlots;                       // +0x90 guess: name (its children are the shop's slots)
    panorama::CPanel2D* m_pSynergyHelperIcons[5];           // +0x98..+0xc0
    panorama::CPanel2D* m_pTeammateSynergyHelperIcons[5];   // +0xc0..+0xe8
    panorama::CPanel2D* m_pUnitHintContainerSlots[5];       // +0xe8..+0x110
    int32_t m_nXPDividerCount;                              // +0x110
    panorama::CPanel2D* m_pPlayerXPDividers;                // +0x118
    panorama::CPanel2D* m_pPlayerEXPGraph;                  // +0x120
    panorama::CPanel2D* m_pPlayerEXPGraphPreview;           // +0x128
    CUtlVector<panorama::CPanel2D*> m_vecXPDividers;                       // +0x130..+0x148
    CUtlVector<void*> m_vecLockedItems;                     // +0x148..+0x160
    CUtlReference<CNewParticleEffect> m_hHoverEffect;       // +0x160..+0x178
    void* m_pHoverEffectSelf;                               // +0x178
    uint32_t m_hHoverSoundGuid;                             // +0x180
    int32_t m_nHoverSoundPriority;                          // +0x184
    bool m_bUnk188;                                         // +0x188 cleared when the shop closes, set by client.dll:0x218ff0
};
static_assert(offsetof(CDAC_UI_Shop, m_pGameStatePanel) == 0x58, "CDAC_UI_Shop::m_pGameStatePanel");
static_assert(offsetof(CDAC_UI_Shop, m_pLevelUpText) == 0x78, "CDAC_UI_Shop::m_pLevelUpText");
static_assert(offsetof(CDAC_UI_Shop, m_pShopSlots) == 0x90, "CDAC_UI_Shop::m_pShopSlots");
static_assert(offsetof(CDAC_UI_Shop, m_pPlayerXPDividers) == 0x118, "CDAC_UI_Shop::m_pPlayerXPDividers");
static_assert(offsetof(CDAC_UI_Shop, m_vecXPDividers) == 0x130, "CDAC_UI_Shop::m_vecXPDividers");
static_assert(offsetof(CDAC_UI_Shop, m_hHoverEffect) == 0x160, "CDAC_UI_Shop::m_hHoverEffect");
static_assert(offsetof(CDAC_UI_Shop, m_bUnk188) == 0x188, "CDAC_UI_Shop::m_bUnk188");
static_assert(sizeof(CDAC_UI_Shop) == 0x190, "CDAC_UI_Shop size");

extern CDAC_UI_Shop* g_pDACShopPanel; // src: client.dll:0x1181790 (cleared by the destructor 0x212910); guess: name
