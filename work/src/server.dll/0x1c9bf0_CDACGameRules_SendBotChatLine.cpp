// src: disasm (server.dll:0x1c9bf0..0x1c9d1f, 303 B, 3 CHAININFO chunks);
//      str "GoodRNG", "BadRNG" (callers at server.dll:0x2e0fa5, 0x2e0fc2);
//      imp (vstdlib.dll!RandomInt);
//      callees server.dll:0x18f110 (GetDACChatWheel), server.dll:0x1c9600 (SendChatWheelLine);
//      guess - CDACGameRules::SendBotChatLine.

#include <stddef.h>
#include <stdint.h>

#include "source2/client_dac_chat_wheel.h"
#include "source2/server_dac_gamerules_w20.h"

extern "C" {
__declspec(dllimport) int32_t RandomInt(int32_t iLow, int32_t iHigh);
}

class CDACServerChatWheel : public CDACChatWheel {
public:
    CUtlMap<uint32_t, ChatWheelLine_t*, int, CDefLess<uint32_t>> m_mapDuosLines; // +0x50
    CUtlMap<const char*, CUtlVector<uint32_t>, int> m_mapBotCategoryLines;       // +0x80

    uint32_t GetRandomBotLineForCategory(const char* pszCategory) const
    {
        const char* pszKey = pszCategory;
        if (!pszCategory)
            return 0;
        int nIdx = m_mapBotCategoryLines.FindKey(pszKey);
        if (nIdx == m_mapBotCategoryLines.InvalidIndex())
            return 0;
        const CUtlVector<uint32_t>& vecLines = m_mapBotCategoryLines.Element(nIdx);
        return vecLines[RandomInt(0, vecLines.Count() - 1)];
    }
};
static_assert(offsetof(CDACServerChatWheel, m_mapBotCategoryLines) == 0x80,
              "CDACServerChatWheel::m_mapBotCategoryLines");

CDACServerChatWheel* GetDACServerChatWheel(); // src: server.dll:0x18f110 (guess)

class CDACGameRulesBotChat : public CDACGameRules {
public:
    void SendChatWheelLine(PlayerSlot_t slot, uint32_t unLineID, const char* pszParam,
                           uint32_t unUnitID, uint32_t unItemID,
                           float flParam0, float flParam1, bool bFlag); // src: server.dll:0x1c9600 (guess)
    void SendBotChatLine(PlayerSlot_t slot, const char* pszCategory);
};

void CDACGameRulesBotChat::SendBotChatLine(PlayerSlot_t slot, const char* pszCategory)
{
    uint32_t unLineID = GetDACServerChatWheel()->GetRandomBotLineForCategory(pszCategory);
    if (unLineID != 0) {
        SendChatWheelLine(slot, unLineID, "", 0, 0, 0.0f, 0.0f, false);
    }
}
