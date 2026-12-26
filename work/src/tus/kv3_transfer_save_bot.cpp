// Writes the state of a computer player to KV3
// src: the member names are key strings of the function and schema names

#include "source2/server_dac_pb_bot2.h"
#include "source2/kv3_transfer_save_dac.h"

template <> void KV3Save_Member(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlVector<DACBoardPosition_t>&); // server.dll:0x3751c0, kv3_transfer_save_board_positions.cpp
template <> void KV3Save_Member(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlVector<CDACUnitState*>&);     // server.dll:0xc0f60, kv3_transfer_save_unit_state.cpp
template <> void KV3Save_Member(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlVector<EUnitKeyword>&);       // server.dll:0x375350, kv3_transfer_save_keyword_list.cpp

inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, double flNumber) {
    KV3Save_ChangeType(pValue, KV3_TYPE_DOUBLE);
    pValue->m_flDouble = flNumber;
}
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const CUtlString& str) { pValue->SetString(str.Get()); }
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, CDACUnitState* const& pUnitState) { KV3Save_Class(pContext, pUnitState, pValue); }
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const CUtlVector<int>& vector) {
    KV3Save_CountVectorMemory(pContext, vector.Count() * sizeof(int));
    KV3_WriteInts(pValue, vector.Count(), vector.Base());
}
template <class T1, class T2> inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const CUtlPair<T1, T2>& pair) {
    pValue->SetArrayLength(2, 1);
    KeyValues3* pElement = pValue->GetArrayElementChecked(0);
    KV3Save_Value(pContext, pElement, pair.first);
    pElement = pValue->GetArrayElementChecked(1);
    KV3Save_Value(pContext, pElement, pair.second);
}
template <class T, size_t COUNT> inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const T (&elements)[COUNT]) {
    pValue->SetArrayLength(COUNT, 1);
    for (int i = 0; i < static_cast<int>(COUNT); i++) {
        KeyValues3* pElement = pValue->GetArrayElementChecked(i);
        KV3Save_Value(pContext, pElement, elements[i]);
    }
}

