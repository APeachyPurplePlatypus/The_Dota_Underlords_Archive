// The KV3 loaders of the small DAC value types: single members and vectors
// src: schema type and field names; server.dll:0xba3c0, 0xc07b0, 0xc3280..0xc4d80, 0xc7050, 0xc7340

#include "source2/kv3_transfer_load.h"
#include "source2/dac_item_choice_reward.h"
#include "source2/dac_player_slot.h"
#include "source2/dac_shareddefs.h"
#include "source2/econ_item_definition_index.h"

template <> struct CKV3TransferValHelper<PlayerSlot_t, void> {
    static void LoadValue(CKV3TransferLoadContext* pContext, PlayerSlot_t& out, const KeyValues3* pValue) { out.m_Data = KV3_GetNumber<uint8_t>(pValue); }
};
template <> struct CKV3TransferValHelper<item_definition_index_t, void> {
    static void LoadValue(CKV3TransferLoadContext* pContext, item_definition_index_t& out, const KeyValues3* pValue) { out.m_nValue = KV3_GetNumber<uint32_t>(pValue); }
};
template <> struct CKV3TransferValHelper<DACAbilityID_t, void> {
    static void LoadValue(CKV3TransferLoadContext* pContext, DACAbilityID_t& out, const KeyValues3* pValue) { out.m_Value = KV3_GetNumber<uint32_t>(pValue); }
};
template <> struct CKV3TransferValHelper<DACItemChoiceReward_Choice, void> : KV3LoadStructHelper<DACItemChoiceReward_Choice> {};
template <> struct CKV3TransferValHelper<DACItemSlot, void> : KV3LoadStructHelper<DACItemSlot> {};

void DACItemChoiceReward_Choice::KV3TransferLoad(CKV3TransferLoadContext* pContext) {
    int nBucket = 0;
    KV3Load_Member(pContext, CKV3MemberName(0x3130b45c, "m_unItemID"), m_unItemID, &nBucket);
    KV3Load_Member(pContext, CKV3MemberName(0x6c670728, "m_bAvailable"), m_bAvailable, &nBucket);
}

template void KV3Load_Member<uint8_t>(CKV3TransferLoadContext*, const CKV3MemberName&, uint8_t&, int*);
template void KV3Load_Member<int>(CKV3TransferLoadContext*, const CKV3MemberName&, int&, int*);
template void KV3Load_Member<uint32_t>(CKV3TransferLoadContext*, const CKV3MemberName&, uint32_t&, int*);

template int CUtlVector<DACItemChoiceReward_Choice>::InsertMultipleBefore(int, int);
template int CUtlVector<PlayerSlot_t>::InsertMultipleBefore(int, int);
template int CUtlVector<DACItemSlot>::InsertMultipleBefore(int, int);
template int CUtlVector<item_definition_index_t>::InsertMultipleBefore(int, int);

template void KV3Load_Vector<DACItemChoiceReward_Choice>(CKV3TransferLoadContext*, const KeyValues3*, CUtlVector<DACItemChoiceReward_Choice>&, KV3LoadHelperBase<DACItemChoiceReward_Choice>::Type*);
template void KV3Load_Vector<PlayerSlot_t>(CKV3TransferLoadContext*, const KeyValues3*, CUtlVector<PlayerSlot_t>&, KV3LoadHelperBase<PlayerSlot_t>::Type*);
template void KV3Load_Vector<DACItemSlot>(CKV3TransferLoadContext*, const KeyValues3*, CUtlVector<DACItemSlot>&, KV3LoadHelperBase<DACItemSlot>::Type*);
// client.dll:0x129160 is the same function; its caller 0x128f40 is not identified: type by RTTI of the growth function it calls (0xc0440)
template void KV3Load_Vector<item_definition_index_t>(CKV3TransferLoadContext*, const KeyValues3*, CUtlVector<item_definition_index_t>&, KV3LoadHelperBase<item_definition_index_t>::Type*);
