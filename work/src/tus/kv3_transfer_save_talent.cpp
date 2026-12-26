// Writes the talent of a player to KV3
// src: str "m_nPlayerSlot", "m_nTeam", "m_bForceActive", "m_uItemDef"

#include "source2/server_dac_talent.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_save_dac.h"

// server.dll:0xbf7c0 (563 B)
void CDAC_Talent::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xc50a29bf, "m_nPlayerSlot"));
    KV3Save_Value(pContext, pMember, m_nPlayerSlot);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x6b92bbf1, "m_nTeam"));
    KV3Save_Value(pContext, pMember, m_nTeam);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x03cdded1, "m_bForceActive"));
    KV3Save_Value(pContext, pMember, m_bForceActive);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xac4839eb, "m_uItemDef"));
    KV3Save_Value(pContext, pMember, m_uItemDef);
}
