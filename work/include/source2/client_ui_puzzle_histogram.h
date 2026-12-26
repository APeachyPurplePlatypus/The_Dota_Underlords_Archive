#pragma once
// src: RTTI (.?AVCDAC_UI_PuzzleHistogram@@ in client.dll:0x1d74e0)
// Canonical Source 2 CDAC_UI_PuzzleHistogram header (client.dll).

#include <stddef.h>
#include <stdint.h>

#include "panorama/panel2d.h"

struct CPuzzleHistogramSeries {
    uint8_t m_Opaque00[0x58]; // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque histogram series storage (dtor 0x0b8940)
    ~CPuzzleHistogramSeries(); // src: client.dll:0x0b8940
};
static_assert(sizeof(CPuzzleHistogramSeries) == 0x58, "CPuzzleHistogramSeries size");

class CDAC_UI_PuzzleHistogram : public panorama::CPanel2D {
public:
    virtual ~CDAC_UI_PuzzleHistogram() override; // src: client.dll:0x1d74e0

    bool OnSelectTab(int nTab); // src: client.dll:0x1d8ba0 event "DACPuzzleHistogramSelectTab"
    bool OnSteamLeaderboardUpdated(const char* pszLeaderboard); // src: client.dll:0x1d8c10 event "DACSteamLeaderboardUpdated"; refreshes when it is the shown leaderboard
    void UpdateSteamLeaderboard(); // src: client.dll:0x1d86a0; guess: name
    void UpdateHistogram();     // src: client.dll:0x1d75b0; guess: name (str "HistogramStatus", "PendingHistogramData")

    int32_t m_nPuzzleID;    // +0x20 guess: name; the number in the leaderboard names ("puzzle_leaderboard_gold_%u")
    int32_t m_nSelectedTab; // +0x24 1 net worth, 2 duration, 3 survival, 4 units
    CPuzzleHistogramSeries m_SeriesA; // +0x28..+0x80
    CPuzzleHistogramSeries m_SeriesB; // +0x80..+0xd8
};
static_assert(offsetof(CDAC_UI_PuzzleHistogram, m_SeriesA) == 0x28, "CDAC_UI_PuzzleHistogram::m_SeriesA");
static_assert(offsetof(CDAC_UI_PuzzleHistogram, m_SeriesB) == 0x80, "CDAC_UI_PuzzleHistogram::m_SeriesB");
static_assert(sizeof(CDAC_UI_PuzzleHistogram) == 0xd8, "CDAC_UI_PuzzleHistogram size");
