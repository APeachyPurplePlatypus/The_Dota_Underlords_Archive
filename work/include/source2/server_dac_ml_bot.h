#pragma once
// src: RTTI (.?AVCDAC_ML_Bot@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_ML_Bot 0x28 [4 fields], base IDACPlayerBot 0x10);
//      str ("m_unPlayerSlot", "m_unUnderlord", "m_strPersonaName", "m_bPreviousVersion");
//      reads tier1/kv3.h read-only.
// Standalone Source 2 server CDAC_ML_Bot header (zero ODR with legacy IDACPlayerBot).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/kv3.h"

class CKV3TransferSaveContext; // kv3_transfer_save.h

namespace DACMLBot {

class CDACMLBotBase {
public:
    virtual ~CDACMLBotBase();
    uint64_t m_nBotBaseReserved; // +0x08
};
static_assert(sizeof(CDACMLBotBase) == 0x10, "CDACMLBotBase size");

struct CKV3BotArchive {
    void* m_pSchemaSystem;        // +0x00
    void* m_pTypeScope;           // +0x08
    void* m_pClassBinding;        // +0x10
    void* m_pErrorContext;        // +0x18
    CUtlStringKV3 m_strError;     // +0x20
    uint64_t m_nFormatFlags;      // +0x28
    uint64_t m_nVersion;          // +0x30
    void* m_pMemContext;          // +0x38
    void* m_pParentArchive;       // +0x40
    void* m_pFieldBinding;        // +0x48
    uint64_t m_nDepth;            // +0x50
    uint64_t m_nModeFlags;        // +0x58
    KeyValues3* m_pRootKV;        // +0x60

    void ReadUint8(const CKV3MemberName& key, uint8_t* pOutVal, int32_t* pBucket); // src: server.dll:0x0c07b0
};
static_assert(offsetof(CKV3BotArchive, m_pRootKV) == 0x60, "CKV3BotArchive::m_pRootKV");

void KV3_ReadString(const KeyValues3* pKV, CUtlStringKV3* pOut); // src: server.dll:0xb5ef20
bool KV3_ReadBool(const KeyValues3* pKV);                        // src: server.dll:0xb5f010

} // namespace DACMLBot

// ---- CDAC_ML_Bot (schema server.dll.json: sizeof 0x28, 4 fields, base IDACPlayerBot) ----
class CDAC_ML_Bot : public DACMLBot::CDACMLBotBase {
public:
    void LoadFromKV3(DACMLBot::CKV3BotArchive* pArchive); // server.dll:0x2a2810 (329 B)
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0x2a25e0 (557 B). guess: name

    uint8_t m_unPlayerSlot;        // +0x10
    uint8_t m_unUnderlord;         // +0x11
    CUtlStringKV3 m_strPersonaName;// +0x18
    bool m_bPreviousVersion;       // +0x20
};
static_assert(offsetof(CDAC_ML_Bot, m_unPlayerSlot) == 0x10, "CDAC_ML_Bot::m_unPlayerSlot");
static_assert(offsetof(CDAC_ML_Bot, m_unUnderlord) == 0x11, "CDAC_ML_Bot::m_unUnderlord");
static_assert(offsetof(CDAC_ML_Bot, m_strPersonaName) == 0x18, "CDAC_ML_Bot::m_strPersonaName");
static_assert(offsetof(CDAC_ML_Bot, m_bPreviousVersion) == 0x20, "CDAC_ML_Bot::m_bPreviousVersion");
static_assert(sizeof(CDAC_ML_Bot) == 0x28, "CDAC_ML_Bot size");
