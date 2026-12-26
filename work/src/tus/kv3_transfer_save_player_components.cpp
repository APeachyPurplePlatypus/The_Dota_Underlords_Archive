// Write the components of a player to KV3
// src: schema CDACPlayerHealth, CDACPlayerWinsLosses, CDACPlayerItemSlots, CDACPlayerLevel; the member names are key strings of the functions

#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_save_dac.h"

template <> void KV3Save_Class<const DACItemSlot>(CKV3TransferSaveContext*, const DACItemSlot* const&, KeyValues3*); // server.dll:0xc6290, kv3_transfer_save_item_slots.cpp

// server.dll:0xbae10 (438 B)
void CDACPlayerHealth::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    CDACPlayerLinkableComponent::KV3TransferSave(pContext);
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x0626db87, "m_nHealth"));
    KV3Save_Value(pContext, pMember, m_nHealth);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xb9465f71, "m_nHealableDamage"));
    KV3Save_Value(pContext, pMember, m_nHealableDamage);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x80acf892, "m_nMaximumHealth"));
    KV3Save_Value(pContext, pMember, m_nMaximumHealth);
}

// server.dll:0xbb1f0 (567 B)
void CDACPlayerWinsLosses::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    CDACPlayerLinkableComponent::KV3TransferSave(pContext);
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x4029e262, "m_nWins"));
    KV3Save_Value(pContext, pMember, m_nWins);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xdeb78a16, "m_nLosses"));
    KV3Save_Value(pContext, pMember, m_nLosses);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xb6a11b4f, "m_nWinStreak"));
    KV3Save_Value(pContext, pMember, m_nWinStreak);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x9f4ea778, "m_nLossStreak"));
    KV3Save_Value(pContext, pMember, m_nLossStreak);
}

// server.dll:0xbb790 (248 B)
void CDACPlayerItemSlots::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    CDACPlayerLinkableComponent::KV3TransferSave(pContext);
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xbff27d4b, "m_vecItemSlots"));
    KV3Save_Value(pContext, pMember, m_vecItemSlots);
}

// server.dll:0xbbb00 (326 B)
void CDACPlayerLevel::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    CDACPlayerLinkableComponent::KV3TransferSave(pContext);
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xfe5be0c6, "m_nLevel"));
    KV3Save_Value(pContext, pMember, m_nLevel);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xcd7e04db, "m_nTotalExperience"));
    KV3Save_Value(pContext, pMember, m_nTotalExperience);
}
