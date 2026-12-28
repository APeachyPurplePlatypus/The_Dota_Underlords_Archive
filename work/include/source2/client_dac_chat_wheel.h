#pragma once
// The prepared chat messages of the chat wheel, loaded from a script file.
// src: str "scripts/chat_wheel_lines.json", "chat_cooldown_s", "chat_cooldown_taunt_s", "chat_lines" (client.dll:0x63fa80);
//      function-local static 0x1198980 (accessor 0x63f920). guess: every type and member name.
#include <stddef.h>
#include <stdint.h>

#include "tier1/utlmap.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

struct KeyValues3;

// src: server.dll:0x18ee90 / client.dll:0x63f620 (0x48 B, KV3 keys "loc_token", "wheel_loc_token",
//      "dev_operation", "underlord", "phase", "slot", "priority", "item_def", "board_spray_slot")
struct ChatWheelLine_t {
    ChatWheelLine_t()
        : m_nSlot(0), m_nPriority(0), m_nItemDef(0), m_bUnk38(false) {}

    bool LoadFromKV3(const KeyValues3* pKV, CUtlString* pError); // src: server.dll:0x18ee90, client.dll:0x63f620

    int32_t m_nSlot;              // +0x00 "slot" (0..12)
    uint32_t m_nPriority;         // +0x04 "priority"
    uint32_t m_nLineID;           // +0x08 message ID from KV3 key
    uint32_t m_nItemDef;          // +0x0c "item_def"
    CUtlString m_sWheelLocToken;  // +0x10 "wheel_loc_token"
    CUtlString m_sText;           // +0x18 "loc_token"
    CUtlString m_sUnderlord;      // +0x20 "underlord"
    CUtlString m_sPhase;          // +0x28 "phase"
    CUtlString m_sDevOperation;   // +0x30 "dev_operation"
    bool m_bUnk38;                // +0x38 guess: zero-initialized by ctor (server.dll:0x18f4c9)
    int32_t m_ePhase;             // +0x3c 2 when m_sPhase == "combat", else 0
    uint32_t m_nBoardSpraySlot;   // +0x40 "board_spray_slot"
};
static_assert(offsetof(ChatWheelLine_t, m_sText) == 0x18, "ChatWheelLine_t::m_sText");
static_assert(sizeof(ChatWheelLine_t) == 0x48, "ChatWheelLine_t size");

class CDACChatWheel {
public:
    bool Load(); // src: server.dll:0x18f270, client.dll:0x63fa80

    const ChatWheelLine_t* FindLine(uint32_t nLineID) const {
        int i = m_mapLines.Find(nLineID);
        return i != m_mapLines.InvalidIndex() ? m_mapLines[i] : nullptr;
    }

    float m_flChatCooldown;  // +0x00 "chat_cooldown_s"
    float m_flTauntCooldown; // +0x04 "chat_cooldown_taunt_s"
    CUtlVector<ChatWheelLine_t*> m_vecLines; // +0x08
    CUtlMap<uint32_t, ChatWheelLine_t*, int, CDefLess<uint32_t>> m_mapLines; // +0x20
};
static_assert(offsetof(CDACChatWheel, m_mapLines) == 0x20, "CDACChatWheel::m_mapLines");

CDACChatWheel* GetDACChatWheel(); // src: client.dll:0x63f920
