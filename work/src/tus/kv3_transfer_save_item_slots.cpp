// Writes the item slots of a player to KV3
// src: str "m_vecItemSlots", "m_unItemID", "m_nAssignedUnitEntIndex"

#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_save_dac.h"

inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const ConstDACItemDefPtrAlias& pItemDef) {
    int64_t nItemID = static_cast<uint32_t>(pItemDef ? pItemDef->m_nID : 0);
    KV3Save_SetInt64(pValue, nItemID);
}

inline void DACItemSlot::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x3130b45c, "m_unItemID"));
    KV3Save_Value(pContext, pMember, m_pItemDef);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x4d50a3b8, "m_nAssignedUnitEntIndex"));
    KV3Save_Value(pContext, pMember, m_nAssignedUnitEntIndex);
}

// server.dll:0xc6290 (483 B)
template void KV3Save_Class<const DACItemSlot>(CKV3TransferSaveContext*, const DACItemSlot* const&, KeyValues3*);