// server.dll:0x2eb920 (8409 B)
void CDAC_PB_Bot2::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x0865eaa4, "m_unPlayerSlot"));
    KV3Save_Value(pContext, pMember, m_unPlayerSlot);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x4bd19b05, "m_strPersonaName"));
    KV3Save_Value(pContext, pMember, m_strPersonaName);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xb2edf428, "m_bCanAdjustPersonality"));
    KV3Save_Value(pContext, pMember, m_bCanAdjustPersonality);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xc8f16a26, "m_bAllowBuySell"));
    KV3Save_Value(pContext, pMember, m_bAllowBuySell);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x4a804bac, "m_bAllowUnderlord"));
    KV3Save_Value(pContext, pMember, m_bAllowUnderlord);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xf3eda3f5, "m_nRoundNumber"));
    KV3Save_Value(pContext, pMember, m_nRoundNumber);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x1d725d0f, "m_nLastPersonalityConsideredRound"));
    KV3Save_Value(pContext, pMember, m_nLastPersonalityConsideredRound);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xc8aa8b5e, "m_flBoardNoiseMagnitude"));
    KV3Save_Value(pContext, pMember, m_flBoardNoiseMagnitude);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x682b4caf, "m_flBoardHorizontalPreference"));
    KV3Save_Value(pContext, pMember, m_flBoardHorizontalPreference);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x3a107bfa, "m_flBoardVerticalPreference"));
    KV3Save_Value(pContext, pMember, m_flBoardVerticalPreference);
    KV3Save_Member(pContext, CKV3MemberName(0xb86a8822, "m_vecBoardPriority_Melee"), m_vecBoardPriority_Melee);
    KV3Save_Member(pContext, CKV3MemberName(0x73f60515, "m_vecBoardPriority_Ranged"), m_vecBoardPriority_Ranged);
    KV3Save_Member(pContext, CKV3MemberName(0x0f914b0a, "m_vecBoardPriority_Assassin"), m_vecBoardPriority_Assassin);
    KV3Save_Member(pContext, CKV3MemberName(0xdc0a038e, "m_vecKnights"), m_vecKnights);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x42573ee6, "m_bUnitKeywords"));
    KV3Save_Value(pContext, pMember, m_bUnitKeywords);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xaf4ce324, "m_nLowestPowerLevel"));
    KV3Save_Value(pContext, pMember, m_nLowestPowerLevel);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa74fa507, "m_nPowerLevelTotal"));
    KV3Save_Value(pContext, pMember, m_nPowerLevelTotal);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x272d91ed, "m_nBoardUnits"));
    KV3Save_Value(pContext, pMember, m_nBoardUnits);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x08793047, "m_nBenchUnits"));
    KV3Save_Value(pContext, pMember, m_nBenchUnits);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xcf3e3bc1, "m_nFallbacksDesired"));
    KV3Save_Value(pContext, pMember, m_nFallbacksDesired);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xf1b3aea1, "m_nMaxUnitCapToBuyFor"));
    KV3Save_Value(pContext, pMember, m_nMaxUnitCapToBuyFor);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xe59b1866, "m_bSetBoardOccupied"));
    KV3Save_Value(pContext, pMember, m_bSetBoardOccupied);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xf2e7b615, "m_pLowestPLUnit"));
    KV3Save_Value(pContext, pMember, m_pLowestPLUnit);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xec7698a5, "m_vecBoardUnits"));
    KV3Save_Value(pContext, pMember, m_vecBoardUnits);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x0527157d, "m_vecBenchUnits"));
    KV3Save_Value(pContext, pMember, m_vecBenchUnits);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x1684a2e0, "m_vecGoingToL3"));
    KV3Save_Value(pContext, pMember, m_vecGoingToL3);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xbec95cbd, "m_bNeedsReposition"));
    KV3Save_Value(pContext, pMember, m_bNeedsReposition);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x30a3fa6d, "m_bNeedsItemAssign"));
    KV3Save_Value(pContext, pMember, m_bNeedsItemAssign);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x2c2497d6, "m_bNeedsUnitRemap"));
    KV3Save_Value(pContext, pMember, m_bNeedsUnitRemap);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xee1babb6, "m_bAllowCombines"));
    KV3Save_Value(pContext, pMember, m_bAllowCombines);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x2090cfd7, "m_bAllowLevel3"));
    KV3Save_Value(pContext, pMember, m_bAllowLevel3);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xc0597f1d, "m_bFollowBoughtSynergies"));
    KV3Save_Value(pContext, pMember, m_bFollowBoughtSynergies);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x5072e18a, "m_bSellOld"));
    KV3Save_Value(pContext, pMember, m_bSellOld);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xc59a53a9, "m_bKeepCombineds"));
    KV3Save_Value(pContext, pMember, m_bKeepCombineds);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xb3c9602f, "m_nMaxLevelToBuy"));
    KV3Save_Value(pContext, pMember, m_nMaxLevelToBuy);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x2136cc2f, "m_nMaxTier"));
    KV3Save_Value(pContext, pMember, m_nMaxTier);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x8f10fa1b, "m_bAllowRerolls"));
    KV3Save_Value(pContext, pMember, m_bAllowRerolls);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xf8f86ab7, "m_bCareAboutDupes"));
    KV3Save_Value(pContext, pMember, m_bCareAboutDupes);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x4ccc83a4, "m_bPersonality"));
    KV3Save_Value(pContext, pMember, m_bPersonality);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xd0324961, "m_nMaxTierForLevel3"));
    KV3Save_Value(pContext, pMember, m_nMaxTierForLevel3);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x87b187ae, "m_nMaxGoingToLevel3"));
    KV3Save_Value(pContext, pMember, m_nMaxGoingToLevel3);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa0dba153, "m_unUnderlord"));
    KV3Save_Value(pContext, pMember, m_unUnderlord);
    KV3Save_Member(pContext, CKV3MemberName(0x94b973ec, "m_vecKeywords"), m_vecKeywords);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x0fb0501e, "m_vecUnitIDs"));
    KV3Save_Value(pContext, pMember, m_vecUnitIDs);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x6ae520ef, "m_vecTalents"));
    KV3Save_Value(pContext, pMember, m_vecTalents);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa19ffabd, "m_nPersonality"));
    KV3Save_Value(pContext, pMember, m_nPersonality);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x9cceb8a6, "m_vecItemOffsets"));
    KV3Save_Value(pContext, pMember, m_vecItemOffsets);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x41063ba2, "m_nUnitsBoughtThisRound"));
    KV3Save_Value(pContext, pMember, m_nUnitsBoughtThisRound);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x942a2c04, "m_nUnitsCombinedThisRound"));
    KV3Save_Value(pContext, pMember, m_nUnitsCombinedThisRound);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x57206b29, "m_nRoundsSinceBoughtUnit"));
    KV3Save_Value(pContext, pMember, m_nRoundsSinceBoughtUnit);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xe66f7dfa, "m_bSentGG"));
    KV3Save_Value(pContext, pMember, m_bSentGG);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x57633935, "m_nLastHealth"));
    KV3Save_Value(pContext, pMember, m_nLastHealth);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x87cda609, "m_bSentDuosRequest"));
    KV3Save_Value(pContext, pMember, m_bSentDuosRequest);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x1d52119d, "m_vecTeammateRequestedUnits"));
    KV3Save_Value(pContext, pMember, m_vecTeammateRequestedUnits);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa0e9cfae, "m_vecOurRequestedUnits"));
    KV3Save_Value(pContext, pMember, m_vecOurRequestedUnits);
    KV3Save_Member(pContext, CKV3MemberName(0xd1d64f99, "m_vecTeammateRequestedKeywords"), m_vecTeammateRequestedKeywords);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x1cac0bbd, "m_flLastThanks"));
    KV3Save_Value(pContext, pMember, m_flLastThanks);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x2b4e104e, "m_nCheatCounter"));
    KV3Save_Value(pContext, pMember, m_nCheatCounter);
}
