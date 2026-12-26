#pragma once
// src: str ("FadedOut" @ 0xd09ec8, "ShowingPuzzleIntro" @ 0xd2d648, "IsDraggingItem" @ 0xd1f740,
//           "VersusScreenVisible" @ 0xd2d9b0, "ZooVisible" @ 0xd2e280, "IntroFadeIn" @ 0xd2e270,
//           "ShowPostGameScoreboard" @ 0xd11ae8, "TabPageUnderlord" @ 0xd2e2e0,
//           "AnimatePlayers" @ 0xd32148, "ShowMatchOver" @ 0xd32218, "Visible" @ 0xd2b360,
//           "ShowTalentBrowser" @ 0xd4ca68)
//      client.dll:0x0abdf0..0x21cd70 (16 exact-refs AddClass/RemoveClass panel event handlers)
// Canonical Panorama UI panel CSS-class event handlers (reads panorama_panel2d.h read-only).

#include "panorama_panel2d.h"

class CDACPanelClassEventHandler : public panorama::CPanel2D {
public:
    bool OnAddFadedOut();                  // src: client.dll:0x0abdf0
    bool OnAddShowingPuzzleIntro();        // src: client.dll:0x1569d0
    bool OnAddIsDraggingItem();            // src: client.dll:0x158210
    bool OnAddVersusScreenVisible();       // src: client.dll:0x1582a0
    bool OnAddZooVisible();                // src: client.dll:0x15cfc0
    bool OnAddIntroFadeIn();               // src: client.dll:0x15d000

    bool OnRemoveShowPostGameScoreboard(); // src: client.dll:0x0e0990
    bool OnRemoveShowingPuzzleIntro();     // src: client.dll:0x1569f0
    bool OnRemoveVersusScreenVisible();    // src: client.dll:0x1582c0
    bool OnRemoveZooVisible();             // src: client.dll:0x15cfe0
    bool OnRemoveIntroFadeIn();            // src: client.dll:0x15d020
    bool OnRemoveTabPageUnderlord();       // src: client.dll:0x15f580
    bool OnRemoveAnimatePlayers();         // src: client.dll:0x185cf0
    bool OnRemoveShowMatchOver();          // src: client.dll:0x186510
    bool OnRemoveVisible();                // src: client.dll:0x1ecc20
    bool OnRemoveShowTalentBrowser();      // src: client.dll:0x21cd70
};
