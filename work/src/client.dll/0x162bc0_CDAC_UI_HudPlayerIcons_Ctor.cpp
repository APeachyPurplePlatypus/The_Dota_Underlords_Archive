// src: RTTI .?AVCDAC_UI_HudPlayerIcons@@ (vtable client.dll:0xd29398);
//      str "file://{resources}/layout/dac_ui_hud_player_icons.xml"; event names from the registrar stubs of the globals
#define PANORAMA_GAME_INLINE_NEW
#include "source2/panorama_event.h"
#include "source2/client_ui_dps_chart.h"
#include "source2/client_ui_inventory.h"
#include "source2/client_ui_main.h"
#include "source2/client_ui_panel_layouts.h"

extern panorama::CPanoramaSymbol g_Event_DACEnableBattleStats;        // src: client.dll:0x10a8d38
extern panorama::CPanoramaSymbol g_Event_DACShowItemsTab;             // src: client.dll:0x10a8d2c
extern panorama::CPanoramaSymbol g_Event_DACShowSynergiesTab;         // src: client.dll:0x10a8d28
extern panorama::CPanoramaSymbol g_Event_DACShowBattleStatsTab;       // src: client.dll:0x10a8d34
extern panorama::CPanoramaSymbol g_Event_DACResolutionChanged;        // src: client.dll:0x10a8f8c
extern panorama::CPanoramaSymbol g_Event_DACForceMobileLayoutChanged; // src: client.dll:0x10a8e98
extern panorama::CPanoramaSymbol g_Event_DACLoadPuzzleCode;           // src: client.dll:0x10a8da4

// Same body as in include/p8_event_registration.h, which cannot be included with dac_gamemessages.pb.h (two
// definitions of EDuosMessageType).
template <class T, typename... Args>
static inline void RegisterForUnhandledEvent(const panorama::CPanoramaSymbol& symEvent, T* pObject,
                                             bool (T::*pfnHandler)(Args...)) {
    if (g_pUIEngine)
        g_pUIEngine->RegisterForUnhandledEvent(symEvent, panorama::UtlMakeDelegate(pObject, pfnHandler));
}

// client.dll:0x162bc0
CDAC_UI_HudPlayerIcons::CDAC_UI_HudPlayerIcons(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_nRightPlayer(-1)
    , m_nField24(0)
    , m_nField28(0)
    , m_pSynergiesSection(nullptr)
    , m_pSynergyIcons(nullptr)
    , m_nField40(0)
    , m_pItemsSection(nullptr)
    , m_pItems(nullptr)
    , m_pBattleStatsSection(nullptr)
    , m_pBattleStats(nullptr)
    , m_pDPS(nullptr)
    , m_pField70(nullptr)
    , m_flAspectNarrow(4.0f / 3.0f)
    , m_flAspectWide(16.0f / 9.0f)
    , m_ulField80(0)
    , m_ulField88(0)
    , m_ulField90(0)
    , m_ulField98(0)
    , m_bFieldA0(false)
    , m_bFieldA1(false)
    , m_bFieldA2(false)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_hud_player_icons.xml", false, false);
    RegisterForUnhandledEvent(g_Event_DACEnableBattleStats, this, &CDAC_UI_HudPlayerIcons::OnEnableBattleStats);
    RegisterForUnhandledEvent(g_Event_DACShowItemsTab, this, &CDAC_UI_HudPlayerIcons::OnShowItemsTab);
    RegisterForUnhandledEvent(g_Event_DACShowSynergiesTab, this, &CDAC_UI_HudPlayerIcons::OnShowSynergiesTab);
    RegisterForUnhandledEvent(g_Event_DACShowBattleStatsTab, this, &CDAC_UI_HudPlayerIcons::OnShowBattleStatsTab);
    RegisterForUnhandledEvent(g_Event_DACResolutionChanged, this, &CDAC_UI_HudPlayerIcons::OnResolutionChanged);
    RegisterForUnhandledEvent(g_Event_DACForceMobileLayoutChanged, this, &CDAC_UI_HudPlayerIcons::OnResolutionChanged);
    RegisterForUnhandledEvent(g_Event_DACLoadPuzzleCode, this, &CDAC_UI_HudPlayerIcons::OnLoadPuzzleCode);

    m_pSynergiesSection = FindChildInLayoutFileRequired("SynergiesSection");
    m_pSynergyIcons = FindChildInLayoutFileRequired("SynergyIcons");
    m_pItemsSection = FindChildInLayoutFileRequired("ItemsSection");
    m_pItems = static_cast<CDAC_UI_Inventory*>(FindChildInLayoutFileRequired("Items"));
    m_pBattleStatsSection = FindChildInLayoutFileRequired("BattleStatsSection");
    m_pBattleStats = FindChildInLayoutFileRequired("BattleStats");
    m_pDPS = static_cast<CDAC_UI_DPSChart*>(FindChildInLayoutFileRequired("DPS"));

    m_nRightPlayer = m_pPanel->AscendantHasClass("RightPlayer") ? 1 : 0;
    OnResolutionChanged();

    const bool bCondensedLayout = g_pDACUIMain->m_bCondensedLayout;
    if (m_nRightPlayer == 0 && !bCondensedLayout)
        m_pPanel->AddClass("ShowSynergiesCondensed");
    else if (m_nRightPlayer == 1 && !bCondensedLayout)
        m_pPanel->AddClass("ShowSynergies");
}
