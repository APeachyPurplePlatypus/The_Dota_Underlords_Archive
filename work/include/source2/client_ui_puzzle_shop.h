#pragma once
// src: RTTI .?AVCDAC_UI_Puzzle_Shop@@ (client.dll); str "file://{resources}/layout/dac_ui_puzzle_shop.xml"
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama/panel2d.h"

// src: RTTI .?AVCDAC_UI_Puzzle_Shop@@; the second vtable (0xd44980) belongs to a base at +0x20
class CDAC_UI_Puzzle_Shop : public panorama::CPanel2D {
public:
    bool OnUpdateLocalPlayerData(); // src: client.dll:0x1dd760 event "DACUpdateLocalPlayerData"
    void RefreshPlayerState();      // src: guess - client.dll:0x1dd850
    void UpdateAllianceShop();      // src: str "AllianceShopContainer%d" in client.dll:0x1dda40

    uint8_t m_Opaque20[0x4c]; // +0x20..+0x6c // RULE-EXCEPTION: filler-member, the second base and members that are not declared yet
    bool m_bBenchFull;        // +0x6c guess: name (0x1dda1f)
};
static_assert(offsetof(CDAC_UI_Puzzle_Shop, m_bBenchFull) == 0x6c, "CDAC_UI_Puzzle_Shop::m_bBenchFull");
