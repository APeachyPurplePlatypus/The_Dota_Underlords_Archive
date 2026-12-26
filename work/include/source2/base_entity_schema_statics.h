#pragma once
// The schema's static field table of CBaseEntity (server.dll:0x11f4c60, 7 entries, complete and in shipped order). The class info of
// CBaseEntity points at it (0x1166570). src: the names are the shipped strings; bool and int are the built-in type numbers 12 and 6.
// The table takes the addresses of these seven members. A link-time build must know that: without it the loads after a store to
// s_bAbsQueriesValid are moved in front of the store (work/notes/link-globals-alias-ab2.md).
// Include it in one source of a program only: it defines the table. The members are written as globals, because server_entities.h does not
// declare them.
#include <stdint.h>

#include "source2/schemasystem/schema_class_binding.h"

class CBasePlayer;

extern bool sm_bAccurateTriggerBboxChecks;     // src: server.dll:0x1156478
extern bool sm_bDisableTouchFuncs;             // src: server.dll:0x12b4078
extern bool m_bAllowPrecache;                  // src: server.dll:0x12a7d4c
extern bool s_bAbsQueriesValid;                // src: server.dll:0x118d1f0
extern bool s_bPreventingSetAnimRunAnimEvents; // src: server.dll:0x12b4068
extern int m_nPredictionRandomSeed;            // src: server.dll:0x118d1b0
extern CBasePlayer* m_pPredictionPlayer;       // src: server.dll:0x12b4070

// guess: name. The type column holds the number of a type until the schema system has replaced it.
SchemaStaticFieldData_t s_CBaseEntityStaticFields[] = { // server.dll:0x11f4c60
    { "sm_bAccurateTriggerBboxChecks", reinterpret_cast<CSchemaType*>(0xf00000000000000cull), &sm_bAccurateTriggerBboxChecks, 0, nullptr },
    { "sm_bDisableTouchFuncs", reinterpret_cast<CSchemaType*>(0xf00000000000000cull), &sm_bDisableTouchFuncs, 0, nullptr },
    { "m_bAllowPrecache", reinterpret_cast<CSchemaType*>(0xf00000000000000cull), &m_bAllowPrecache, 0, nullptr },
    { "s_bAbsQueriesValid", reinterpret_cast<CSchemaType*>(0xf00000000000000cull), &s_bAbsQueriesValid, 0, nullptr },
    { "s_bPreventingSetAnimRunAnimEvents", reinterpret_cast<CSchemaType*>(0xf00000000000000cull), &s_bPreventingSetAnimRunAnimEvents, 0, nullptr },
    { "m_nPredictionRandomSeed", reinterpret_cast<CSchemaType*>(0xf000000000000006ull), &m_nPredictionRandomSeed, 0, nullptr },
    { "m_pPredictionPlayer", reinterpret_cast<CSchemaType*>(0xf00000000000008aull), &m_pPredictionPlayer, 0, nullptr },
};
