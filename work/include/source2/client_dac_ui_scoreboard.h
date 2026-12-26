#pragma once
// src: RTTI (.?AVCDAC_UI_Scoreboard@@, .?AVCPanel2D@panorama@@ in client.dll:0x1f5cb0)
//      str "postgame" @ 0xd48590, "true" @ 0xd04c34
// Canonical Source 2 CDAC_UI_Scoreboard header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"

class CDAC_UI_Scoreboard : public panorama::CPanel2D {
public:
    bool OnChangeRound(int nDelta); // src: client.dll:0x1f5d70 event "DACChangeScoreboardRound"
    bool OnUpdateLeaderboard();     // src: client.dll:0x1f5eb0 event "DACUpdateLeaderboard" (refreshes every section)

    bool m_bPostGame; // +0x20
    int32_t m_nUnk24; // +0x24 zeroed by the constructor client.dll:0x1f4b30
#ifdef PROTOBUF_dac_5fgamemessages_2eproto__INCLUDED
    CMsgPublicPostMatchStats m_PostMatchStats; // +0x28 RTTI vtable client.dll:0xdb6dd0
#else
    uint64_t m_PostMatchStats[8]; // +0x28 RTTI CMsgPublicPostMatchStats (0x40 bytes)
#endif
    int32_t m_nSelectedRound; // +0x68 guess: name; clamped to the longest round list of the players

    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue); // src: client.dll:0x1f5cb0
};
static_assert(offsetof(CDAC_UI_Scoreboard, m_bPostGame) == 0x20, "CDAC_UI_Scoreboard::m_bPostGame");
static_assert(offsetof(CDAC_UI_Scoreboard, m_nSelectedRound) == 0x68, "CDAC_UI_Scoreboard::m_nSelectedRound");
