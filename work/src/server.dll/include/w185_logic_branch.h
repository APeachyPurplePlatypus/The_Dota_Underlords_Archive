#pragma once
// src: RTTI .?AVCLogicBranch@@; schema work/schemas/server.dll.json CLogicBranch (sizeof 0x4b0, base CLogicalEntity).
// Own header: the shared server_logic_branch.h types m_Listeners as a raw vector and has no UpdateOnRemove
// (request logged in work/notes/FOR_AGY.md). Do not include both headers in one translation unit.

#include "w174_dac_entity_lookup.h"
#include "entity_update_on_remove.h"

// CEntitySystem I/O event queue entry point (server.dll:0xb1dda0): target, input name, activator, caller,
// delay, output id; the input name is interned through the entity system's symbol table (+0x1e70).
extern void FUN_b1dda0(CEntitySystem* pEntitySystem, CEntityInstance* pTarget, const char* pszInput,
                       CEntityInstance* pActivator, CEntityInstance* pCaller, float flDelay, int nOutputID);

class CLogicBranch : public CLogicalEntity {
public:
    void AddLogicBranchListener(CBaseEntity* pEntity); // server.dll:0x886230 (558 B); public Source SDK logicentities.h
    void UpdateOnRemove(); // server.dll:0x885dc0

    bool m_bInValue;                              // +0x440
    CUtlVector<CHandle<CBaseEntity>> m_Listeners; // +0x448 (logic_branch_listener entities watching this branch)
    CEntityOutput m_OnTrue;                       // +0x460
    CEntityOutput m_OnFalse;                      // +0x488
};
static_assert(offsetof(CLogicBranch, m_bInValue) == 0x440, "CLogicBranch::m_bInValue");
static_assert(offsetof(CLogicBranch, m_Listeners) == 0x448, "CLogicBranch::m_Listeners");
static_assert(offsetof(CLogicBranch, m_OnTrue) == 0x460, "CLogicBranch::m_OnTrue");
static_assert(sizeof(CLogicBranch) == 0x4b0, "CLogicBranch size");
