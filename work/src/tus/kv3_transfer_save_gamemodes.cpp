// Writes the state of the normal, streetfight, sandbox and duos game modes to KV3, for the saved games
// src: schemas CDAC_GM_Normal, CDAC_GM_Streetfight, CDAC_GM_Sandbox, CDAC_GM_Duos; the member names are key strings of the functions

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "dac_gcmessages_common.pb.cc"
#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_save_dac.h"

// server.dll:0x22cfe0, kv3_transfer_save_player_slot_maps.cpp
template <> void KV3Save_Member(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlHashMapLarge<PlayerSlot_t, PlayerSlot_t>&);
// server.dll:0x22ec80, 0x22eec0, 0x22f0b0, 0x22cef0, kv3_transfer_save_lobby_teams.cpp
template <> void KV3Save_Map(CKV3TransferSaveContext*, KeyValues3*, const CUtlHashMapLarge<EDACLobbyTeam, PlayerSlotPair_t>&);
template <> void KV3Save_Map(CKV3TransferSaveContext*, KeyValues3*, const CUtlHashMapLarge<PlayerSlot_t, EDACLobbyTeam>&);
template <> void KV3Save_Map(CKV3TransferSaveContext*, KeyValues3*, const CUtlHashMapLarge<CDAC_GM_Duos::CombatPairing_t, EDACLobbyTeam>&);
template <> void KV3Save_Member(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlVector<CDAC_GM_Duos::CombatPairing_t>&);

// server.dll:0x2121c0 (610 B)
void CDAC_GM_Normal::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    CDACGameMode::KV3TransferSave(pContext);
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xd20dc20f, "m_nLastOddPlayerSlot"));
    KV3Save_Value(pContext, pMember, m_nLastOddPlayerSlot);
    KV3Save_Member(pContext, CKV3MemberName(0x5c3fd475, "m_mapPlayerSlotToPreviousPlayerOpponentSlot"), m_mapPlayerSlotToPreviousPlayerOpponentSlot);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x31b61f26, "m_nNextFinalPlace"));
    KV3Save_Value(pContext, pMember, m_nNextFinalPlace);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x430482d3, "m_rtGameStartTime"));
    KV3Save_Value(pContext, pMember, m_rtGameStartTime);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x656ca303, "m_bRoundIsNeutralFight"));
    KV3Save_Value(pContext, pMember, m_bRoundIsNeutralFight);
}

// server.dll:0x219fc0 (713 B)
void CDAC_GM_Streetfight::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    CDAC_GM_Normal::KV3TransferSave(pContext);
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa0dba153, "m_unUnderlord"));
    KV3Save_Value(pContext, pMember, m_unUnderlord);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x0865eaa4, "m_unPlayerSlot"));
    KV3Save_Value(pContext, pMember, m_unPlayerSlot);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xe82d7cd5, "m_unBotSlot"));
    KV3Save_Value(pContext, pMember, m_unBotSlot);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x69a63d24, "m_unStreetfightID"));
    KV3Save_Value(pContext, pMember, m_unStreetfightID);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa1d860db, "m_unPrestigeLevel"));
    KV3Save_Value(pContext, pMember, m_unPrestigeLevel);
}

// server.dll:0x218060 (326 B)
void CDAC_GM_Sandbox::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    CDACGameMode::KV3TransferSave(pContext);
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x84033003, "m_unHumanPlayerSlot"));
    KV3Save_Value(pContext, pMember, m_unHumanPlayerSlot);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x2c4724a4, "m_unEnemyPlayerSlot"));
    KV3Save_Value(pContext, pMember, m_unEnemyPlayerSlot);
}

// server.dll:0x20f970 (470 B)
void CDAC_GM_Duos::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    CDAC_GM_Normal::KV3TransferSave(pContext);
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x507a5f89, "m_mapLobbyTeamToPlayerSlotPair"));
    KV3Save_Map(pContext, pMember, m_mapLobbyTeamToPlayerSlotPair);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xf1a23c23, "m_mapPlayerSlotToLobbyTeam"));
    KV3Save_Map(pContext, pMember, m_mapPlayerSlotToLobbyTeam);
    KV3Save_Member(pContext, CKV3MemberName(0x1abf01d8, "m_vecLastCombatPairings"), m_vecLastCombatPairings);
    KV3Save_Member(pContext, CKV3MemberName(0x8b331ebf, "m_vecSecondLastCombatPairings"), m_vecSecondLastCombatPairings);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x144ebc5e, "m_mapCombatPairingToLastHomeTeam"));
    KV3Save_Map(pContext, pMember, m_mapCombatPairingToLastHomeTeam);
}
