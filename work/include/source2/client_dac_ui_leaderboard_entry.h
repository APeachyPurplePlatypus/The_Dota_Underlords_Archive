#pragma once
// src: RTTI (.?AVCDAC_UI_LeaderboardEntry@@, .?AVCPanel2D@panorama@@ in client.dll:0x176750)
//      str "shownotifications" @ 0xd30148
// Canonical Source 2 CDAC_UI_LeaderboardEntry header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"

extern bool Leaderboard_ParseBool(const char* pszVal, bool* pbOut); // src: client.dll:0xb3bdc0

class CDAC_UI_LeaderboardEntry : public panorama::CPanel2D {
public:
    uint64_t m_nReserved20;    // +0x20
    uint32_t m_nReserved28;    // +0x28
    bool m_bShowNotifications; // +0x2c

    bool BSetProperty(const panorama::CPanoramaSymbol& symName, const char* pszValue); // src: client.dll:0x176750
};
static_assert(offsetof(CDAC_UI_LeaderboardEntry, m_bShowNotifications) == 0x2c, "m_bShowNotifications");
