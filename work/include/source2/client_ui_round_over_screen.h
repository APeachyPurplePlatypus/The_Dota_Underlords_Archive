#pragma once
// src: RTTI .?AVCDAC_UI_RoundOverScreen@@, constructor client.dll:0x1e6b60, factory 0x1e5fc0 (0x158 bytes)
#include <stddef.h>
#include <stdint.h>

#include "panorama_panel2d.h"

class CMsgGameModeState;
class CMsgPlayerCombatResult;
class PlayerSlot_t;

class CDAC_UI_RoundOverScreen : public panorama::CPanel2D {
public:
    CDAC_UI_RoundOverScreen(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1e6b60

    bool OnRoundOverHidden(); // src: client.dll:0x1e78e0; guess: name (removes every state class of the screen)

    bool OnSelectedPlayerChanged(); // src: client.dll:0x1e9750 event "DACSelectedPlayerChanged"

    // src: client.dll:0x1ea420 event "DACGameModeStateReceived" (keeps the combat results of a duos match)
    bool OnGameModeStateReceived(const CMsgGameModeState& msgState);

    // src: client.dll:0x1e83d0 event "DACShowRoundLevel" (the damage the round itself did, as stars)
    bool OnShowRoundLevel();

    // src: client.dll:0x1e7610 event "DACPlayerCombatResult"
    bool OnPlayerCombatResult(PlayerSlot_t nPlayerSlot, const CMsgPlayerCombatResult& msgResult);
    void SetupDefaultRoundOver(const CMsgPlayerCombatResult& msgResult); // src: client.dll:0x1e7260 (assert text)

    uint64_t m_aFields20[1];
    int32_t m_nHealthLost;    // +0x28 dialog variable "healthlost"
    int32_t m_nField2C;
    uint64_t m_aFields30[9]; // +0x30..+0x78
    int32_t m_nVictoryLevel; // +0x78 guess: name (CMsgPlayerCombatResult::victory_level, client.dll:0x1e7728)
    int32_t m_nField7c;      // +0x7c
    uint64_t m_aFields80[3]; // +0x80..+0x98
#ifdef PROTOBUF_dac_5fgamemessages_2eproto__INCLUDED
    CMsgGameModeState_Duos m_DuosState; // +0x98 constructor 0x36ac70
#else
    uint64_t m_DuosState[7]; // +0x98 // RULE-EXCEPTION: filler-member, opaque storage of the CMsgGameModeState_Duos message (0x38 bytes) in sources without the generated header
#endif
#ifdef PROTOBUF_dac_5fgamemessages_2eproto__INCLUDED
    CMsgPlayerCombatResult m_CombatResult; // +0xd0
#else
    uint64_t m_CombatResult[13]; // +0xd0 CMsgPlayerCombatResult (0x68 bytes)
#endif
    uint64_t m_aFields138[4]; // +0x138..+0x158
};
static_assert(offsetof(CDAC_UI_RoundOverScreen, m_nVictoryLevel) == 0x78, "CDAC_UI_RoundOverScreen::m_nVictoryLevel");
static_assert(offsetof(CDAC_UI_RoundOverScreen, m_DuosState) == 0x98, "CDAC_UI_RoundOverScreen::m_DuosState");
static_assert(offsetof(CDAC_UI_RoundOverScreen, m_CombatResult) == 0xd0, "CDAC_UI_RoundOverScreen::m_CombatResult");
static_assert(offsetof(CDAC_UI_RoundOverScreen, m_aFields138) == 0x138, "CDAC_UI_RoundOverScreen tail");
static_assert(sizeof(CDAC_UI_RoundOverScreen) == 0x158, "CDAC_UI_RoundOverScreen size");
