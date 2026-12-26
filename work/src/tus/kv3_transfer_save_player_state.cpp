// Writes the state of a player to KV3, for the saved games of the game modes
// src: schema CDACPlayerState; the member names are key strings of the function; str "Had %u pending combat item choice rewards during save"

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "dac_gcmessages_common.pb.cc"
#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_save_dac.h"
#include "source2/kv3_transfer_save_proto_enum.h"

// The message form of the assert with one argument
#define AssertMsgArgAt(_exp, _msg, _arg, _file, _line) \
    do { \
        if (!(_exp)) { \
            static AssertSiteState_t s_AssertState; \
            static const AssertSiteInfo_t s_AssertInfo = { &s_AssertState, nullptr, _file, __FUNCTION__, #_exp, TIER0_ASSERT_STRINGIZE(_line), 0x14 }; \
            if (AssertMsg_ConditionFailed(&s_AssertInfo, _msg, _arg)) { \
                __debugbreak(); \
            } \
        } \
    } while (0)

// The sources of the parts: kv3_transfer_save_player_types.cpp, _unit_state.cpp, _shop.cpp, _talents.cpp
template <> void KV3Save_Member(CKV3TransferSaveContext*, const CKV3MemberName&, const DACBoardBuddyState&);                                  // server.dll:0xc0d40
template <> void KV3Save_Member(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlVector<CDACUnitState*>&);                          // server.dll:0xc0f60
template <> void KV3Save_Member(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlVectorFixed<CDACTurboShopOfferingState, 3>&);      // server.dll:0xc10d0
template <> void KV3Save_Member(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlVector<CDAC_Talent*>&);                            // server.dll:0xc12e0
template <> void KV3Save_Class(CKV3TransferSaveContext*, const DACItemChoiceReward* const&, KeyValues3*);                                     // server.dll:0xc6480
template <> void KV3Save_Class(CKV3TransferSaveContext*, const CDACUnderlordPickerOfferingState* const&, KeyValues3*);                        // server.dll:0xc66c0
template <> void KV3Save_Class(CKV3TransferSaveContext*, const DACUnderdlordLoadout* const&, KeyValues3*);                                    // server.dll:0xc5680
template <> void KV3Save_Map(CKV3TransferSaveContext*, KeyValues3*, const CUtlHashMapLarge<PlayerSlot_t, DACWinLossRecord>&);                 // server.dll:0xc4600

bool FormatSchemaClassName_IDACPlayerBot(const void* pObj, char* pszOut, int nUnused, ...); // server.dll:0xc5f20

inline bool KV3Save_GetClassName(const IDACPlayerBot* pBot, char* pszClassName) { return FormatSchemaClassName_IDACPlayerBot(pBot, pszClassName, 0); }
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, IDACPlayerBot* const& pBot) {
    KV3Save_PolymorphicClass(pContext, pBot, pValue);
}

inline void CDACPlayerState::KV3TransferPreSave(CKV3TransferSaveContext* pContext) const {
    if (!m_vecPendingCombatItemChoiceRewards.IsEmpty()) {
        AssertMsgArgAt(m_vecPendingCombatItemChoiceRewards.IsEmpty(), "Had %u pending combat item choice rewards during save", m_vecPendingCombatItemChoiceRewards.Count(), DAC_SHAREDDEFS_FILE, 1794);
        pContext->SetError("Had %u pending combat item choice rewards during save", m_vecPendingCombatItemChoiceRewards.Count());
    }
}

