#pragma once
// PlayerSlot_t: the one-byte player slot type of the DAC game code (schema atomic "PlayerSlot_t": registered as the
// type of CDACPlayerState::m_unPlayerSlot and CDAC_Talent::m_nPlayerSlot by their schema class ops, server.dll:0x0bf3b1).
// Moved out of server_gamemodes.h unchanged so that headers which only need the slot type (server_dac_talent.h) do
// not pull in the game-mode header.
#include <stdint.h>

// guess: type and member name. Game code passes player slots as a one-byte aggregate BY VALUE: the inline player-state
// finder of the game modes gives the shipped code only with such a parameter (server.dll 0x21fd60; a plain uint8_t
// parameter is two bytes off, work/cal/gm2/h21fd60_u8.cpp). Asserts name the invalid value INVALID_PLAYER_SLOT
// (str "m_unHumanPlayerSlot != INVALID_PLAYER_SLOT", CDAC_GM_Tutorial::StartNewGame 0x21f500: slot 0).
struct PlayerSlot_t {
    uint8_t m_Data = 0; // default 0: a default-constructed slot is stored as an immediate byte (server.dll:0x2104e1 / 0x2104ea,
                        // the element constructor inlined into CDAC_GM_Normal::CalculateNeutralCombatAssignments); the
                        // client-side class has the same zeroing default constructor (client_panorama_uievent_factories.h)
    // compared as a value by CUtlVector<PlayerSlot_t>::Find (str "m_vecParentPlayerSlots.Find( unPlayerSlot ) == ...").
    // guess: the operand order (the searched value is the left operand of the shipped compare, `cmp bl,[rcx+rax]` at
    // server.dll:0x325720, as in the inline player finders of CDACGameRules).
    bool operator==(const PlayerSlot_t& other) const { return other.m_Data == m_Data; }
    // str "unPlayerSlot != INVALID_PLAYER_SLOT" (CDACPlayerState::Init, `test dl,dl` at server.dll:0x328508)
    bool operator!=(const PlayerSlot_t& other) const { return other.m_Data != m_Data; }
};
// str "unPlayerSlot != INVALID_PLAYER_SLOT": slot 0 (the default-constructed slot)
const PlayerSlot_t INVALID_PLAYER_SLOT;
