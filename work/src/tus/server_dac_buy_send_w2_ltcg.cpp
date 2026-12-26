// src: guess - CDACGameRules::BuyAndSendUnit (server.dll:0x1c66f0, 577 B);
//      called by client command handler (0x1cab11) and CDAC_PB_Bot2 (0x2e42d2).
//      Finds a free board position starting from (3, 2) via CollectUnitPositions (0x328e50),
//      buys the shop unit via CDACGameRules::BuyUnit (0x1c4660), and sends it to the Duos
//      partner via CDAC_GM_Duos::SendUnitToPartner (0x1dbc70).
//      LTCG group with CDACPlayerState::CollectUnitPositions (0x328e50) and authentic
//      sibling caller CDACPlayerState::AddUnitToBench (0x329c10) so /GL proves
//      DACUnitPositions_t does not escape while keeping CollectUnitPositions out-of-line.
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../server.dll/0x328e50_CDACPlayerState_CollectUnitPositions.cpp"

enum ESendDestination : int {
    ESendDestination_Duos_Partner = 0, // src: work/protos/dac_gamemessages.proto
};

class CDAC_GM_DuosSend : public CDAC_GM_Duos {
public:
    void SendUnitToPartner(CDACPlayerState* pPlayer, CDACUnitState* pUnit); // src: guess - server.dll:0x1dbc70
};

static inline bool IsBoardPositionOccupied(const DACUnitPositions_t& unitPositions, const DACBoardPosition_t& pos)
{
    for (const DACBoardPosition_t& existing : unitPositions.m_vecPositions) {
        if (existing.x == pos.x && existing.y == pos.y)
            return true;
    }
    return false;
}

static inline DACBoardPosition_t FindFreeBoardPosition(const DACUnitPositions_t& unitPositions)
{
    DACBoardPosition_t pos(3, 2);
    while (true) {
        if (pos.x >= 8) {
            pos.y++;
            pos.x = 0;
            if (pos.y >= 4)
                pos.y = 0;
        }
        if (!IsBoardPositionOccupied(unitPositions, pos))
            return pos;
        pos.x++;
        if (pos.x == 3 && pos.y == 2)
            return DACBoardPosition_t(7, 7);
    }
}

class CDACGameRulesBuySend : public CDACGameRules {
public:
    // src: guess - server.dll:0x1c4660 (returns the bought CDACUnitState*, or nullptr)
    CDACUnitState* BuyUnitFromShop(PlayerSlot_t slot, int nShopIndex, uint32_t unShopGenerationID, DACBoardPosition_t position);

    // src: guess - inlined in 0x1c66f0 (0x1c6803..0x1c68d5)
    void SendUnit(PlayerSlot_t slot, int nEntIndex, ESendDestination eDestination)
    {
        CDACPlayerState* pPlayer = GetPlayerStateForModify(slot);
        if (!pPlayer)
            return;

        CDACUnitState* pUnit = pPlayer->FindUnitByEntIndex(nEntIndex);
        if (!pUnit || !pUnit->m_bCanMoveToBench || pUnit->m_bIsPlaceableItem || pUnit->m_pUnitDef->m_bIsUnderlord)
            return;

        if (eDestination == ESendDestination_Duos_Partner) {
            if (g_pDACGameRules->m_pGameMode->GetGameMode() == 3) {
                static_cast<CDAC_GM_DuosSend*>(g_pDACGameRules->m_pGameMode)->SendUnitToPartner(pPlayer, pUnit);
            }
        }
    }

    // src: guess - server.dll:0x1c66f0 (577 B)
    void BuyAndSendUnit(PlayerSlot_t slot, int nShopIndex, uint32_t unShopGenerationID, ESendDestination eDestination);
};

// Anchor caller of CDACPlayerState::CollectUnitPositions (0x328e50) from server.dll
// so /GL keeps CollectUnitPositions out-of-line while retaining non-escape analysis.
CDACUnitState* CDACPlayerState::AddUnitToBench(int nUnitID, int nRank)
{
    DACUnitPositions_t positions;
    CollectUnitPositions(&positions);
    bool bOccupied[8] = {};
    for (const DACBoardPosition_t& pos : positions.m_vecPositions) {
        if (pos.y == -1)
            bOccupied[pos.x] = true;
    }
    int nSlot = -1;
    for (int i = 0; i < 8; i++) {
        if (!bOccupied[i]) {
            nSlot = i;
            break;
        }
    }
    if (nSlot == -1)
        return nullptr;
    return AddUnit(nUnitID, nRank, DACBoardPosition_t(nSlot, -1));
}

void CDACGameRulesBuySend::BuyAndSendUnit(PlayerSlot_t slot, int nShopIndex, uint32_t unShopGenerationID, ESendDestination eDestination)
{
    CDACPlayerState* pPlayer = GetPlayerStateForModify(slot);
    DACUnitPositions_t unitPositions;
    pPlayer->CollectUnitPositions(&unitPositions);

    DACBoardPosition_t pos = FindFreeBoardPosition(unitPositions);

    CDACUnitState* pUnit = BuyUnitFromShop(slot, nShopIndex, unShopGenerationID, pos);
    if (pUnit) {
        SendUnit(slot, pUnit->m_nEntIndex, eDestination);
    }
}
