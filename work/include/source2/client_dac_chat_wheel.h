#pragma once
// The prepared chat messages of the chat wheel, loaded from a script file.
// src: str "scripts/chat_wheel_lines.json", "chat_cooldown_s", "chat_cooldown_taunt_s", "chat_lines" (client.dll:0x63fa80);
//      function-local static 0x1198980 (accessor 0x63f920). guess: every type and member name.
#include <stddef.h>
#include <stdint.h>

#include "tier1/utlmap.h"
#include "tier1/utlstring.h"

struct ChatWheelLine_t {
    uint64_t m_aUnk0[3]; // +0x00 not read yet
    CUtlString m_sText;  // +0x18
};

class CDACChatWheel {
public:
    bool Load(); // src: client.dll:0x63fa80

    const ChatWheelLine_t* FindLine(uint32_t nLineID) const {
        int i = m_mapLines.Find(nLineID);
        return i != m_mapLines.InvalidIndex() ? m_mapLines[i] : nullptr;
    }

    float m_flChatCooldown;  // +0x00 "chat_cooldown_s"
    float m_flTauntCooldown; // +0x04 "chat_cooldown_taunt_s"
    int32_t m_nUnk8;         // +0x08 not read yet
    uint64_t m_ulUnk10;      // +0x10 not read yet
    uint64_t m_ulUnk18;      // +0x18 not read yet
    CUtlMap<uint32_t, ChatWheelLine_t*, int, CDefLess<uint32_t>> m_mapLines; // +0x20
};
static_assert(offsetof(CDACChatWheel, m_mapLines) == 0x20, "CDACChatWheel::m_mapLines");

CDACChatWheel* GetDACChatWheel(); // src: client.dll:0x63f920
