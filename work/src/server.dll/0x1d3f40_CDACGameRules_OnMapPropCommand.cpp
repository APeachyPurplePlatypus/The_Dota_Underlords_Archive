// src: disasm (server.dll:0x1d3f40..0x1d40ae, 366 B, 9 CHAININFO chunks);
//      protobuf CMsgPlayerMapPropCommand (player_slot +0x1c, prop_idx +0x20);
//      guess - CDACGameRules::OnMapPropCommand, FindPropStateIndex.

#include <stdint.h>

#include "source2/server_dac_gamerules_w20.h"
#include "dac_gamemessages.pb.h"

template <>
inline DACMapPropState_t* Construct(DACMapPropState_t* pMemory)
{
    pMemory->m_unPropIdx = 0;
    pMemory->m_unNumClicks = 0;
    return pMemory;
}

static int FindPropStateIndex(const CUtlVector<DACMapPropState_t>& vecPropState, uint32_t unPropIdx)
{
    for (int i = 0; i < vecPropState.Count(); ++i) {
        if (vecPropState[i].m_unPropIdx == unPropIdx)
            return i;
    }
    return -1;
}

class CDACGameRulesMapProp : public CDACGameRules {
public:
    void OnMapPropCommand(uint32_t unAccountID, const CMsgPlayerMapPropCommand& msg);
};

void CDACGameRulesMapProp::OnMapPropCommand(uint32_t unAccountID, const CMsgPlayerMapPropCommand& msg)
{
    PlayerSlot_t slot;
    slot.m_Data = static_cast<uint8_t>(msg.player_slot());
    CDACPlayerState* pPlayer = GetPlayerStateForModify(slot);
    if (!pPlayer)
        return;

    int nIdx = FindPropStateIndex(pPlayer->m_vecPropState, msg.prop_idx());
    DACMapPropState_t* pState =
        (nIdx != -1) ? &pPlayer->m_vecPropState[nIdx] : pPlayer->m_vecPropState.AddToTailGetPtr();
    pState->m_unPropIdx = msg.prop_idx();
    ++pState->m_unNumClicks;
}
