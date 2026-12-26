// src: RTTI (.?AVCEconItemSchema@@); public SDK 2013 econ_item_schema.h;
//      disasm client.dll:0x9003e0 (184 B), server.dll twin.
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE

#include "source2/tier1_containers.h"

// src: client.dll:0x900439 signed 64-bit comparison (cmp / jge / jle) on CUtlSymbolLarge keys in CUtlMap
inline bool operator<(const CUtlSymbolLarge& lhs, const CUtlSymbolLarge& rhs) {
    return reinterpret_cast<intptr_t>(lhs.m_pString) < reinterpret_cast<intptr_t>(rhs.m_pString);
}

#include "source2/econ_item_schema.h"
#include "source2/tier1/utlsymbollarge.h"

extern CUtlSymbolTableLarge* g_pEconSymbolTable; // src: client.dll:0x118fcc0

// client.dll:0x9003e0 (184 B)
KeyValues* CEconItemSchema::FindDefinitionPrefabByName(const char* pszPrefabName) const {
    CUtlSymbolLarge sym = g_pEconSymbolTable->AddString(pszPrefabName);
    int idx = m_mapPrefabs.Find(sym);
    if (m_mapPrefabs.IsValidIndex(idx)) {
        return m_mapPrefabs.Element(idx);
    }
    return nullptr;
}
