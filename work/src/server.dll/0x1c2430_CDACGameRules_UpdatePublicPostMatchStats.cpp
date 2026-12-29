// src: disasm (server.dll:0x1c2430..0x1c263f, 528 B, 3 CHAININFO chunks);
//      proto CMsgPublicPostMatchStats (dac_gamemessages.pb.h, at CDACGameRules+0x418);
//      CDACGameRules::m_pGameMode (+0xb58, vtable slot 28 / +0xe0),
//      CDACPlayerState (m_unPlayerSlot, m_pHealth, m_pWinsLosses, m_pLevel, m_nGold, m_nFinalPlace);
//      callees: GetGameMsgMgr (0x2a88d0), MessageLite::SerializeToString (0xa89000), CGameMsgMgr::SendRawMessageToPlayer (0x2ab540);
//      guess - CDACGameRules::UpdatePublicPostMatchStats.

#define SOURCE2_NO_GLOBAL_DELETE

#include <stddef.h>
#include <stdint.h>
#include <string>

#include "dac_gamemessages.pb.h"
#include "source2/server_dac_gamerules_w20.h"

class CGameMsgMgr {
public:
    void SendRawMessageToPlayer(int32_t eMsgType, uint32_t unPlayerSlot,
                                const void* pData, size_t nSize, bool bReliable); // src: server.dll:0x2ab540 (guess)

    template <typename TMsg>
    void SendMessageToPlayer(int32_t eMsgType, uint32_t unPlayerSlot,
                             const TMsg& msg, bool bReliable)
    {
        std::string strSerialized;
        msg.SerializeToString(&strSerialized);
        SendRawMessageToPlayer(eMsgType, unPlayerSlot, strSerialized.data(), strSerialized.size(), bReliable);
    }
};
CGameMsgMgr* GetGameMsgMgr(); // src: server.dll:0x2a88d0 (guess)

static CMsgPublicPostMatchStats& PostMatchStats(uint8_t* pStorage)
{
    return *reinterpret_cast<CMsgPublicPostMatchStats*>(pStorage);
}

static CMsgPublicPostMatchStats_PlayerInfo* FindPostMatchPlayer(
    uint8_t* pStorage, PlayerSlot_t unSlot)
{
    for (int i = 0; i < PostMatchStats(pStorage).players_size(); ++i) {
        if (PostMatchStats(pStorage).players(i).player_slot() == unSlot.m_Data) {
            return PostMatchStats(pStorage).mutable_players(i);
        }
    }
    return nullptr;
}

void CDACGameRules::UpdatePublicPostMatchStats(const CDACPlayerState* pPlayer)
{
    if (m_pGameMode->ShouldRecordPublicPostMatchStats()) {
        CMsgPublicPostMatchStats_PlayerInfo* pPlayerInfo =
            FindPostMatchPlayer(m_OpaquePublicPostMatchStats, pPlayer->m_unPlayerSlot);
        if (pPlayerInfo && pPlayerInfo->rounds_size() > 0) {
            CMsgPublicPostMatchStats_PlayerPerRoundInfo* pRound =
                pPlayerInfo->mutable_rounds(pPlayerInfo->rounds_size() - 1);
            pRound->set_gold(pPlayer->m_nGold);
            pRound->set_level(pPlayer->m_pLevel->m_nLevel);
            pRound->set_health(pPlayer->m_pHealth->m_nHealth);
            pRound->set_wins(
                pPlayer->m_pWinsLosses->m_nWins +
                (pPlayer->m_pWinsLosses->m_eQueuedChange == CDACPlayerWinsLosses::k_EQueuedChange_Win ? 1 : 0));
            pRound->set_losses(
                pPlayer->m_pWinsLosses->m_nLosses +
                (pPlayer->m_pWinsLosses->m_eQueuedChange == CDACPlayerWinsLosses::k_EQueuedChange_Loss ? 1 : 0));
        }
    }

    if (pPlayer->HasSignedOut()) {
        uint32_t unSlot = pPlayer->m_unPlayerSlot.m_Data;
        for (int i = 0; i < PostMatchStats(m_OpaquePublicPostMatchStats).players_size(); ++i) {
            if (PostMatchStats(m_OpaquePublicPostMatchStats).players(i).player_slot() == unSlot) {
                PostMatchStats(m_OpaquePublicPostMatchStats).mutable_players(i)->set_final_position(pPlayer->m_nFinalPlace);
                break;
            }
        }
        GetGameMsgMgr()->SendMessageToPlayer(7, pPlayer->m_unPlayerSlot.m_Data, PostMatchStats(m_OpaquePublicPostMatchStats), false);
    }
}
