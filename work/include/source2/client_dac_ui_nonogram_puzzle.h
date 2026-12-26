#pragma once
// src: RTTI (.?AVCDAC_UI_NonoGram_Puzzle@@, .?AVCPanel2D@panorama@@ in client.dll:0x197440)
//      imp:tier0.dll!V_atoi
//      str "challengeID" @ 0xd36da0
// Canonical Source 2 CDAC_UI_NonoGram_Puzzle header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"
#include "tier1/utlstring.h"

extern "C" __declspec(dllimport) int32_t V_atoi(const char* pszStr);

class CDAC_UI_NonoGram_Puzzle : public panorama::CPanel2D {
public:
    CDAC_UI_NonoGram_Puzzle(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x197240

    // src: constructor client.dll:0x197240 (child ids, sizes)
    panorama::CPanel2D* m_pPuzzleContainer; // +0x20 child "PuzzleContainer"
    panorama::CPanel2D* m_pRowHeaders;      // +0x28 child "RowHeaders"
    panorama::CPanel2D* m_pColumnHeaders;   // +0x30 child "ColumnHeaders"
    panorama::CPanel2D* m_pSolvedPicture;   // +0x38 child "SolvedPicture"
    CUtlString m_strCells;    // +0x40 guess: name (one '0' or '1' for each cell, client.dll:0x1980d3)
    CUtlString m_strSolution; // +0x48 guess: name (the cells of the solved puzzle, compared at client.dll:0x19818c)
    int32_t m_nColumns;       // +0x50 guess: name (cells in a row, client.dll:0x19807a)
    int32_t m_nField54;       // +0x54 set together with m_nColumns
    uint16_t m_nChallengeID;  // +0x58

    void LoadChallenge(uint16_t nChallengeID); // src: client.dll:0x1974f0
    bool OnClickedPuzzleCell(panorama::CPanel2D* pCell); // src: client.dll:0x198020 event "DACClickedPuzzleCell"
    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue); // src: client.dll:0x197440
};
static_assert(offsetof(CDAC_UI_NonoGram_Puzzle, m_nChallengeID) == 0x58, "CDAC_UI_NonoGram_Puzzle::m_nChallengeID");
