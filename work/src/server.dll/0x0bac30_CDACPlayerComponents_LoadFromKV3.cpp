// src: schema CDACPlayerLinkableComponent / CDACPlayerLevel (work/schemas/server.dll.json);
//      str "m_vecParentPlayerSlots", "m_nLevel", "m_nTotalExperience" (KV3 member names with their MurmurHash2 keys).
// Load side of the DAC player components (save side: 0x0bab20 / 0x0bbb00): each schema field is read back from the
// KV3 archive root; a missing vector member is read from a null KeyValues3 so the vector comes back empty.
// Methods: CDACPlayerLinkableComponent::LoadFromKV3 (0x0bac30, 143 B), CDACPlayerLevel::LoadFromKV3 (0x0bbc50, 237 B).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast (+ /Iwork/include).

#include "include/w218_dac_player_components_load.h"

// server.dll:0x0bac30 (143 B)
void CDACPlayerLinkableComponent::LoadFromKV3(DACMLBot::CKV3BotArchive* pArchive)
{
    KV3Load_PlayerSlotVector(pArchive, 0x78f69c34u, "m_vecParentPlayerSlots", &m_vecParentPlayerSlots);
}

// server.dll:0x0bbc50 (237 B)
void CDACPlayerLevel::LoadFromKV3(DACMLBot::CKV3BotArchive* pArchive)
{
    CDACPlayerLinkableComponent::LoadFromKV3(pArchive);
    int32_t nBucket = 0;
    FUN_c7340(pArchive, CKV3MemberName(0xfe5be0c6u, "m_nLevel"), &m_nLevel, &nBucket);
    FUN_c7340(pArchive, CKV3MemberName(0xcd7e04dbu, "m_nTotalExperience"), &m_nTotalExperience, &nBucket);
}
