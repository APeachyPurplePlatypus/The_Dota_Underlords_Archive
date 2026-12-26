// Writes the two kinds of shop offers of a player to KV3
// src: str "m_nGoldCost", "m_nScore", "m_vecKeywords", "m_vecUnits"; the member types are those of server_gamemodes.h

#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_save_dac.h"

// The keywords are written by name, in the source with the protobuf enum: server.dll:0xc0a30
template <> void KV3Save_Member(CKV3TransferSaveContext* pContext, const CKV3MemberName& name, const CUtlVectorFixed<EUnitKeyword, 4>& vecKeywords);

inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const CDACTurboShopOfferingState& offering) {
    const CDACTurboShopOfferingState* pOffering = &offering;
    KV3Save_Class(pContext, pOffering, pValue);
}

// server.dll:0xb9d80 (485 B)
void CDACShopUnitState::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa380d4ae, "m_nUnitID"));
    KV3Save_Value(pContext, pMember, m_pUnitDef);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x0bf1e060, "m_nGoldCost"));
    KV3Save_Value(pContext, pMember, m_nGoldCost);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x77662bd7, "m_nScore"));
    KV3Save_Value(pContext, pMember, m_nScore);
    KV3Save_Member(pContext, CKV3MemberName(0x94b973ec, "m_vecKeywords"), m_vecKeywords);
}

inline void CDACTurboShopOfferingState::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KV3Save_Member(pContext, CKV3MemberName(0x94b973ec, "m_vecKeywords"), m_vecKeywords);
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x3075eddc, "m_vecUnits"));
    KV3Save_Value(pContext, pMember, m_vecUnits);
}

// server.dll:0xc10d0 (521 B)
template void KV3Save_Member<CUtlVectorFixed<CDACTurboShopOfferingState, 3> >(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlVectorFixed<CDACTurboShopOfferingState, 3>&);
