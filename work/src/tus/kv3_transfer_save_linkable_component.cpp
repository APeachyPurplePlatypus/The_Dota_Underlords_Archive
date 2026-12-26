// Writes the parent player slots of a linkable player component to KV3. The savers of the components call it out of line, so it is in a
// source of its own.
// src: schema CDACPlayerLinkableComponent; str "m_vecParentPlayerSlots"

#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_save_dac.h"

// server.dll:0xbab20 (267 B)
void CDACPlayerLinkableComponent::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x78f69c34, "m_vecParentPlayerSlots"));
    KV3Save_Value(pContext, pMember, m_vecParentPlayerSlots);
}
