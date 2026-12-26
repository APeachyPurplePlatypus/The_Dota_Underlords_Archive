// src: RTTI (CGameMsg_k_EMsgPlayerLoadPuzzleLeaderboardCommand, server.dll:0x1d3d90..0x1d3f38, 424 B, 4 CHAININFO chunks);
//      guess - HandleMessage method name, DecodeShareCode / ApplyShareCode names.

#include <stdint.h>
#include <string>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/dac_share_code.h"
#include "source2/server_dac_gamerules_w20.h"
#include "dac_gamemessages.pb.h"

bool DecodeShareCode(DACShareCode_t* pOut, const std::string& strShareCode);                              // src: server.dll:0x322c00
void ApplyShareCode(CDACPlayerState* pPlayer, CDACPlayerState* pOpponent, const DACShareCode_t* pCode);  // src: server.dll:0x324080

class CGameMsg_k_EMsgPlayerLoadPuzzleLeaderboardCommand {
public:
    virtual ~CGameMsg_k_EMsgPlayerLoadPuzzleLeaderboardCommand() = default;
    virtual void HandleMessage(uint32_t unAccountID, const CMsgClientToServerPuzzleLeaderboardCommand& msg); // src: server.dll:0x1d3d90
};

void CGameMsg_k_EMsgPlayerLoadPuzzleLeaderboardCommand::HandleMessage(
    uint32_t unAccountID, const CMsgClientToServerPuzzleLeaderboardCommand& msg)
{
    uint32_t unLeaderboard = msg.leaderboard();
    CDACGameMode* pGameMode = g_pDACGameRules->m_pGameMode;
    if (!pGameMode || pGameMode->GetGameMode() != 6)
        return;

    CDACPlayerState* pPlayer = nullptr;
    for (CDACPlayerState* pCandidate : g_pDACGameRules->m_vecPlayerStates) {
        if (pCandidate->m_unAccountID == unAccountID) {
            ++pCandidate->m_nChangeNumber;
            pPlayer = pCandidate;
            break;
        }
    }
    if (!pPlayer)
        return;

    CUtlString strShareCode;
    switch (unLeaderboard) {
    case 1:
        strShareCode = pPlayer->m_strScenario1;
        break;
    case 2:
        strShareCode = pPlayer->m_strScenario0;
        break;
    case 3:
        strShareCode = pPlayer->m_strScenario2;
        break;
    case 4:
        strShareCode = pPlayer->m_strScenario3;
        break;
    default:
        break;
    }

    DACShareCode_t shareCode;
    if (DecodeShareCode(&shareCode, std::string(strShareCode.Get()))) {
        ApplyShareCode(pPlayer, nullptr, &shareCode);
    }
}
