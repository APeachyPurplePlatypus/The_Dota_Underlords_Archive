#pragma once
// CDAC_UI_WorldDebug, the combat debug view of the board (8 x 8 cells).
// src: RTTI .?AVCDAC_UI_WorldDebug@@ (vtable client.dll:0xd517b0), constructor 0x244f60, factory 0x244ef0 (0x288 bytes);
//      str "file://{resources}/layout/dac_world_debug.xml"; the handlers' argument types from RTTI
//      .?AV?$CUIEvent1@PEBVCMsgRoundCombat@@@panorama@@, .?AV?$CUIEvent1@AEBVCMsgCombatDebugSnapshot@@@panorama@@
#include <stddef.h>
#include <stdint.h>

#include "panorama_panel2d.h"

class CMsgCombatDebugSnapshot;
class CMsgRoundCombat;
class CMsgCombatDebugSnapshot_PathfindingCell;

const int k_nWorldDebugBoardSize = 8; // guess: name

class CDAC_UI_WorldDebug : public panorama::CPanel2D {
public:
    CDAC_UI_WorldDebug(panorama::CPanel2D* pParent); // src: client.dll:0x244f60

    bool OnUpdateDebugCommon(const CMsgRoundCombat* pCombat);                      // src: client.dll:0x245330 event "DACUpdateDebugCommon"
    bool OnUpdateDebugPathfindingCells(const CMsgCombatDebugSnapshot& snapshot); // src: client.dll:0x245900 event "DACUpdateDebugPathfindingCells"

    static void UpdateCell(panorama::CPanel2D* pCell, const CMsgCombatDebugSnapshot_PathfindingCell& cell); // src: client.dll:0x245450; guess: name

    panorama::CPanel2D* m_apCells[k_nWorldDebugBoardSize][k_nWorldDebugBoardSize]; // +0x20
    uint64_t m_aUnk220[11];                     // +0x220 not read yet
    panorama::CPanel2D* m_pBoardCellContainer;  // +0x278 child "BoardCellContainer"
    panorama::CPanel2D* m_pBoardPathContainer;  // +0x280 child "BoardPathContainer"
};
static_assert(offsetof(CDAC_UI_WorldDebug, m_pBoardCellContainer) == 0x278, "CDAC_UI_WorldDebug::m_pBoardCellContainer");
static_assert(sizeof(CDAC_UI_WorldDebug) == 0x288, "CDAC_UI_WorldDebug size");
