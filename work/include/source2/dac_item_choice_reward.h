#pragma once
// Item-choice reward of a player (schema server.dll.json / client.dll.json: DACItemChoiceReward, sizeof 0x20,
// m_nRewardID +0x00, m_vecChoices +0x08; DACItemChoiceReward_Choice, sizeof 8, m_unItemID +0x00, m_bAvailable +0x04).
// src: schema; server.dll:0x32d0c9 writes m_nRewardID as an int32 from a global counter; server.dll:0x220190
//      (CDAC_GM_Tutorial slot 42) appends `{ item id, true }` choices with CUtlVector::AddToTail;
//      schema class ops server.dll:0x0ba2d0 (DACItemChoiceReward_Choice: op 0 registers "DACAbilityID_t" for field 0,
//      the inline constructor zeroes the id and the flag).
#include <stddef.h>
#include <stdint.h>

#include "dac_shareddefs.h" // DACAbilityID_t
#include "tier1/utlvector.h"

class CKV3TransferLoadContext;
class CKV3TransferSaveContext;

struct DACItemChoiceReward_Choice {
    void KV3TransferLoad(CKV3TransferLoadContext* pContext); // server.dll:0xba3c0 guess: name
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // inlined in server.dll:0xc60b0 guess: name
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into the class ops 0x0ba2d0 (op 0)

    DACAbilityID_t m_unItemID;  // +0x00 schema
    bool m_bAvailable = false;  // +0x04 schema
};
static_assert(sizeof(DACItemChoiceReward_Choice) == 8, "DACItemChoiceReward_Choice size");

struct DACItemChoiceReward {
    void KV3TransferLoad(CKV3TransferLoadContext* pContext); // inlined in server.dll:0xc4b50 guess: name
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // inlined in server.dll:0xc6480 guess: name
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into the class ops 0x0ba570 (op 0)

    int32_t m_nRewardID = -1;                           // +0x00 schema (class ops 0x0ba570: constructed as -1)
    CUtlVector<DACItemChoiceReward_Choice> m_vecChoices; // +0x08 schema
};
static_assert(offsetof(DACItemChoiceReward, m_vecChoices) == 0x08, "DACItemChoiceReward::m_vecChoices offset");
static_assert(sizeof(DACItemChoiceReward) == 0x20, "DACItemChoiceReward size");
