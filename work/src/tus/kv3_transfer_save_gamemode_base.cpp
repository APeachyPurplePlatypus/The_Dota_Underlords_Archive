// Writes the members all game modes share to KV3. The savers of the game modes call it out of line, so it is in a source of its own.
// src: schema CDACGameMode; the member names are key strings of server.dll:0x1a3e70 (316 B)

#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_save.h"

void CDACGameMode::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x811ca399, "m_nGameModeStateUpdateNumber"));
    KV3Save_Value(pContext, pMember, m_nGameModeStateUpdateNumber);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x5b5cf83a, "m_bGameModeForceRewards"));
    KV3Save_Value(pContext, pMember, m_bGameModeForceRewards);
}
