#pragma once
// src: RTTI .?AVCLogicBranchList@@; schema work/schemas/server.dll.json CLogicBranchList (sizeof 0x558, base CLogicalEntity).
// Own header (no shared declaration of CLogicBranchList); CLogicBranch comes from w185_logic_branch.h.

#include "w185_logic_branch.h"
#include "../../../include/source2/server_trigger.h"

extern "C" {
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);
}

class CLogicBranchList : public CLogicalEntity {
public:
    // Listener states of the watched logic_branch entities (m_eLastState).
    enum LogicBranchListenerLastState_t {
        LOGIC_BRANCH_LISTENER_NOT_INIT = 0,
        LOGIC_BRANCH_LISTENER_ALL_TRUE,
        LOGIC_BRANCH_LISTENER_ALL_FALSE,
        LOGIC_BRANCH_LISTENER_MIXED,
    };

    void Activate(int nActivateType) override; // server.dll:0x888c70 (680 B, slot 9)
    int32_t DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags); // server.dll:0x8892d0
    void Input_OnLogicBranchRemoved(inputdata_t& inputdata); // server.dll:0x888f20 (382 B, data description 0x888780)
    void DoTest(CBaseEntity* pActivator); // server.dll:0x8890d0; src: public Source SDK logicentities.cpp

    CUtlSymbolLarge m_nLogicBranchNames[16];             // +0x440 (Branch01..Branch16 keyvalues)
    CUtlVector<CHandle<CBaseEntity>> m_LogicBranchList; // +0x4c0
    LogicBranchListenerLastState_t m_eLastState;         // +0x4d8
    CEntityOutput m_OnAllTrue;                           // +0x4e0
    CEntityOutput m_OnAllFalse;                          // +0x508
    CEntityOutput m_OnMixed;                             // +0x530
};
static_assert(offsetof(CLogicBranchList, m_LogicBranchList) == 0x4c0, "CLogicBranchList::m_LogicBranchList");
static_assert(offsetof(CLogicBranchList, m_eLastState) == 0x4d8, "CLogicBranchList::m_eLastState");
static_assert(offsetof(CLogicBranchList, m_OnMixed) == 0x530, "CLogicBranchList::m_OnMixed");
static_assert(sizeof(CLogicBranchList) == 0x558, "CLogicBranchList size");
