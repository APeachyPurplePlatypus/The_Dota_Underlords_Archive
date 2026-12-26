#pragma once
// src: schema CDACPlayerLinkableComponent (0x20: m_vecParentPlayerSlots +0x08), CDACPlayerLevel (0x28: m_nLevel +0x20,
//      m_nTotalExperience +0x24); work/schemas/server.dll.json. Load-side (KV3 archive restore) declarations for the
//      DAC player components; the save side lives in CDACPlayerComponents.h (same layout, not included here so the
//      load methods can be declared on the classes).
// The archive is DACMLBot::CKV3BotArchive (work/include/source2/server_dac_ml_bot.h): root table m_pRootKV at +0x60.
#include "source2/server_dac_ml_bot.h"

// server.dll:0xc42a0: reads a KV3 array value into the parent player slot vector (one byte per PlayerSlot_t);
// callers pass the archive, the member value (or a null fallback) and the destination vector.
void FUN_c42a0(DACMLBot::CKV3BotArchive* pArchive, const KeyValues3* pKV, CUtlVectorKV3<uint8_t>* pOut);
// server.dll:0xc7340: int32 counterpart of CKV3BotArchive::ReadUint8 (0xc07b0): member lookup in the archive root,
// value copied to pOutVal; same argument order.
void FUN_c7340(DACMLBot::CKV3BotArchive* pArchive, const CKV3MemberName& key, int32_t* pOutVal, int32_t* pBucket);

// Reads one vector member of the archive root table; a missing member reads as a null value (empty vector).
// Each vector member gets its own lookup bucket (CDACPlayerItemSlots 0x0bb890 starts a fresh one per vector field).
inline void KV3Load_PlayerSlotVector(DACMLBot::CKV3BotArchive* pArchive, uint32_t nHash, const char* pszName,
                                     CUtlVectorKV3<uint8_t>* pOut)
{
    int32_t nBucket = 0;
    KeyValues3* pKV = pArchive->m_pRootKV->FindMember(CKV3MemberName(nHash, pszName), &nBucket);
    if (pKV) {
        FUN_c42a0(pArchive, pKV, pOut);
    } else {
        KeyValues3 fallback(1);
        FUN_c42a0(pArchive, &fallback, pOut);
    }
}

class CDACPlayerLinkableComponent {
public:
    virtual ~CDACPlayerLinkableComponent();
    void LoadFromKV3(DACMLBot::CKV3BotArchive* pArchive); // server.dll:0x0bac30 (143 B)

    CUtlVectorKV3<uint8_t> m_vecParentPlayerSlots; // +0x08, src: schema (24 bytes; one byte per PlayerSlot_t)
};
static_assert(offsetof(CDACPlayerLinkableComponent, m_vecParentPlayerSlots) == 0x08, "m_vecParentPlayerSlots");
static_assert(sizeof(CDACPlayerLinkableComponent) == 0x20, "CDACPlayerLinkableComponent size");

class CDACPlayerLevel : public CDACPlayerLinkableComponent {
public:
    void LoadFromKV3(DACMLBot::CKV3BotArchive* pArchive); // server.dll:0x0bbc50 (237 B)

    int32_t m_nLevel;           // +0x20, src: schema
    int32_t m_nTotalExperience; // +0x24, src: schema
};
static_assert(offsetof(CDACPlayerLevel, m_nLevel) == 0x20, "m_nLevel");
static_assert(offsetof(CDACPlayerLevel, m_nTotalExperience) == 0x24, "m_nTotalExperience");
static_assert(sizeof(CDACPlayerLevel) == 0x28, "CDACPlayerLevel size");
