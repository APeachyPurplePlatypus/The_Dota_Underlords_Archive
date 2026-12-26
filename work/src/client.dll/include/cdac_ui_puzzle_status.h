#pragma once
// CDAC_UI_PuzzleStatus (moved here from p2_dac_ui_factory_panels.h, so that a source can use it together with the
// generated dac_gamemessages.pb.h).
#ifndef PANORAMA_GAME_INLINE_NEW
#define PANORAMA_GAME_INLINE_NEW
#endif
#include "../../../include/source2/tier0_memalloc.h"
#include "../../../include/source2/panorama_event.h"
#include "../../../include/source2/panorama_panel2d.h"

extern panorama::CPanoramaSymbol g_Event_DACGameModeStateReceived;    // src: client.dll:0x10a8d90 (registered by 0x10970)

// The game-mode state message passed to DACGameModeStateReceived handlers; the last received one is kept in a global
// (client.dll:0x115a378) that new panels read once in their constructor.
// src: generated protobuf class CMsgGameModeState (work/protos/dac_gamemessages.proto): handlers test the `details`
//      oneof case at +0x20 against kDetailsPuzzle (6) and fall back to _CMsgGameModeState_Puzzle_default_instance_
//      (client.dll:0x1135ad0), e.g. client.dll:0x161a40. (p3: was a guessed opaque type CDACGameModeState.)
class CMsgGameModeState;
extern CMsgGameModeState g_DACGameModeState; // src: client.dll:0x115a378; guess: name

// src: RTTI .?AVCDAC_UI_PuzzleStatus@@
class CDAC_UI_PuzzleStatus : public panorama::CPanel2D {
public:
    CDAC_UI_PuzzleStatus(panorama::CPanel2D* pParent, const char* pchPanelID) : panorama::CPanel2D(pParent, pchPanelID)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_puzzle_status.xml", false, false);
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACGameModeStateReceived,
                panorama::UtlMakeDelegate(this, &CDAC_UI_PuzzleStatus::OnGameModeStateReceived));
        OnGameModeStateReceived(g_DACGameModeState);
    }
    virtual ~CDAC_UI_PuzzleStatus() {}

    bool OnGameModeStateReceived(const CMsgGameModeState& state); // src: client.dll:0x1e0770
};
static_assert(sizeof(CDAC_UI_PuzzleStatus) == 0x20, "CDAC_UI_PuzzleStatus size");
