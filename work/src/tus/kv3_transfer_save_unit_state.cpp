// Writes a unit state to KV3, the counterpart of CDACUnitState::KV3TransferLoad (server.dll:0xb92d0)
// src: the member names are key strings of the function and schema names

#include "source2/kv3_transfer_save_dac.h"
#include "source2/dac_unit_state.h"

template <> struct KV3SaveClassMode<const DACBoardPosition_t> { enum { Value = KV3_SAVE_VALUE }; };

inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const DACBoardPosition_t& position) {
    const DACBoardPosition_t* pPosition = &position;
    KV3Save_Class(pContext, pPosition, pValue);
}

inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, CDACUnitState* const& pUnitState) {
    KV3Save_Class(pContext, pUnitState, pValue);
}

inline void DACBoardPosition_t::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    int position[2] = { x, y };
    KV3_WriteInts(reinterpret_cast<KeyValues3*>(pContext->m_pRoot), 2, position);
}

// server.dll:0xb87e0 (2798 B)
void CDACUnitState::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xbee03a40, "m_nEntIndex"));
    KV3Save_Value(pContext, pMember, m_nEntIndex);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa9be60a1, "m_Position"));
    KV3Save_Value(pContext, pMember, m_Position);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x795305d3, "m_nRank"));
    KV3Save_Value(pContext, pMember, m_nRank);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x9f78dfc5, "m_flHealth"));
    KV3Save_Value(pContext, pMember, m_flHealth);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x582be8ae, "m_flMana"));
    KV3Save_Value(pContext, pMember, m_flMana);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x9da9d425, "m_nUnitsConsumed"));
    KV3Save_Value(pContext, pMember, m_nUnitsConsumed);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x0fdad4c6, "m_nGoldConsumed"));
    KV3Save_Value(pContext, pMember, m_nGoldConsumed);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xb83e6405, "m_flKills"));
    KV3Save_Value(pContext, pMember, m_flKills);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x99d04707, "m_unKillStreak"));
    KV3Save_Value(pContext, pMember, m_unKillStreak);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x06fb68fa, "m_unDuelBonusDamage"));
    KV3Save_Value(pContext, pMember, m_unDuelBonusDamage);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x64cabae3, "m_nUnitCapCost"));
    KV3Save_Value(pContext, pMember, m_nUnitCapCost);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x4cb297f9, "m_bIsPlaceableItem"));
    KV3Save_Value(pContext, pMember, m_bIsPlaceableItem);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x23074901, "m_bBotIgnore"));
    KV3Save_Value(pContext, pMember, m_bBotIgnore);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xe4bd3440, "m_bCanMoveToBench"));
    KV3Save_Value(pContext, pMember, m_bCanMoveToBench);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x52e35df2, "m_bCanBeSold"));
    KV3Save_Value(pContext, pMember, m_bCanBeSold);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa9bf32f1, "m_flScoreForAutoPosition"));
    KV3Save_Value(pContext, pMember, m_flScoreForAutoPosition);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x127466ad, "m_bRecommendedForPlacement"));
    KV3Save_Value(pContext, pMember, m_bRecommendedForPlacement);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x1b2c4657, "m_flTimePlaced"));
    KV3Save_Value(pContext, pMember, m_flTimePlaced);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa380d4ae, "m_nUnitID"));
    KV3Save_Value(pContext, pMember, m_pUnitDef);
}

// server.dll:0xc0f60 (364 B)
template void KV3Save_Member<CUtlVector<CDACUnitState*> >(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlVector<CDACUnitState*>&);
