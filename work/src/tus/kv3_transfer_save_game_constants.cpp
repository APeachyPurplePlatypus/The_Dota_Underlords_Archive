// Writes the constants of a match to KV3, for the saved games of the game modes
// src: schema CDACGameConstants; the member names are key strings of the function; str "SerializeProtobufIntoKV3 failed."

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "dac_gcmessages_common.pb.cc"
#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/game_vector_element_types.h"
#include "source2/kv3_transfer_save.h"

template <> void KV3Save_Member(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlVector<TierChancePerHeroRank>&); // server.dll:0xbffc0, kv3_transfer_save_tier_chance.cpp

inline bool SerializeProtobufIntoKV3(const google::protobuf::MessageLite& message, KeyValues3* pValue) {
    int nBytes = static_cast<int>(message.ByteSizeLong());
    pValue->SetBinaryBlob(nBytes);
    return message.SerializePartialToArray(pValue->GetBinaryBlob(), nBytes);
}
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const google::protobuf::MessageLite& message) {
    if (!SerializeProtobufIntoKV3(message, pValue)) {
        pContext->SetError("SerializeProtobufIntoKV3 failed.");
        KV3Save_ChangeType(pValue, KV3_TYPE_NULL);
    }
}
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const CUtlVector<int>& vector) {
    KV3Save_CountVectorMemory(pContext, vector.Count() * sizeof(int));
    KV3_WriteInts(pValue, vector.Count(), vector.Base());
}

// CDACGameModeSettingsMsg of the header stands for CMsgGameModeSettings, whose virtual functions are needed here
void CDACGameConstants::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xec53d723, "m_msgGameModeSettings"));
    KV3Save_Value(pContext, pMember, reinterpret_cast<const CMsgGameModeSettings&>(m_msgGameModeSettings));
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x95dd61cb, "m_vecPlayerExperienceTable"));
    KV3Save_Value(pContext, pMember, m_vecPlayerExperienceTable);
    KV3Save_Member(pContext, CKV3MemberName(0x5c9f8a93, "m_vecUnitTierOddsTable"), m_vecUnitTierOddsTable);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xae4c85f2, "m_nExperiencePurchaseGoldCost"));
    KV3Save_Value(pContext, pMember, m_nExperiencePurchaseGoldCost);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x5cb1c116, "m_nExperiencePurchaseAmount"));
    KV3Save_Value(pContext, pMember, m_nExperiencePurchaseAmount);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xd334b3f9, "m_nMaxInterestGoldAmount"));
    KV3Save_Value(pContext, pMember, m_nMaxInterestGoldAmount);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xf6e7c418, "m_nInterestGoldDivisor"));
    KV3Save_Value(pContext, pMember, m_nInterestGoldDivisor);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x8dafdc37, "m_bDoesWinMatterForItemRewards"));
    KV3Save_Value(pContext, pMember, m_bDoesWinMatterForItemRewards);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xac3b735e, "m_bHasNeutralRounds"));
    KV3Save_Value(pContext, pMember, m_bHasNeutralRounds);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xdc53b62f, "m_vecLootRoundNumbers"));
    KV3Save_Value(pContext, pMember, m_vecLootRoundNumbers);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x8c368638, "m_nUnderlordSelectionRound"));
    KV3Save_Value(pContext, pMember, m_nUnderlordSelectionRound);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x4fa2cefd, "m_flKillMultiplier"));
    KV3Save_Value(pContext, pMember, m_flKillMultiplier);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x614d75f2, "m_unPresitgeLevel"));
    KV3Save_Value(pContext, pMember, m_unPresitgeLevel);
}
