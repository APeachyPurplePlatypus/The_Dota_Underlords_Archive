// src: server.dll:0xb299e0 / client.dll:0xa57610 (92 B x2). The game string pool entry point every string-valued input
//      handler calls with the text of its value (Source SDK 2013 `string_t AllocPooledString(const char*)`; public
//      Source 2 SDK entity2/entitysystem.h `CUtlSymbolLarge CEntitySystem::AllocPooledString(const char* pString)` is
//      the member it forwards to, expanded here: empty text gives the null symbol, anything else goes to the entity
//      system's symbol table with its length). The result comes back through the hidden pointer in rcx.
#include <string.h>
#include "source2/engine_entity_script_p24.h"

// server.dll:0xb299e0 / client.dll:0xa57610
CUtlSymbolLarge AllocPooledString(const char* pszValue) {
    CEntitySystem* pSys = g_pEntitySystem;
    if (pszValue && pszValue[0] == '\0') {
        return CUtlSymbolLarge();
    }
    return pSys->m_SymbolTable.AddString(pszValue, pszValue ? static_cast<int32_t>(strlen(pszValue)) : 0);
}
