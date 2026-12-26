// Writes one win and loss record to KV3
// src: schema DACWinLossRecord; str "m_nWins", "m_nLosses", "m_nDraws"; server.dll:0xba8d0 (432 B). Its caller, the saver of the map of
// records (0xc4600, kv3_transfer_save_player_types.cpp), calls it out of line, so it is in a source of its own.

#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_save.h"

void DACWinLossRecord::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x4029e262, "m_nWins"));
    KV3Save_Value(pContext, pMember, m_nWins);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xdeb78a16, "m_nLosses"));
    KV3Save_Value(pContext, pMember, m_nLosses);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xe4f13d75, "m_nDraws"));
    KV3Save_Value(pContext, pMember, m_nDraws);
}
