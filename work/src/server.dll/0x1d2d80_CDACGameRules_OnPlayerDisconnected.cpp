// src: disasm (server.dll:0x1d2d80..0x1d2ece, 334 B, 3 CHAININFO chunks);
//      CDACPlayerState::m_fDisconnectedTime (+0x360), m_eConnectionStatus (+0x338), m_pHealth (+0x38);
//      callee server.dll:0x1aaaa0;
//      guess - CDACGameRules::OnPlayerDisconnected.

#include <stdint.h>

#include "source2/server_dac_gamerules_w20.h"
#include "source2/tier1/utlmap.h"

struct CDACAccountSlotMapBlock {
    uint64_t m_nReserved0;
    uint64_t m_nReserved1;
    CUtlMap<uint32_t, PlayerSlot_t, int, CDefLess<uint32_t>> m_mapAccountIDToPlayerSlot;
};

class CDACGameRulesDisconnect : public CDACGameRules {
public:
    void OnSpectatorDisconnected(uint32_t unAccountID); // src: server.dll:0x1aaaa0 (guess)
    PlayerSlot_t GetPlayerSlotForAccountID(uint32_t unAccountID) const
    {
        for (CDACPlayerState* pPlayer : m_vecPlayerStates) {
            if (pPlayer->m_unAccountID == unAccountID)
                return pPlayer->m_unPlayerSlot;
        }

        const auto& mapSlots =
            reinterpret_cast<const CDACAccountSlotMapBlock*>(m_OpaqueRuleState260)->m_mapAccountIDToPlayerSlot;
        int nIdx = mapSlots.Find(unAccountID);
        return (nIdx != mapSlots.InvalidIndex()) ? mapSlots.Element(nIdx) : PlayerSlot_t{ 0 };
    }
    bool OnPlayerDisconnected(uint32_t unAccountID);
};

bool CDACGameRulesDisconnect::OnPlayerDisconnected(uint32_t unAccountID)
{
    PlayerSlot_t slot = GetPlayerSlotForAccountID(unAccountID);
    if (slot.m_Data != 0) {
        CDACPlayerState* pPlayer = GetPlayerStateForModify(slot);
        if (pPlayer) {
            CGlobalVarsBase* pGlobals = gpGlobals;
            float flCurTime = !pGlobals ? 0.0f : pGlobals->GetCurTime();
            if (pPlayer->m_eConnectionStatus != 2) {
                pPlayer->m_fDisconnectedTime = flCurTime;
                pPlayer->m_eConnectionStatus = 2;
            }

            if (m_eGameState == 2)
                return false;

            if (pPlayer->m_pHealth->m_nHealth > 0)
                return true;
            return false;
        }
        OnSpectatorDisconnected(unAccountID);
    }
    return false;
}
