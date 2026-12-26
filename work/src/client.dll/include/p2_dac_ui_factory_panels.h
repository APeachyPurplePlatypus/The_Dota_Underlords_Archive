#pragma once
// Small game UI panel classes whose constructors are inlined into their panel factories (client.dll).
// src: RTTI .?AVCRewardItemPanel2D@@ (vtable 0xd0f258), .?AVCDAC_UI_PuzzleStatus@@ (0xd44480),
//      .?AVCDAC_DB_Control_CityCrawl_Challenges@@ (0xd0e548), .?AVCDAC_UI_FriendElementContainer@@ (0xd29fc0);
//      sizes from the factory allocations (0x096160: 0x20, 0x1e0680: 0x20, 0x09d240: 0x28, 0x144ce0: 0x20); event names from the registrar stubs of the event-type
//      globals.
// Game code allocates panels with the tier0 inline operator new (PANORAMA_GAME_INLINE_NEW, see panorama/panel2d.h).
#define PANORAMA_GAME_INLINE_NEW
#include "../../../include/source2/tier0_memalloc.h"
#include "../../../include/source2/panorama_event.h"
#include "../../../include/source2/panorama_panel2d.h"
#include "../../../include/source2/client_panorama_uievent_factories.h" // PlayerSlot_t
#include "cdac_ui_puzzle_status.h"

extern panorama::CPanoramaSymbol g_Event_DACPublicPlayerStateUpdated; // src: client.dll:0x10a8fac (CUIEvent1<PlayerSlot_t>)
extern panorama::CPanoramaSymbol g_Event_DACChallengeSelectUnderlord; // src: client.dll:0x10a85a8 (CUIEvent1<unsigned int>)

extern panorama::CPanoramaSymbol g_Event_ScrolledIntoView;            // src: client.dll:0x104c108 (CUIPanelEvent0, registered by 0x69110)
extern panorama::CPanoramaSymbol g_Event_ScrolledOutOfView;           // src: client.dll:0x104c10c (CUIPanelEvent0)

// src: RTTI .?AVCRewardItemPanel2D@@
class CRewardItemPanel2D : public panorama::CPanel2D {
public:
    CRewardItemPanel2D(panorama::CPanel2D* pParent, const char* pchPanelID) : panorama::CPanel2D(pParent, pchPanelID) {}
    virtual ~CRewardItemPanel2D();
};
static_assert(sizeof(CRewardItemPanel2D) == 0x20, "CRewardItemPanel2D size");

// src: RTTI .?AVCDAC_DB_Control_CityCrawl_Challenges@@
class CDAC_DB_Control_CityCrawl_Challenges : public panorama::CPanel2D {
public:
    CDAC_DB_Control_CityCrawl_Challenges(panorama::CPanel2D* pParent, const char* pchPanelID)
        : panorama::CPanel2D(pParent, pchPanelID), m_nSelectedUnderlord(1)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_db_control_citycrawl_challenges.xml", false, false);
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACPublicPlayerStateUpdated,
                panorama::UtlMakeDelegate(this, &CDAC_DB_Control_CityCrawl_Challenges::OnPublicPlayerStateUpdated));
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACChallengeSelectUnderlord,
                panorama::UtlMakeDelegate(this, &CDAC_DB_Control_CityCrawl_Challenges::OnChallengeSelectUnderlord));
        FUN_0009d740();
        OnChallengeSelectUnderlord(m_nSelectedUnderlord);
    }

    bool OnPublicPlayerStateUpdated(PlayerSlot_t nSlot);       // src: client.dll:0x09d370
    bool OnChallengeSelectUnderlord(uint32_t nUnderlord);      // src: client.dll:0x09d380 (stores its argument at +0x20,
                                                               //      str "UnderlordTab_%u", "ActiveTab")
    void UpdateUnavailableChallenges();                        // src: client.dll:0x09d560; guess: name (class "ChallengesUnavailable")
    void FUN_0009d740();                                       // src: client.dll:0x09d740 (real name unknown)

    uint32_t m_nSelectedUnderlord; // +0x20 guess: name (argument of the DACChallengeSelectUnderlord handler)
};
static_assert(offsetof(CDAC_DB_Control_CityCrawl_Challenges, m_nSelectedUnderlord) == 0x20, "m_nSelectedUnderlord");
static_assert(sizeof(CDAC_DB_Control_CityCrawl_Challenges) == 0x28, "CDAC_DB_Control_CityCrawl_Challenges size");

// src: RTTI .?AVCDAC_UI_FriendElementContainer@@
class CDAC_UI_FriendElementContainer : public panorama::CPanel2D {
public:
    CDAC_UI_FriendElementContainer(panorama::CPanel2D* pParent, const char* pchPanelID)
        : panorama::CPanel2D(pParent, pchPanelID)
    {
        m_pPanel->SetAcceptsInput(true);
        if (g_pUIEngine)
            g_pUIEngine->RegisterEventHandler(
                g_Event_ScrolledIntoView, this,
                panorama::UtlMakeDelegate(this, &CDAC_UI_FriendElementContainer::OnScrolledIntoView));
        if (g_pUIEngine)
            g_pUIEngine->RegisterEventHandler(
                g_Event_ScrolledOutOfView, this,
                panorama::UtlMakeDelegate(this, &CDAC_UI_FriendElementContainer::OnScrolledOutOfView));
    }
    virtual ~CDAC_UI_FriendElementContainer() {}

    bool OnScrolledIntoView(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel);  // src: client.dll:0x144df0
    bool OnScrolledOutOfView(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel); // src: client.dll:0x144e30
};
static_assert(sizeof(CDAC_UI_FriendElementContainer) == 0x20, "CDAC_UI_FriendElementContainer size");
