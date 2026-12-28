// src: RTTI .?AVCEconItemSchema@@ (vtable server.dll:0xda8b80 slot 38, client.dll:0xe42940 slot 38);
//      public SDK 2013 game/shared/econ/econ_item_schema.cpp CEconItemSchema::GetItemDefinitionByName.
// server.dll:0x9bc800 / client.dll:0x914ee0 (99 B).
// Recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)

#include "source2/econ_item_schema.h"
#include "source2/tier1/utlsymbollarge.h"

extern CUtlSymbolTableLarge* g_pEconSymbolTable;

CEconItemDefinition* CEconItemSchema::GetItemDefinitionByName(const char* pszDefName) const {
    if (GetResetCount() <= 1 || !pszDefName || !pszDefName[0]) {
        return nullptr;
    }

    const CEconSchemaSymbol sName(g_pEconSymbolTable->AddString(pszDefName));
    return FindItemDefinitionByName(CUtlSymbolLarge(sName.m_pString));
}
