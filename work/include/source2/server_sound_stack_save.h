#pragma once
// src: RTTI (.?AVCSoundStackSave@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CSoundStackSave 0x448 [1 field], base CLogicalEntity 0x440);
//      reads server_entities.h, isoundopsystem.h, csave_block_ops.h, crestore_g11.h, tier1/kv3_context.h read-only.
// Standalone Source 2 server CSoundStackSave header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#endif
#include "interfaces/isoundopsystem.h"
#include "csave_block_ops.h"
#include "crestore_g11.h"
#include "tier1/kv3_context.h"

extern const CKV3FormatInfo g_KV3Encoding_Binary; // src: server.dll:0x11f30c0
extern const CKV3FormatInfo g_KV3Format_Generic;  // src: server.dll:0x11ef340
extern int LOG_SERVER;                            // src: server.dll:0x127ebec

bool SaveKV3(const CKV3FormatInfo& encoding, const CKV3FormatInfo& format, const KeyValues3* pKV,
             CUtlString* pError, CUtlBuffer* pOutput); // src: server.dll:0xb62050
bool LoadKV3(KeyValues3* pKV, CUtlString* pError, CUtlBuffer* pInput,
             const CKV3FormatInfo& format, const char* pszName); // src: server.dll:0xb60d50

extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity,
                                                       const char* pMessageFormat, ...); // src: imp:tier0.dll!LoggingSystem_Log

// ---- CSoundStackSave (schema server.dll.json: sizeof 0x448, 1 field, base CLogicalEntity 0x440) ----
class CSoundStackSave : public CLogicalEntity {
public:
    int Save(ISaveFull& save);               // server.dll:0x959d70 (564 B, 3 chunks)
    int Restore(IRestoreDataReader& restore); // server.dll:0x959fb0 (571 B, 3 chunks)

    CUtlSymbolLarge m_iszStackName;          // +0x440
};
static_assert(offsetof(CSoundStackSave, m_iszStackName) == 0x440, "CSoundStackSave::m_iszStackName");
static_assert(sizeof(CSoundStackSave) == 0x448, "CSoundStackSave size");
