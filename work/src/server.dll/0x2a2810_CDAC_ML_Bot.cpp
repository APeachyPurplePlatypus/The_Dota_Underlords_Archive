// src: RTTI (.?AVCDAC_ML_Bot@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_ml_bot.h);
//      str ("m_unPlayerSlot", "m_unUnderlord", "m_strPersonaName", "m_bPreviousVersion");
//      reads tier1/kv3.h read-only.
// Reconstructed Source 2 server CDAC_ML_Bot method (1 RVA / 329 B):
//   LoadFromKV3 (0x2a2810, 329 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, /Iwork/include, zero /d2).

#include "source2/server_dac_ml_bot.h"

// server.dll:0x2a2810 (329 B)
void CDAC_ML_Bot::LoadFromKV3(DACMLBot::CKV3BotArchive* pArchive) {
    int32_t nBucket = 0;
    pArchive->ReadUint8(CKV3MemberName(0x0865eaa4u, "m_unPlayerSlot"), &m_unPlayerSlot, &nBucket);
    pArchive->ReadUint8(CKV3MemberName(0xa0dba153u, "m_unUnderlord"), &m_unUnderlord, &nBucket);
    KeyValues3* pNameKV = pArchive->m_pRootKV->FindMember(CKV3MemberName(0x4bd19b05u, "m_strPersonaName"), &nBucket);
    if (pNameKV) {
        DACMLBot::KV3_ReadString(pNameKV, &m_strPersonaName);
    } else {
        KeyValues3 fallback(1);
        DACMLBot::KV3_ReadString(&fallback, &m_strPersonaName);
    }
    KeyValues3* pPrevKV = pArchive->m_pRootKV->FindMember(CKV3MemberName(0xf5d90204u, "m_bPreviousVersion"), &nBucket);
    if (pPrevKV) {
        m_bPreviousVersion = DACMLBot::KV3_ReadBool(pPrevKV);
    } else {
        KeyValues3 fallback(1);
        m_bPreviousVersion = DACMLBot::KV3_ReadBool(&fallback);
    }
}
