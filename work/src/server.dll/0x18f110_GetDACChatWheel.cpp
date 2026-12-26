// src: str "scripts/chat_wheel_lines.json", "chat_cooldown_s", "chat_cooldown_taunt_s" (0x18f284)
//      src: guess - GetDACChatWheel() Meyer's singleton (server.dll:0x18f110, 338 B; client.dll:0x63f920)
#include <stdint.h>
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlvector.h"

bool CaselessStringLessThan(const char* const& lhs, const char* const& rhs);

struct ChatWheelLine_t;

class CDACChatWheel {
public:
    CDACChatWheel()
        : m_flChatCooldown(1.0f),
          m_flTauntCooldown(15.0f),
          m_mapByName(CaselessStringLessThan) {}

    float m_flChatCooldown;
    float m_flTauntCooldown;
    CUtlVector<ChatWheelLine_t*> m_vecLines;
    CUtlMap<uint32_t, ChatWheelLine_t*, int, CDefLess<uint32_t> > m_mapLines;
    CUtlMap<uint32_t, ChatWheelLine_t*, int, CDefLess<uint32_t> > m_mapByItemDef;
    CUtlMap<const char*, ChatWheelLine_t*, int, bool (*)(const char* const&, const char* const&)> m_mapByName;
};

CDACChatWheel* GetDACChatWheel() {
    static CDACChatWheel s_ChatWheel;
    return &s_ChatWheel;
}
