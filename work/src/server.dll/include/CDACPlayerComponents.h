#pragma once
// src: schema CDACPlayerLinkableComponent (0x20), CDACPlayerHealth (0x30), CDACPlayerLevel (0x28) and
//      CDACPlayerWinsLosses (0x38); work/schemas/server.dll.json
#include "kv3_save.h"

class CDACPlayerLinkableComponent {
public:
    virtual ~CDACPlayerLinkableComponent();
    void SaveToKV3(DACMLBot::CKV3BotArchive* pArchive); // src: server.dll:0x0bab20

    CUtlVectorKV3<uint8_t> m_vecParentPlayerSlots; // +0x08, src: schema (24 bytes; one byte per PlayerSlot_t)
};

class CDACPlayerHealth : public CDACPlayerLinkableComponent {
public:
    void SaveToKV3(DACMLBot::CKV3BotArchive* pArchive); // src: server.dll:0x0bae10

    int32_t m_nHealth;         // +0x20, src: schema
    int32_t m_nHealableDamage; // +0x24, src: schema
    int32_t m_nMaximumHealth;  // +0x28, src: schema (dump span 8 is tail padding; shipped loads a dword)
};

class CDACPlayerLevel : public CDACPlayerLinkableComponent {
public:
    void SaveToKV3(DACMLBot::CKV3BotArchive* pArchive); // src: server.dll:0x0bbb00

    int32_t m_nLevel;           // +0x20, src: schema
    int32_t m_nTotalExperience; // +0x24, src: schema
};

class CDACPlayerWinsLosses : public CDACPlayerLinkableComponent {
public:
    void SaveToKV3(DACMLBot::CKV3BotArchive* pArchive); // src: server.dll:0x0bb1f0

    int32_t m_nWins;       // +0x20, src: schema
    int32_t m_nLosses;     // +0x24, src: schema
    int32_t m_nWinStreak;  // +0x28, src: schema
    int32_t m_nLossStreak; // +0x2c, src: schema (span 12 in the dump: tail of the object)
};
