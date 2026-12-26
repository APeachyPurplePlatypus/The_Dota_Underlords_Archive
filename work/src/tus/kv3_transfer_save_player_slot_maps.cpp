// Writes a map from player slots to player slots to KV3
// src: server.dll:0x22cfe0, called for CDAC_GM_Normal::m_mapPlayerSlotToPreviousPlayerOpponentSlot

#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_save_dac.h"

inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const CUtlHashMapLarge<PlayerSlot_t, PlayerSlot_t>& map) { KV3Save_Map(pContext, pValue, map); }

// server.dll:0x22cfe0 (394 B)
template void KV3Save_Member<CUtlHashMapLarge<PlayerSlot_t, PlayerSlot_t> >(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlHashMapLarge<PlayerSlot_t, PlayerSlot_t>&);
