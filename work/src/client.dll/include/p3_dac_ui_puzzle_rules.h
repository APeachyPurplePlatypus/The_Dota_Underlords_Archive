#pragma once
// CDAC_UI_PuzzleRules (client.dll): the puzzle rule list panel.
// src: RTTI .?AVCDAC_UI_PuzzleRules@@ (vtable client.dll:0xd449a0), factory client.dll:0x1d9630 (0x28 bytes); the
//      game-mode state is the generated protobuf class CMsgGameModeState (work/protos/gen/dac_gamemessages.pb.h; add
//      /I work/protos/gen): the constructor and the handler test the `details` oneof for kDetailsPuzzle.
#define PANORAMA_GAME_INLINE_NEW
#include "../../../include/source2/tier0_memalloc.h"
#include "../../../include/source2/panorama_event.h"
#include "../../../include/source2/panorama_panel2d.h"
#include "dac_gamemessages.pb.h"

extern panorama::CPanoramaSymbol g_Event_DACGameModeStateReceived; // src: client.dll:0x10a8d90 (registered by 0x10970)
extern CMsgGameModeState g_DACGameModeState;                       // src: client.dll:0x115a378; guess: name

class CDAC_UI_PuzzleRules : public panorama::CPanel2D {
public:
    CDAC_UI_PuzzleRules(panorama::CPanel2D* pParent, const char* pchPanelID)
        : panorama::CPanel2D(pParent, pchPanelID), m_pActiveRules(nullptr)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_puzzle_rules.xml", false, false);
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACGameModeStateReceived,
                panorama::UtlMakeDelegate(this, &CDAC_UI_PuzzleRules::OnGameModeStateReceived));
        panorama::IUIPanel* pActiveRules = m_pPanel->FindChildInLayoutFileRequired("ActiveRules");
        m_pActiveRules = pActiveRules ? static_cast<panorama::CPanel2D*>(pActiveRules->ClientPtr()) : nullptr;
        if (g_DACGameModeState.details_case() == CMsgGameModeState::kDetailsPuzzle)
            UpdateRules(nullptr, &g_DACGameModeState.details_puzzle());
    }

    bool OnGameModeStateReceived(const CMsgGameModeState& state); // src: client.dll:0x1daf70
    // guess: name and first parameter type (a pointer the two known callers pass as null; the body takes another
    // path when it is set).
    void UpdateRules(const void* pRuleSource, const CMsgGameModeState_Puzzle* pPuzzleState); // src: client.dll:0x1d9750

    panorama::CPanel2D* m_pActiveRules; // +0x20 child "ActiveRules"
};
static_assert(offsetof(CDAC_UI_PuzzleRules, m_pActiveRules) == 0x20, "CDAC_UI_PuzzleRules::m_pActiveRules");
static_assert(sizeof(CDAC_UI_PuzzleRules) == 0x28, "CDAC_UI_PuzzleRules size");
