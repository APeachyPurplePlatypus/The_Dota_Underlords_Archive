#pragma once
// src: RTTI .?AVCDAC_UI_PostGame_Stats_Overview@@ (client.dll); the child "StatsPage" of the post game page (0xd84f4, 0xd9a08).
// guess: member and method names.
#include "dac_gamemessages.pb.h"
#include "source2/panorama_panel2d.h"

class CDAC_UI_PostGame_Stats_Overview : public panorama::CPanel2D {
public:
    void UpdateStats();   // src: client.dll:0x1d5990
    void UpdateTalents(); // src: client.dll:0x1d68e0, called by UpdateStats

    void* m_pUnk20;                          // +0x20 not read yet
    void* m_pUnk28;                          // +0x28 not read yet
    panorama::CPanel2D* m_pGlobalItems;      // +0x30 "HasGlobalItems" (0x1d5cb9)
    panorama::CPanel2D* m_pTalents;          // +0x38 "HasTalents"
    CMsgIndividualPostMatchStats m_Stats;    // +0x40
};
static_assert(offsetof(CDAC_UI_PostGame_Stats_Overview, m_Stats) == 0x40, "CDAC_UI_PostGame_Stats_Overview::m_Stats");