// server.dll:0xbc0d0 (8671 B)
void CDACPlayerState::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KV3TransferPreSave(pContext);
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x0865eaa4, "m_unPlayerSlot"));
    KV3Save_Value(pContext, pMember, m_unPlayerSlot);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x085eb37e, "m_eLobbyTeam"));
    KV3Save_Value(pContext, pMember, m_eLobbyTeam);
    KV3Save_Member(pContext, CKV3MemberName(0xb4745163, "m_boardBuddyState"), m_boardBuddyState);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa1971da3, "m_nGold"));
    KV3Save_Value(pContext, pMember, m_nGold);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x95bc1a96, "m_bShopLocked"));
    KV3Save_Value(pContext, pMember, m_bShopLocked);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x58f84ff4, "m_bBoughtTurboBucketThisGame"));
    KV3Save_Value(pContext, pMember, m_bBoughtTurboBucketThisGame);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa02eabb5, "m_bUsedTurboBucketReroll"));
    KV3Save_Value(pContext, pMember, m_bUsedTurboBucketReroll);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x07e34306, "m_bUsedItemRerollThisRound"));
    KV3Save_Value(pContext, pMember, m_bUsedItemRerollThisRound);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x75bbb0eb, "m_flBrawnyKills"));
    KV3Save_Value(pContext, pMember, m_flBrawnyKills);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xf2c2a0d8, "m_flBrawnyKillsQueued"));
    KV3Save_Value(pContext, pMember, m_flBrawnyKillsQueued);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x1a9f2974, "m_bPlayerAbandoned"));
    KV3Save_Value(pContext, pMember, m_bPlayerAbandoned);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x03edd37a, "m_bKickedForDisconnection"));
    KV3Save_Value(pContext, pMember, m_bKickedForDisconnection);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xea65b1d2, "m_bFreeFirstReroll"));
    KV3Save_Value(pContext, pMember, m_bFreeFirstReroll);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xec4b687d, "m_nRerollCost"));
    KV3Save_Value(pContext, pMember, m_nRerollCost);
    KV3Save_Member(pContext, CKV3MemberName(0x3075eddc, "m_vecUnits"), m_vecUnits);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xbb340f57, "m_vecShopUnits"));
    KV3Save_Value(pContext, pMember, m_vecShopUnits);
    KV3Save_Member(pContext, CKV3MemberName(0xe2b0e90d, "m_vecTurboBuckets"), m_vecTurboBuckets);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x5c880f1c, "m_nPartyIndex"));
    KV3Save_Value(pContext, pMember, m_nPartyIndex);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x2f383c3c, "m_nDevNextCombatTakeDamage"));
    KV3Save_Value(pContext, pMember, m_nDevNextCombatTakeDamage);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xdbc2386c, "m_bHumanPlayer"));
    KV3Save_Value(pContext, pMember, m_bHumanPlayer);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xf2944d4d, "m_pPlayerBot"));
    KV3Save_Value(pContext, pMember, m_pPlayerBot);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xefde4b93, "m_bIgnoreUnitCombinesOnBoard"));
    KV3Save_Value(pContext, pMember, m_bIgnoreUnitCombinesOnBoard);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x8f532a2c, "m_nUnitLimitBonus"));
    KV3Save_Value(pContext, pMember, m_nUnitLimitBonus);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa0e65055, "m_nShopCostDelta"));
    KV3Save_Value(pContext, pMember, m_nShopCostDelta);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x2a49d46d, "m_unGoldSpentInRerollsThisRound"));
    KV3Save_Value(pContext, pMember, m_unGoldSpentInRerollsThisRound);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xb0b69b0c, "m_unGoldSpentInLevelsThisRound"));
    KV3Save_Value(pContext, pMember, m_unGoldSpentInLevelsThisRound);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x69666423, "m_unGoldSpentInUnitsThisRound"));
    KV3Save_Value(pContext, pMember, m_unGoldSpentInUnitsThisRound);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x1bcff6a0, "m_unRerollsThisRound"));
    KV3Save_Value(pContext, pMember, m_unRerollsThisRound);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa5545c03, "m_unDamageToUnitsThisRound"));
    KV3Save_Value(pContext, pMember, m_unDamageToUnitsThisRound);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xc839f845, "m_unDamageToPlayersThisRound"));
    KV3Save_Value(pContext, pMember, m_unDamageToPlayersThisRound);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x2b0351fd, "m_unShopGenerationID"));
    KV3Save_Value(pContext, pMember, m_unShopGenerationID);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xcefae8f0, "m_vecItemChoiceRewards"));
    KV3Save_Value(pContext, pMember, m_vecItemChoiceRewards);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x2be67479, "m_vecCurrentRewardTiers"));
    KV3Save_Value(pContext, pMember, m_vecCurrentRewardTiers);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x423a4972, "m_vecTalentsAvailable"));
    KV3Save_Value(pContext, pMember, m_vecTalentsAvailable);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x1bd54f99, "m_vecTalentsSelected"));
    KV3Save_Value(pContext, pMember, m_vecTalentsSelected);
    KV3Save_Member(pContext, CKV3MemberName(0x6ae520ef, "m_vecTalents"), m_vecTalents);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x2e7429fd, "m_unUnderlordBuildId"));
    KV3Save_Value(pContext, pMember, m_unUnderlordBuildId);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x24f9313a, "m_mapPlayerSlotToWinLossRecord"));
    KV3Save_Map(pContext, pMember, m_mapPlayerSlotToWinLossRecord);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x9a9f2c88, "m_nFinalPlace"));
    KV3Save_Value(pContext, pMember, m_nFinalPlace);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xe85d506b, "m_bSentPostMatchStats"));
    KV3Save_Value(pContext, pMember, m_bSentPostMatchStats);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x093241b7, "m_bQueuedKillForLeftLobby"));
    KV3Save_Value(pContext, pMember, m_bQueuedKillForLeftLobby);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xc8bd5c6e, "m_bCanSelectUnderlord"));
    KV3Save_Value(pContext, pMember, m_bCanSelectUnderlord);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x1d563cb8, "m_vecUnderlordOfferings"));
    KV3Save_Value(pContext, pMember, m_vecUnderlordOfferings);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x6fdd974a, "m_underlordLoadout"));
    KV3Save_Value(pContext, pMember, m_underlordLoadout);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x459af9cc, "m_unGoldQueued"));
    KV3Save_Value(pContext, pMember, m_unGoldQueued);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa7014aac, "m_nMMRChangeOverallMin"));
    KV3Save_Value(pContext, pMember, m_nMMRChangeOverallMin);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xfa665867, "m_nMMRChangeOverallMax"));
    KV3Save_Value(pContext, pMember, m_nMMRChangeOverallMax);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xe2b639b7, "m_nMMRChangeCurrentMin"));
    KV3Save_Value(pContext, pMember, m_nMMRChangeCurrentMin);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x114f8382, "m_nMMRChangeCurrentMax"));
    KV3Save_Value(pContext, pMember, m_nMMRChangeCurrentMax);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x68ed65aa, "m_nTeamMMRChangeOverallMin"));
    KV3Save_Value(pContext, pMember, m_nTeamMMRChangeOverallMin);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x4307cc23, "m_nTeamMMRChangeOverallMax"));
    KV3Save_Value(pContext, pMember, m_nTeamMMRChangeOverallMax);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x9d3711fb, "m_nTeamMMRChangeCurrentMin"));
    KV3Save_Value(pContext, pMember, m_nTeamMMRChangeCurrentMin);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x447eff65, "m_nTeamMMRChangeCurrentMax"));
    KV3Save_Value(pContext, pMember, m_nTeamMMRChangeCurrentMax);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x5554c771, "m_nRollsThisTurn"));
    KV3Save_Value(pContext, pMember, m_nRollsThisTurn);
}
