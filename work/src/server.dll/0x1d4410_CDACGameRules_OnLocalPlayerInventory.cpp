// src: disasm (server.dll:0x1d4410..0x1d460c, 508 B, 6 CHAININFO chunks);
//      protobuf CMsgClientToServerLocalPlayerInventory (player_loadout RepeatedPtrField);
//      guess - CDACGameRules::OnLocalPlayerInventory.

#include <stdint.h>

#include "source2/server_dac_gamerules_w20.h"
#include "dac_gamemessages.pb.h"

template <>
inline DACPlayerLoadoutItem_t* Construct(DACPlayerLoadoutItem_t* pMemory)
{
    pMemory->m_unSubSlot = 0;
    pMemory->m_unDefIndex = 0;
    pMemory->m_unSlot = 0;
    return pMemory;
}

class CDACGameRulesLocalInventory : public CDACGameRules {
public:
    void OnLocalPlayerInventory(uint32_t unAccountID, const CMsgClientToServerLocalPlayerInventory& msg);
};

void CDACGameRulesLocalInventory::OnLocalPlayerInventory(uint32_t unAccountID,
                                                         const CMsgClientToServerLocalPlayerInventory& msg)
{
    if (!m_bIsTestMode)
        return;

    CDACPlayerState* pPlayer = nullptr;
    for (CDACPlayerState* pCandidate : m_vecPlayerStates) {
        if (pCandidate->m_unAccountID == unAccountID) {
            ++pCandidate->m_nChangeNumber;
            pPlayer = pCandidate;
            break;
        }
    }
    if (!pPlayer)
        return;

    pPlayer->m_vecPlayerLoadout.RemoveAll();
    for (const CMsgClientToServerLocalPlayerInventory_LoadoutItem& item : msg.player_loadout()) {
        int nIdx = pPlayer->m_vecPlayerLoadout.AddToTail();
        DACPlayerLoadoutItem_t& dst = pPlayer->m_vecPlayerLoadout[nIdx];
        dst.m_unSlot = item.slot();
        dst.m_unSubSlot = static_cast<uint16_t>(item.sub_slot());
        dst.m_unDefIndex = item.def_index();
    }
}
