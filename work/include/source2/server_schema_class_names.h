#pragma once
// src: schema (work/schemas/server.dll.json: IDACPlayerBot, CDAC_Talent, CDACGameMode,
//              CDACPlayerHealth, CDACPlayerWinsLosses, CDACPlayerItemSlots, CDACPlayerLevel);
//      imp (tier0.dll!_V_strncpy);
//      reads schemalib_p20.h read-only (canonical CSchemaClassInfo, 0 shadow structs).
//      disasm server.dll:0x0c5f20, 0x0c68a0, 0x1fcf40, 0x1fcfa0, 0x1fd000, 0x1fd060, 0x1fd0c0 (7x 81 B).
// Standalone Source 2 server polymorphic schema class-name formatter callbacks header.

#include <stddef.h>
#include <stdint.h>

#include "source2/schemalib_p20.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLenInChars); // src: imp:tier0.dll!_V_strncpy
}

namespace ServerSchemaClassNameDetail {

CSchemaClassInfo* GetSchemaBaseBinding(void* pBindingToken);                                  // src: server.dll:0xbd9e10
CSchemaClassInfo* ResolveSchemaDerivedBinding(CSchemaClassInfo* pBase, const void* pObject);  // src: server.dll:0xbd9c00

extern uint64_t g_SchemaToken_IDACPlayerBot;         // src: server.dll:0x114f940
extern uint64_t g_SchemaToken_CDAC_Talent;           // src: server.dll:0x113c7f0
extern uint64_t g_SchemaToken_CDACGameMode;          // src: server.dll:0x1140840
extern uint64_t g_SchemaToken_CDACPlayerHealth;      // src: server.dll:0x113d270
extern uint64_t g_SchemaToken_CDACPlayerWinsLosses;  // src: server.dll:0x113d170
extern uint64_t g_SchemaToken_CDACPlayerItemSlots;   // src: server.dll:0x113d0d0
extern uint64_t g_SchemaToken_CDACPlayerLevel;       // src: server.dll:0x113d010

} // namespace ServerSchemaClassNameDetail

bool FormatSchemaClassName_IDACPlayerBot(const void* pObj, char* pszOut, int nUnused, ...);        // server.dll:0x0c5f20 (81 B)
bool FormatSchemaClassName_CDAC_Talent(const void* pObj, char* pszOut, int nUnused, ...);          // server.dll:0x0c68a0 (81 B)
bool FormatSchemaClassName_CDACGameMode(const void* pObj, char* pszOut, int nUnused, ...);         // server.dll:0x1fcf40 (81 B)
bool FormatSchemaClassName_CDACPlayerHealth(const void* pObj, char* pszOut, int nUnused, ...);     // server.dll:0x1fcfa0 (81 B)
bool FormatSchemaClassName_CDACPlayerWinsLosses(const void* pObj, char* pszOut, int nUnused, ...); // server.dll:0x1fd000 (81 B)
bool FormatSchemaClassName_CDACPlayerItemSlots(const void* pObj, char* pszOut, int nUnused, ...);  // server.dll:0x1fd060 (81 B)
bool FormatSchemaClassName_CDACPlayerLevel(const void* pObj, char* pszOut, int nUnused, ...);      // server.dll:0x1fd0c0 (81 B)
