#pragma once
// The database of all rules and responses that the response scripts of the game define.
// src: public Source SDK 2013 responserules/runtime/response_system.h (names, member order). Its class name is not stored in the
//      modules: the objects come from ResponseRulesCache001 (server.dll:0x6eb1fe).
#include "response_types_internal.h"
#include "tier1/utldict.h"

class CResponseSystem {
public:
    void Clear();               // server.dll:0xbd7250, client.dll:0xbf4bf0
    void ResetResponseGroups(); // server.dll:0xbd7a60

    struct Enumeration {
        float value;
    };

    void* m_pVTable;                                 // +0x00
    void* m_pRefCountedVTable;                       // +0x08 guess: name; second base with a release function, server.dll:0x6eb1b3
    int32_t m_nRefCount;                             // +0x10 guess: name; server.dll:0x6eb1a9
    CUtlDict<ResponseGroup*, short> m_Responses;     // +0x18
    CUtlDict<Criteria, short> m_Criteria;            // +0x40
    uint8_t m_Opaque68[0x58];                        // +0x68 // RULE-EXCEPTION: filler-member, not read by a recorded function
    ResponseRulePartition m_RulePartitions;          // +0xc0
    CUtlDict<Enumeration, short> m_Enumerations;     // +0x50c0
};
static_assert(offsetof(CResponseSystem, m_Criteria) == 0x40, "CResponseSystem::m_Criteria");
static_assert(offsetof(CResponseSystem, m_RulePartitions) == 0xc0, "CResponseSystem::m_RulePartitions");
static_assert(offsetof(CResponseSystem, m_Enumerations) == 0x50c0, "CResponseSystem::m_Enumerations");
