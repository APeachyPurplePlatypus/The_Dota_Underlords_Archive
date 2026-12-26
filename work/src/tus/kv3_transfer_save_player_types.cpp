// Writes the small classes of a player state to KV3
// src: str "m_vPos", "m_aAngle", "m_unUnderlordID", "m_unBuildID", "m_Underlord", "m_nBuildIndex", "m_nRewardID", "m_vecChoices", "m_unItemID"

#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_save_dac.h"

inline void DACBoardBuddyState::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x56e2d3d9, "m_vPos"));
    KV3Save_Value(pContext, pMember, m_vPos);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xbfbb4948, "m_aAngle"));
    KV3Save_Value(pContext, pMember, m_aAngle);
}
inline void CDACUnderlordPickerOfferingState::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xf38b55ca, "m_unUnderlordID"));
    KV3Save_Value(pContext, pMember, m_unUnderlordID);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xab46542d, "m_unBuildID"));
    KV3Save_Value(pContext, pMember, m_unBuildID);
}
inline void DACUnderdlordLoadout::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x614de424, "m_Underlord"));
    KV3Save_Value(pContext, pMember, m_Underlord);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x24043b19, "m_nBuildIndex"));
    KV3Save_Value(pContext, pMember, m_nBuildIndex);
}
inline void DACItemChoiceReward_Choice::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x3130b45c, "m_unItemID"));
    KV3Save_Value(pContext, pMember, m_unItemID);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x6c670728, "m_bAvailable"));
    KV3Save_Value(pContext, pMember, m_bAvailable);
}
inline void DACItemChoiceReward::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa26a407d, "m_nRewardID"));
    KV3Save_Value(pContext, pMember, m_nRewardID);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xed810069, "m_vecChoices"));
    KV3Save_Value(pContext, pMember, m_vecChoices);
}

// server.dll:0xc0d40 (537 B), 0xc66c0 (471 B), 0xc5680 (471 B), 0xc60b0 (471 B), 0xc6480 (563 B)
template void KV3Save_Member<DACBoardBuddyState>(CKV3TransferSaveContext*, const CKV3MemberName&, const DACBoardBuddyState&);
template void KV3Save_Class<const CDACUnderlordPickerOfferingState>(CKV3TransferSaveContext*, const CDACUnderlordPickerOfferingState* const&, KeyValues3*);
template void KV3Save_Class<const DACUnderdlordLoadout>(CKV3TransferSaveContext*, const DACUnderdlordLoadout* const&, KeyValues3*);
template void KV3Save_Class<const DACItemChoiceReward_Choice>(CKV3TransferSaveContext*, const DACItemChoiceReward_Choice* const&, KeyValues3*);
template void KV3Save_Class<const DACItemChoiceReward>(CKV3TransferSaveContext*, const DACItemChoiceReward* const&, KeyValues3*);

// server.dll:0xc4600 (429 B)
template void KV3Save_Map<PlayerSlot_t, DACWinLossRecord>(CKV3TransferSaveContext*, KeyValues3*, const CUtlHashMapLarge<PlayerSlot_t, DACWinLossRecord>&);
