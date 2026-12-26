#pragma once
// src: RTTI (.?AVCLogicBranch@@); schema work/schemas/server.dll.json CLogicBranch (sizeof 0x4b0, base CLogicalEntity);
//      datadesc registration server.dll:0x88592f (str "InputSetValue" -> 0x885ea0, "InputSetValueTest" -> 0x885f90,
//      "InputToggle" -> 0x885fa0, "InputToggleTest" -> 0x886090, "InputTest" -> 0x8860b0);
//      Source SDK logicentities.cpp (CLogicBranch::UpdateValue -> server.dll:0x8860d0).

#include "w174_dac_entity_lookup.h"
#include "w176_entity_io.h"

// src: guess - server.dll:0xb1dda0, CEntitySystem I/O event queue dispatch (queues an input event on pTarget).
extern void AddEntityIOEvent(CEntitySystem* pEntitySystem, CEntityInstance* pTarget, const char* pszInput,
                             CEntityInstance* pActivator, CEntityInstance* pCaller, float flDelay, int nOutputID);

// src: guess - Source SDK logicentities.cpp LogicBranchFire_t (shipped fires outputs when 0).
enum LogicBranchFire_t {
    LOGIC_BRANCH_FIRE,
    LOGIC_BRANCH_NO_FIRE,
};

class CLogicBranch : public CLogicalEntity {
public:
    void InputSetValue(inputdata_t& inputdata);     // src: datadesc server.dll:0x885ea0 ("InputSetValue")
    void InputSetValueTest(inputdata_t& inputdata); // src: datadesc server.dll:0x885f90 ("InputSetValueTest")
    void InputToggle(inputdata_t& inputdata);       // src: datadesc server.dll:0x885fa0 ("InputToggle")
    void InputToggleTest(inputdata_t& inputdata);   // src: datadesc server.dll:0x886090 ("InputToggleTest")
    void InputTest(inputdata_t& inputdata);         // src: datadesc server.dll:0x8860b0 ("InputTest")
    // src: guess - Source SDK CLogicBranch::UpdateValue (server.dll:0x8860d0): updates m_bInValue, notifies
    //      m_Listeners with "_OnLogicBranchChanged", and optionally fires m_OnTrue / m_OnFalse.
    void UpdateValue(bool bNewValue, CBaseEntity* pActivator, LogicBranchFire_t eFire);

    bool m_bInValue;                              // +0x440
    CUtlVector<CHandle<CBaseEntity>> m_Listeners; // +0x448
    CEntityOutput m_OnTrue;                       // +0x460
    CEntityOutput m_OnFalse;                      // +0x488
};
static_assert(offsetof(CLogicBranch, m_bInValue) == 0x440, "CLogicBranch::m_bInValue");
static_assert(offsetof(CLogicBranch, m_Listeners) == 0x448, "CLogicBranch::m_Listeners");
static_assert(offsetof(CLogicBranch, m_OnTrue) == 0x460, "CLogicBranch::m_OnTrue");
static_assert(offsetof(CLogicBranch, m_OnFalse) == 0x488, "CLogicBranch::m_OnFalse");
static_assert(sizeof(CLogicBranch) == 0x4b0, "CLogicBranch size");
