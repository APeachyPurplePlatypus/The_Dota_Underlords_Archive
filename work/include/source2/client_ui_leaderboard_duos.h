#pragma once
// src: RTTI (.?AVCDAC_UI_Leaderboard_Duos@@ in client.dll:0x172010)
// Canonical Source 2 CDAC_UI_Leaderboard_Duos header (reads gameeventmanager.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_player_slot.h"
#include "gameeventmanager.h"
#include "panorama_panel2d.h"

struct CDuosLeaderboardSubA {
    uint8_t m_Opaque00[0x28]; // +0x00..+0x28 // RULE-EXCEPTION: filler-member, opaque leaderboard sub-object A (dtor 0x18ef10)
    ~CDuosLeaderboardSubA();  // src: client.dll:0x18ef10
};
static_assert(sizeof(CDuosLeaderboardSubA) == 0x28, "CDuosLeaderboardSubA size");

struct CDuosLeaderboardVecB {
    int32_t m_Size;                     // +0x00
    uint32_t m_nAlign04;                // +0x04
    CUtlMemoryMemAlloc<void*> m_Memory; // +0x08..+0x18

    void DestroyElements(); // src: client.dll:0x190940
    ~CDuosLeaderboardVecB() {
        DestroyElements();
    }
};
static_assert(sizeof(CDuosLeaderboardVecB) == 0x18, "CDuosLeaderboardVecB size");

struct CDuosLeaderboardSubC {
    uint8_t m_Opaque00[0x28]; // +0x00..+0x28 // RULE-EXCEPTION: filler-member, opaque leaderboard sub-object C (dtor 0x123a60)
    ~CDuosLeaderboardSubC();  // src: client.dll:0x123a60
};
static_assert(sizeof(CDuosLeaderboardSubC) == 0x28, "CDuosLeaderboardSubC size");

class CDAC_UI_Leaderboard_Duos : public panorama::CPanel2D {
public:
    virtual ~CDAC_UI_Leaderboard_Duos() override; // src: client.dll:0x172010

    bool OnPlayerCombatResult(PlayerSlot_t playerSlot, const class CMsgPlayerCombatResult& result); // src: client.dll:0x174dd0 event "DACPlayerCombatResult"
    // src: client.dll:0x1744f0; guess: every name (finds or makes the panel of a team's combat)
    panorama::CPanel2D* GetTeamCombatPanel(int nTeam, bool bNeutral, bool bCreate);
    bool OnSelectCombat(panorama::CPanel2D* pCombat, PlayerSlot_t playerSlot); // src: client.dll:0x1757b0 event "DACLeaderboardDuosSelectCombat"

    uint64_t m_nUnk20[2];         // +0x20..+0x30 use unknown
    CDuosLeaderboardSubA m_SubA;  // +0x30..+0x58
    CDuosLeaderboardVecB m_VecB;  // +0x58..+0x70
    uint8_t m_Opaque70[0x18];     // +0x70..+0x88 // RULE-EXCEPTION: filler-member, opaque leaderboard fields between m_VecB and m_SubC
    CDuosLeaderboardSubC m_SubC;  // +0x88..+0xb0
    uint64_t m_nUnkB0[2];         // +0xb0..+0xc0 use unknown (the constructor zeroes the first one)
    panorama::CPanel2D* m_pViewedCombat; // +0xc0 guess: name (the combat that has the class "Viewing")
    int32_t m_nUnkC8;             // +0xc8 constructor -1
};
static_assert(offsetof(CDAC_UI_Leaderboard_Duos, m_SubA) == 0x30, "CDAC_UI_Leaderboard_Duos::m_SubA");
static_assert(offsetof(CDAC_UI_Leaderboard_Duos, m_VecB) == 0x58, "CDAC_UI_Leaderboard_Duos::m_VecB");
static_assert(offsetof(CDAC_UI_Leaderboard_Duos, m_SubC) == 0x88, "CDAC_UI_Leaderboard_Duos::m_SubC");
static_assert(sizeof(CDAC_UI_Leaderboard_Duos) == 0xd0, "CDAC_UI_Leaderboard_Duos size");
