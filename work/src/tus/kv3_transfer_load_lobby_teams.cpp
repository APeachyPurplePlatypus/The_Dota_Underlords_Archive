// The loader of the map from player slots to lobby teams
// src: schema CDAC_GM_Duos; called by server.dll:0x20fb60

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "dac_gcmessages_common.pb.cc"
#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_load_map.h"
#include "source2/kv3_transfer_load_proto_enum.h"

template <> struct CKV3TransferValHelper<PlayerSlot_t, void> {
    static void LoadValue(CKV3TransferLoadContext* pContext, PlayerSlot_t& out, const KeyValues3* pValue) { out.m_Data = static_cast<uint8_t>(KV3_GetNumber<int>(pValue)); }
};
template <> void CKV3TransferValHelper<EDACLobbyTeam, void>::LoadValue(CKV3TransferLoadContext*, EDACLobbyTeam&, const KeyValues3*); // server.dll:0xc2070, kv3_transfer_load_lobby_team.cpp

// server.dll:0x22f450 (425 B)
template void KV3Load_Map<PlayerSlot_t, EDACLobbyTeam>(CKV3TransferLoadContext*, const KeyValues3*, CUtlHashMapLarge<PlayerSlot_t, EDACLobbyTeam>&);
