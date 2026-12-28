#pragma once
// src: RTTI (.?AVCLogicBranch@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CLogicBranch 0x4b0 [4 fields], base CLogicalEntity);
//      str ("Branch value: %s", "TRUE", "FALSE");
//      imp (tier0.dll!V_snprintf);
//      reads server_trigger.h read-only.
// Standalone Source 2 server CLogicBranch header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"

extern "C" {
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);
}
__declspec(dllimport) void DevWarning(const char* pMsg, ...);

namespace LogicBranchDetail {
const char* EntityIdentityGetDebugName(CEntityIdentity* pIdentity); // src: server.dll:0xb155d0
} // namespace LogicBranchDetail

// ---- CLogicBranch (schema server.dll.json: sizeof 0x4b0, 4 fields, base CLogicalEntity) ----
class CLogicBranch : public CLogicalEntity {
public:
    int32_t DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags); // server.dll:0x886460 (190 B)
    void AddListener(CBaseEntity* pListener);                              // server.dll:0x886230

    bool m_bInValue;              // +0x440
    uint8_t m_nAlign441[7];       // +0x441..+0x448
    CUtlVectorRaw m_Listeners;    // +0x448..+0x460
    CEntityOutput m_OnTrue;       // +0x460..+0x488
    CEntityOutput m_OnFalse;      // +0x488..+0x4b0
};
static_assert(offsetof(CLogicBranch, m_bInValue) == 0x440, "CLogicBranch::m_bInValue");
static_assert(offsetof(CLogicBranch, m_Listeners) == 0x448, "CLogicBranch::m_Listeners");
static_assert(offsetof(CLogicBranch, m_OnTrue) == 0x460, "CLogicBranch::m_OnTrue");
static_assert(offsetof(CLogicBranch, m_OnFalse) == 0x488, "CLogicBranch::m_OnFalse");
static_assert(sizeof(CLogicBranch) == 0x4b0, "CLogicBranch size");

// ---- CLogicBranchList (schema server.dll.json: sizeof 0x558, 6 fields, base CLogicalEntity) ----
class CLogicBranchList : public CLogicalEntity {
public:
    enum LogicBranchListenerLastState_t {
        LOGIC_BRANCH_LISTENER_NOT_INIT = 0,
        LOGIC_BRANCH_LISTENER_ALL_TRUE,
        LOGIC_BRANCH_LISTENER_ALL_FALSE,
        LOGIC_BRANCH_LISTENER_MIXED,
    };

    void Activate(int nActivateType) override; // slot 9; server.dll:0x888c70 (680 B)

    CUtlSymbolLarge m_nLogicBranchNames[16];            // +0x440
    CUtlVector<CHandle<CBaseEntity>> m_LogicBranchList; // +0x4c0
    LogicBranchListenerLastState_t m_eLastState;        // +0x4d8
    CEntityOutput m_OnAllTrue;                          // +0x4e0
    CEntityOutput m_OnAllFalse;                         // +0x508
    CEntityOutput m_OnMixed;                            // +0x530
};
static_assert(offsetof(CLogicBranchList, m_nLogicBranchNames) == 0x440, "CLogicBranchList::m_nLogicBranchNames");
static_assert(offsetof(CLogicBranchList, m_LogicBranchList) == 0x4c0, "CLogicBranchList::m_LogicBranchList");
static_assert(offsetof(CLogicBranchList, m_eLastState) == 0x4d8, "CLogicBranchList::m_eLastState");
static_assert(offsetof(CLogicBranchList, m_OnAllTrue) == 0x4e0, "CLogicBranchList::m_OnAllTrue");
static_assert(offsetof(CLogicBranchList, m_OnAllFalse) == 0x508, "CLogicBranchList::m_OnAllFalse");
static_assert(offsetof(CLogicBranchList, m_OnMixed) == 0x530, "CLogicBranchList::m_OnMixed");
static_assert(sizeof(CLogicBranchList) == 0x558, "CLogicBranchList size");
