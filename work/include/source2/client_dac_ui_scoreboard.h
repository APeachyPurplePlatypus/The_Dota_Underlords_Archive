#pragma once
// src: RTTI (.?AVCDAC_UI_Scoreboard@@, .?AVCPanel2D@panorama@@ in client.dll:0x1f5cb0)
//      str "postgame" @ 0xd48590, "true" @ 0xd04c34
// Canonical Source 2 CDAC_UI_Scoreboard header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"
#include "tier1/utlvector.h"

#ifdef PROTOBUF_dac_5fgamemessages_2eproto__INCLUDED
#include "dac_definitions.h"
#include "dac_game_manager.h"
#include "dac_shareddefs.h"

enum { k_nFirstUnderlordUnitID = 1000 }; // guess: name; underlords are the units from this id on (client.dll:0x1f7291)
#endif

class CDAC_UI_Scoreboard : public panorama::CPanel2D {
public:
    bool OnChangeRound(int nDelta); // src: client.dll:0x1f5d70 event "DACChangeScoreboardRound"
#ifdef PROTOBUF_dac_5fgamemessages_2eproto__INCLUDED
    bool OnPublicPostMatchStats(const CMsgPublicPostMatchStats& stats); // src: client.dll:0x1f5df0; guess: name
    using PlayerInfo_t = CMsgPublicPostMatchStats_PlayerInfo;
    using Round_t = CMsgPublicPostMatchStats_PlayerPerRoundInfo;

    // guess: name. The panel of a player in a section, made when the section has none yet.
    panorama::CPanel2D* FindOrCreatePlayerPanel(panorama::CPanel2D* pContainer, const char* pszName, const PlayerInfo_t& player); // src: client.dll:0x1fa910
    void UpdateAlliances(const PlayerInfo_t& player); // src: client.dll:0x1f76e0 str "Alliances"; guess: name, after UpdatePoster
    void UpdatePoster(const PlayerInfo_t& player); // src: client.dll:0x1f70d0 str "CDAC_UI_Scoreboard::UpdatePoster"

    // guess: name. The given round of a player, or the last one of a player who was out before it.
    // src: expanded in client.dll:0x1f712b and 0x1f7d7f
    const Round_t* FindRound(const PlayerInfo_t& player, int nSelectedRound, bool* pbOldRound) const {
        const Round_t* pSelected = nullptr;
        *pbOldRound = true;
        int nRound = 0;
        for (const Round_t& round : player.rounds()) {
            pSelected = &round;
            if (nRound == nSelectedRound) {
                *pbOldRound = false;
                break;
            }
            ++nRound;
        }
        return pSelected;
    }

    // guess: name. The underlord among the units of a round. src: expanded in client.dll:0x1f71a9 and 0x1f7e70;
    // a function of its own in the Linux build (0x8db950).
    UnderlordID_t GetUnderlord(const Round_t& round) const {
        for (const CMsgUnit& unit : round.units()) {
            const DACUnitDef* pUnitDef = g_pDACGameManager->FindUnitDefinition(unit.unit_id());
            if (pUnitDef && pUnitDef->m_bIsUnderlord) {
                UnderlordID_t underlordID;
                underlordID.m_Value = unit.unit_id() - k_nFirstUnderlordUnitID;
                return underlordID;
            }
        }
        return UnderlordID_t();
    }
#endif
    bool OnUpdateLeaderboard();     // src: client.dll:0x1f5eb0 event "DACUpdateLeaderboard" (refreshes every section)

    bool m_bPostGame; // +0x20
    int32_t m_nUnk24; // +0x24 zeroed by the constructor client.dll:0x1f4b30
#ifdef PROTOBUF_dac_5fgamemessages_2eproto__INCLUDED
    CMsgPublicPostMatchStats m_PostMatchStats; // +0x28 RTTI vtable client.dll:0xdb6dd0
#else
    uint64_t m_PostMatchStats[8]; // +0x28 RTTI CMsgPublicPostMatchStats (0x40 bytes)
#endif
    int32_t m_nSelectedRound; // +0x68 guess: name; clamped to the longest round list of the players
    uint64_t m_nMatchID;      // +0x70 guess: name; match_id of the shown statistics

    // Child panels; the names are those of the layout (constructor client.dll:0x1f4d0f..0x1f5a13).
    panorama::CPanel2D* m_pSectionScrollable;    // +0x78
    panorama::CPanel2D* m_pPlaceContainer;       // +0x80
    panorama::CPanel2D* m_pTeamContainer;        // +0x88
    panorama::CPanel2D* m_pPosterContainer;      // +0x90
    panorama::CPanel2D* m_pNameContainer;        // +0x98
    panorama::CPanel2D* m_pHealthContainer;      // +0xa0
    panorama::CPanel2D* m_pRankContainer;        // +0xa8
    panorama::CPanel2D* m_pRecordContainer;      // +0xb0
    panorama::CPanel2D* m_pNetWorthContainer;    // +0xb8
    panorama::CPanel2D* m_pAlliancesContainer;   // +0xc0
    panorama::CPanel2D* m_pUnderlordContainer;   // +0xc8
    panorama::CPanel2D* m_pRosterContainer;      // +0xd0
    panorama::CPanel2D* m_pBenchContainer;       // +0xd8
    panorama::CPanel2D* m_pGlobalsContainer;     // +0xe0
    CUtlVector<panorama::CPanel2D*> m_vecContainers; // +0xe8 guess: name; every container above except the scrollable

    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue); // src: client.dll:0x1f5cb0
};
static_assert(offsetof(CDAC_UI_Scoreboard, m_bPostGame) == 0x20, "CDAC_UI_Scoreboard::m_bPostGame");
static_assert(offsetof(CDAC_UI_Scoreboard, m_nSelectedRound) == 0x68, "CDAC_UI_Scoreboard::m_nSelectedRound");
static_assert(offsetof(CDAC_UI_Scoreboard, m_vecContainers) == 0xe8, "CDAC_UI_Scoreboard::m_vecContainers");
static_assert(sizeof(CDAC_UI_Scoreboard) == 0x100, "CDAC_UI_Scoreboard size");
