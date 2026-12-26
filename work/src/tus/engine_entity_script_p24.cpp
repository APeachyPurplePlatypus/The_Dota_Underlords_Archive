// src: imp:tier0.dll!g_pMemAlloc;
//      verified against server.dll:0xb17a60, 0xb299e0, 0xb3c000, 0xb1fe70 &
//                       client.dll:0xa668f0, 0xa57610, 0xa6d7b0, 0xa4df50.
// Canonical recipe: 14.29.30037 --profile valve -- /Iwork/include.

#define SOURCE2_UTLSYMBOLLARGE_LEGACY_AGGREGATE 1 // legacy: CUtlSymbolLarge locals filled through out-parameters (work/notes/legacy-header-users.md)
#include <string.h>
#include "source2/engine_entity_script_p24.h"

// 1. CEntityInstanceSaveOps::FireOutputByName (server:0xb17a60 / client:0xa668f0, 108 B x2)
void CEntityInstanceSaveOps::FireOutputByName(
    const char* pszName, void* pActivator, void* pCaller, void* pVariant, int32_t nDelay) {
    CUtlSymbolLarge sym;
    AllocEntityNameSymbol(g_pEntitySystem, &sym, pszName);
    CUtlSymbolLarge symCopy = sym;
    DispatchEntityIdentityOutput(m_pEntity, &symCopy, pActivator, pCaller, pVariant, nDelay);
}

// 2. AllocEntityPooledSymbol (server:0xb299e0 / client:0xa57610, 92 B x2)
CUtlSymbolLarge* AllocEntityPooledSymbol(CUtlSymbolLarge* pOut, const char* pszStr) {
    CEntitySystem* pSys = g_pEntitySystem;
    if (pszStr && pszStr[0] == '\0') {
        pOut->m_pString = nullptr;
        return pOut;
    }
    int32_t nLen = pszStr ? static_cast<int32_t>(strlen(pszStr)) : 0;
    AddEntitySymbolString(&pSys->m_SymbolTable, pOut, pszStr, nLen);
    return pOut;
}

// 3. CScriptScopeState::LookupScriptEntityMember (server:0xb3c000 / client:0xa6d7b0, 104 B x2)
bool CScriptScopeState::LookupScriptEntityMember(const CUtlSymbolLarge* pSym, void* pOutHandle) const {
    if (!g_pEntityScriptVM || !m_hScriptInstance) {
        return false;
    }
    void* hInst = m_hScriptInstance;
    const char* pszName = pSym->m_pString ? pSym->m_pString : "";
    bool bFound;
    QueryScriptEntityMember(&g_ScriptEntityManager, &bFound, &pszName, &hInst, &pOutHandle);
    return bFound;
}

// 4. CEntitySystemSymbolOps::AllocSymbol (server:0xb1fe70 / client:0xa4df50, 86 B x2)
CUtlSymbolLarge* CEntitySystemSymbolOps::AllocSymbol(CUtlSymbolLarge* pOut, const char* pszStr) {
    if (pszStr && pszStr[0] == '\0') {
        pOut->m_pString = nullptr;
        return pOut;
    }
    int32_t nLen = pszStr ? static_cast<int32_t>(strlen(pszStr)) : 0;
    AddEntitySymbolString(&m_SymbolTable, pOut, pszStr, nLen);
    return pOut;
}
