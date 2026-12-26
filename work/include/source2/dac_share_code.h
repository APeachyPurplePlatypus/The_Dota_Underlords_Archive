#pragma once
// The two boards that a share code describes.
// src: str "DACDebugCopyShareCode" (event, handler client.dll:0x1554d0): the object is filled by 0x6c8f00 and turned into the text of
//      the clipboard by 0x6c7c30. guess: every name.
#include <stdint.h>

class CMsgPublicPlayerState;
class CUtlString;

struct DACShareCode_t {
    void InitFromPlayers();                    // src: client.dll:0x6c8f00 (the viewed player and the opponent)
    CUtlString ToString() const;               // src: client.dll:0x6c7c30

    uint8_t m_Opaque0[0x1a8]; // RULE-EXCEPTION: filler-member, two boards that are not declared yet (0x6c90b0 fills them)
};
static_assert(sizeof(DACShareCode_t) == 0x1a8, "DACShareCode_t size");

// Copies the units and items of a player to one of the two boards.
void AddPlayerToShareCode(const CMsgPublicPlayerState* pPlayerState, DACShareCode_t* pShareCode, int32_t nBoard); // src: client.dll:0x6c90b0
