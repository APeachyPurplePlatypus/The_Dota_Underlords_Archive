// The savers of the maps and lists of CDAC_GM_Duos; its KV3TransferSave is in kv3_transfer_save_gamemodes.cpp
// src: schema CDAC_GM_Duos; the member names are key strings of server.dll:0x20f970; RTTI CUtlPair<EDACLobbyTeam, EDACLobbyTeam>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "dac_gcmessages_common.pb.cc"
#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_save_dac.h"
#include "source2/kv3_transfer_save_proto_enum.h"

typedef CDAC_GM_Duos::CombatPairing_t CombatPairing_t;

// A pair is an array of two values
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const PlayerSlotPair_t& pair) {
    pValue->SetArrayLength(2, 1);
    KV3Save_Value(pContext, pValue->GetArrayElementChecked(0), pair.m_unPlayerSlot1);
    KV3Save_Value(pContext, pValue->GetArrayElementChecked(1), pair.m_unPlayerSlot2);
}
// server.dll:0x230220 (471 B), not matched yet: work/nearmiss/server.dll/wave20_kv3_save_lobby_team_pair.cpp
template <class T1, class T2> void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const CUtlPair<T1, T2>& pair);

// server.dll:0x22ec80 (564 B), 0x22eec0 (489 B), 0x22cef0 (228 B)
template void KV3Save_Map<EDACLobbyTeam, PlayerSlotPair_t>(CKV3TransferSaveContext*, KeyValues3*, const CUtlHashMapLarge<EDACLobbyTeam, PlayerSlotPair_t>&);
template void KV3Save_Map<PlayerSlot_t, EDACLobbyTeam>(CKV3TransferSaveContext*, KeyValues3*, const CUtlHashMapLarge<PlayerSlot_t, EDACLobbyTeam>&);
template void KV3Save_Member<CUtlVector<CombatPairing_t> >(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlVector<CombatPairing_t>&);
