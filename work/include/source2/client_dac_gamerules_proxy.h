#pragma once
// src: RTTI .?AVC_GameRulesProxy@@, .?AVC_DACGameRulesProxy@@; schema (C_GameRulesProxy sizeof 0x4d8, no fields;
//      C_DACGameRulesProxy sizeof 0x4e0, m_pGameRules: pointer to C_SingleplayRules per the registered field type);
//      schema class ops client.dll:0x69bae0 (the constructor copies g_pGameRules).
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_game_rules.h"

class ISchemaSystemTypeScope;

// src: RTTI .?AVC_SingleplayRules@@ (base of the DAC game rules; declared for the field type only)
class C_SingleplayRules : public C_GameRules {
};

class C_GameRulesProxy : public C_BaseEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
};
static_assert(sizeof(C_GameRulesProxy) == 0x4d8, "C_GameRulesProxy size");

class C_DACGameRulesProxy : public C_GameRulesProxy {
public:
    C_DACGameRulesProxy() { m_pGameRules = static_cast<C_SingleplayRules*>(g_pGameRules); }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)

    C_SingleplayRules* m_pGameRules; // +0x04d8
};
static_assert(offsetof(C_DACGameRulesProxy, m_pGameRules) == 0x4d8, "C_DACGameRulesProxy::m_pGameRules");
static_assert(sizeof(C_DACGameRulesProxy) == 0x4e0, "C_DACGameRulesProxy size");
