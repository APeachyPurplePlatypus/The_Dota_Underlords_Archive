#pragma once
// src: RTTI .?AVCLogicBranch@@; schema work/schemas/server.dll.json CLogicBranch (sizeof 0x4b0, base CLogicalEntity);
//      datadesc registration server.dll:0x88592f (str "InputSetValue" -> 0x885ea0, "InputSetValueTest",
//      "InputToggle", "InputToggleTest", "InputTest").
// Same class declaration as include/w185_logic_branch.h (do not include both); this one adds the input handler
// and the out-of-line value update. Input argument type from include/w176_entity_io.h (typed variant payload).

#include "w174_dac_entity_lookup.h"
#include "w176_entity_io.h"

// CEntitySystem I/O event queue entry point (server.dll:0xb1dda0): target, input name, activator, caller,
// delay, output id (same declaration as include/w185_logic_branch.h).
extern void FUN_b1dda0(CEntitySystem* pEntitySystem, CEntityInstance* pTarget, const char* pszInput,
                       CEntityInstance* pActivator, CEntityInstance* pCaller, float flDelay, int nOutputID);

// guess: Source SDK logicentities.cpp names (shipped fires the outputs when the argument is 0).
enum LogicBranchFire_t {
    LOGIC_BRANCH_FIRE,
    LOGIC_BRANCH_NO_FIRE,
};

class CLogicBranch : public CLogicalEntity {
public:
    void InputSetValue(inputdata_t& inputdata); // server.dll:0x885ea0 (datadesc "InputSetValue")
    // server.dll:0x8860d0: stores a new value, notifies the listeners when it changed, optionally fires
    // m_OnTrue / m_OnFalse (SDK name UpdateValue).
    void FUN_8860d0(bool bNewValue, CBaseEntity* pActivator, LogicBranchFire_t eFire);

    bool m_bInValue;                              // +0x440
    CUtlVector<CHandle<CBaseEntity>> m_Listeners; // +0x448 (logic_branch_listener entities watching this branch)
    CEntityOutput m_OnTrue;                       // +0x460
    CEntityOutput m_OnFalse;                      // +0x488
};
static_assert(offsetof(CLogicBranch, m_bInValue) == 0x440, "CLogicBranch::m_bInValue");
static_assert(offsetof(CLogicBranch, m_Listeners) == 0x448, "CLogicBranch::m_Listeners");
static_assert(offsetof(CLogicBranch, m_OnTrue) == 0x460, "CLogicBranch::m_OnTrue");
static_assert(offsetof(CLogicBranch, m_OnFalse) == 0x488, "CLogicBranch::m_OnFalse");
static_assert(sizeof(CLogicBranch) == 0x4b0, "CLogicBranch size");
