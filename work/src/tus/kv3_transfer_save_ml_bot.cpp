// Writes a machine learning bot to KV3
// src: str "m_unPlayerSlot", "m_unUnderlord", "m_strPersonaName", "m_bPreviousVersion"

#include "source2/kv3_transfer_save.h"
#include "source2/server_dac_ml_bot.h"

inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const CUtlStringKV3& str) { pValue->SetString(str.Get()); }

// server.dll:0x2a25e0 (557 B)
void CDAC_ML_Bot::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x0865eaa4, "m_unPlayerSlot"));
    KV3Save_Value(pContext, pMember, m_unPlayerSlot);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa0dba153, "m_unUnderlord"));
    KV3Save_Value(pContext, pMember, m_unUnderlord);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x4bd19b05, "m_strPersonaName"));
    KV3Save_Value(pContext, pMember, m_strPersonaName);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xf5d90204, "m_bPreviousVersion"));
    KV3Save_Value(pContext, pMember, m_bPreviousVersion);
}
