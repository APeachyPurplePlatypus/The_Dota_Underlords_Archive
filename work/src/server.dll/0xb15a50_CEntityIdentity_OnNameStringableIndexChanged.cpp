// src: str "CEntityIdentity::SetEntityName called, but there is no entity name string table " (in callee 0xb15c10);
//      schema CEntityIdentity::m_nameStringableIndex (+0x14), m_name (+0x18), m_flags (+0x30), m_PathIndex (+0x3c);
//      server.dll:0xb15a50 / client.dll:0xa6abe0 (237 B x2);
//      guess: function name OnEntityNameStringableIndexChanged (network change callback for m_nameStringableIndex).
#define SOURCE2_UTLSYMBOLLARGE_LEGACY_AGGREGATE 1 // legacy: CUtlSymbolLarge out-param ABI matching engine_entity_script_p24.h
#include "source2/entity_identity_name_sync.h"

void OnEntityNameStringableIndexChanged(CEntityIdentity* pIdent, const void* pOldVal, const int32_t* pNewIndex) {
    (void)pOldVal;
    int32_t nIndex = *pNewIndex;
    if (nIndex == -1) {
        if (pIdent->m_name) {
            if ((pIdent->m_flags & 0x4800u) == 0) {
                UnlinkEntityIdentityName(g_pEntitySystemNames, pIdent);
                pIdent->m_name = nullptr;
                LinkEntityIdentityName(g_pEntitySystemNames, pIdent);
            } else {
                pIdent->m_name = nullptr;
            }
            if (g_bNetworkEntityNames) {
                reinterpret_cast<CEntityIdentityNameIndexVar*>(&pIdent->m_nameStringableIndex)->Set(-1);
            }
        }
        return;
    }
    const char* pszName = "";
    if (g_pEntityNameStringTable) {
        pszName = g_pEntityNameStringTable->GetString(nIndex, nullptr);
    }
    CUtlSymbolLarge sym;
    g_pEntitySystemNames->AllocSymbol(&sym, pszName);
    CUtlSymbolLarge symCopy = sym;
    SetEntityIdentityNameSymbol(pIdent, &symCopy, false);
}
