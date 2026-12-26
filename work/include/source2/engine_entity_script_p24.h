#pragma once
// src: imp:tier0.dll!g_pMemAlloc;
//      verified against server.dll:0xb17a60, 0xb299e0, 0xb3c000, 0xb1fe70 &
//                       client.dll:0xa668f0, 0xa57610, 0xa6d7b0, 0xa4df50.
// Standalone Source 2 paired entity-system, entity-slot-vector & VScript instance scope header
// (reads frozen entity_common.h, engine_entityio_p23.h 100% read-only;
//  zero frozen-header edits, zero pad virtuals, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/engine_entityio_p23.h"

extern void DispatchEntityIdentityOutput(CEntityIdentity* pIdent, const CUtlSymbolLarge* pName, void* pActivator, void* pCaller, void* pVariant, int32_t nDelay); // src: server.dll:0xb14d20

class CEntityInstanceSaveOps : public CEntityInstance {
public:
    void FireOutputByName(const char* pszName, void* pActivator, void* pCaller, void* pVariant, int32_t nDelay); // 108 B x2
};
static_assert(sizeof(CEntityInstanceSaveOps) == sizeof(CEntityInstance), "CEntityInstanceSaveOps size");

extern void AddEntitySymbolString(CUtlSymbolTableLargeStorage* pSymTab, CUtlSymbolLarge* pOut, const char* pszStr, int32_t nLen); // src: server.dll:0xb1ed60
CUtlSymbolLarge* AllocEntityPooledSymbol(CUtlSymbolLarge* pOut, const char* pszStr); // 92 B x2

struct CScriptScopeState {
    void* m_pContext;        // +0x00
    void* m_hScriptInstance; // +0x08

    bool LookupScriptEntityMember(const CUtlSymbolLarge* pSym, void* pOutHandle) const; // 104 B x2
};
static_assert(offsetof(CScriptScopeState, m_hScriptInstance) == 0x08, "CScriptScopeState::m_hScriptInstance");

extern uint8_t g_ScriptEntityManager; // src: server.dll:0x1253aa0
extern void QueryScriptEntityMember(void* pMgr, bool* pOutOk, const char** ppName, void** phInst, void** ppOutHandle); // src: server.dll:0xb3acc0

class CEntitySystemSymbolOps : public CEntitySystem {
public:
    CUtlSymbolLarge* AllocSymbol(CUtlSymbolLarge* pOut, const char* pszStr); // 86 B x2
};
static_assert(sizeof(CEntitySystemSymbolOps) == sizeof(CEntitySystem), "CEntitySystemSymbolOps size");
