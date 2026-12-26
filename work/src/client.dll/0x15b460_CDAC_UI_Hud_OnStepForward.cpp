// src: RTTI .?AVCDAC_UI_Hud@@; event "DACStepForward" (registered in ctor 0x14e700 @ 0x14ec34);
//      layout cross-checked against CDAC_UI_Hud ctor (client.dll:0x14e700) and client_panorama_social_hud_handlers.h.
// Reconstructed CDAC_UI_Hud::OnStepForward (client.dll:0x15b460, 61 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_player_slot.h"
#include "source2/client_sound_guid.h"
#include "source2/client_ui_hud_registry_actions.h"
#include "source2/client_ui_root.h"
#include "source2/dac_client_simulation.h"
#include "source2/dac_game_manager.h"
#include "source2/panorama_panel2d.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlvector.h"

struct PlayerSlotLess {
    bool operator()(const PlayerSlot_t& a, const PlayerSlot_t& b) const { return a.m_nSlot < b.m_nSlot; }
};

class CDAC_UI_Hud : public CUI_Root, public IDACGameManager::IChangeHandler {
public:
    bool OnStepForward(); // src: client.dll:0x15b460 (event "DACStepForward")

    bool m_bHudVisible;                                        // +0x058
    panorama::CPanel2D* m_pHudContainer;                       // +0x060
    panorama::CPanel2D* m_pDebugItemList;                      // +0x068
    panorama::CPanel2D* m_pDebugItemFilter;                    // +0x070
    panorama::CPanel2D* m_pBotPersonalityList;                 // +0x078
    int32_t m_nActiveTab;                                      // +0x080
    bool m_bInitialized;                                       // +0x084
    int32_t m_nCombatRound;                                    // +0x088
    panorama::CPanel2D* m_pShopPanel;                          // +0x090
    panorama::CPanel2D* m_pSynergyPanel;                       // +0x098
    int32_t m_nHoveredSlot;                                    // +0x0a0
    panorama::CPanel2D* m_pSelectedDebugItem;                  // +0x0a8
    panorama::CPanel2D* m_pSelectedBotPersonality;             // +0x0b0
    panorama::CPanel2D* m_pTalentOptionsList;                  // +0x0b8
    panorama::CPanel2D* m_pTeamMemberPanel;                    // +0x0c0
    panorama::CPanel2D* m_pUnitInventory;                      // +0x0c8
    panorama::CPanel2D* m_pItemTray;                           // +0x0d0
    panorama::CPanel2D* m_pRoundTimer;                         // +0x0d8
    panorama::CPanel2D* m_pCombatOverlay;                      // +0x0e0
    class CDAC_UI_SendUnitBar* m_pSendUnitBar;                 // +0x0e8
    panorama::CPanel2D* m_pScoreboard;                         // +0x0f0
    panorama::CPanel2D* m_pCombatLog;                          // +0x0f8
    panorama::CPanel2D* m_pUnderlordBar;                       // +0x100
    panorama::CPanel2D* m_pShopButton;                         // +0x108
    panorama::CPanel2D* m_pShopGold;                           // +0x110
    panorama::CPanel2D* m_pErrorMessage;                       // +0x118
    int32_t m_nErrorMessageTime;                               // +0x120
    panorama::CPanel2D* m_pPopupContainer;                     // +0x128
    panorama::CPanel2D* m_pMenuButtons;                        // +0x130
    panorama::CPanel2D* m_pHudZoo;                             // +0x138
    class CDAC_UI_UnderlordStatus* m_pPlayerProfile;           // +0x140
    panorama::CPanel2D* m_pPlayerIcons;                        // +0x148
    class CDAC_UI_UnderlordStatus* m_pOpponentPlayerProfile;   // +0x150
    class CDAC_UI_UnderlordStatus* m_pDuosBuddyPlayerProfile;  // +0x158
    panorama::CPanel2D* m_pSpectatorBanner;                    // +0x160
    panorama::CPanel2D* m_pMatchIntro;                         // +0x168
    bool m_bShowMatchIntro;                                    // +0x170
    panorama::CPanel2D* m_pChat;                               // +0x178
    panorama::CPanel2D* m_pDebugSearchFilterTextEntry;         // +0x180
    bool m_bChatExpanded;                                      // +0x188
    int32_t m_nDuosPendingMessageType;                         // +0x18c
    uint16_t m_nSelectedPlayerFlags;                           // +0x190
    bool m_bBoardFlipped;                                      // +0x192
    int32_t m_nSelectedPlayerIndex;                            // +0x194
    int32_t m_nSelectedPlayerGold;                             // +0x198
    int32_t m_nSelectedPlayerLevel;                            // +0x19c
    void* m_pActiveDragPanel;                                  // +0x1a0
    int32_t m_nDragItemID;                                     // +0x1a8
    uint16_t m_nDragFlags;                                     // +0x1ac
    int32_t m_nIntroStage;                                     // +0x1b0
    CWorldMapSoundGuid m_hIntroSound;                          // +0x1b4
    void* m_pDragSourcePanel;                                  // +0x1b8
    uint16_t m_nDragItemSlot;                                  // +0x1c0
    float m_flNextFastForwardTime;                             // +0x1c4
    void* m_pBenchDragSource;                                  // +0x1c8
    void* m_pBenchDragDest;                                    // +0x1d0
    void* m_pActiveTooltip;                                    // +0x1d8
    CUtlVector<panorama::CPanel2D*> m_vecBenchSlots;           // +0x1e0
    CUtlMap<PlayerSlot_t, bool, int, PlayerSlotLess> m_mapMutedPlayers; // +0x1f8
    bool m_bSteppedForward;                                    // +0x228
};
static_assert(offsetof(CDAC_UI_Hud, m_vecBenchSlots) == 0x1e0, "CDAC_UI_Hud::m_vecBenchSlots");
static_assert(offsetof(CDAC_UI_Hud, m_mapMutedPlayers) == 0x1f8, "CDAC_UI_Hud::m_mapMutedPlayers");
static_assert(offsetof(CDAC_UI_Hud, m_bSteppedForward) == 0x228, "CDAC_UI_Hud::m_bSteppedForward");

bool CDAC_UI_Hud::OnStepForward() {
    if (g_DACClientSimulation.CanFastForward() && !m_bSteppedForward) {
        m_bSteppedForward = true;
        g_ClientUIHudCommandRegistry.RequestSellSelectedUnit();
    }
    return true;
}
