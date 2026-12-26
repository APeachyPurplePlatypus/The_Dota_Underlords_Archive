#pragma once
// src: RTTI (13 unique non-schema Source 2 RTTI classes with 0 /OPT:ICF collisions across all vtables:
//            CMLBotManager, CGCClientJobGetGCStatus, CTimeOfDayStaticKeyValues [2-DLL], CPathCostRecorder,
//            CNavSearchHexLattice, CNavBreadthFirstSearchLattice, CTEPhysicsProp [2-DLL], CTensorFlowSession,
//            CDACDialogVariableHandlers, CDACCameraManager, CDACCameraParamsBlenderKillerAndVictim,
//            CDynamicFaceOcclusionRendererObject, C_GameInstructor);
//      disasm 8 server.dll + 7 client.dll 52 B scalar deleting dtors (15 rows = 780 B), exact sizeof from mov edx, imm32.
// Canonical non-schema utility/engine scalar deleting destructor header (zero frozen-header edits, zero ODR).

#include "time_of_day_static_key_values.h"
#include "te_physics_prop.h"
#include <stddef.h>
#include <stdint.h>

class CMLBotManager {
public:
    CMLBotManager();
    virtual ~CMLBotManager();
    uint8_t m_OpaqueState[0x1a8 - 0x08]; // RULE-EXCEPTION: filler-member, opaque non-schema CMLBotManager state (sizeof 0x1a8 from server.dll:0x2a1360)
};
static_assert(sizeof(CMLBotManager) == 0x1a8, "CMLBotManager size");

class CGCClientJobGetGCStatus {
public:
    CGCClientJobGetGCStatus();
    virtual ~CGCClientJobGetGCStatus();
    uint8_t m_OpaqueState[0x148 - 0x08]; // RULE-EXCEPTION: filler-member, opaque non-schema CGCClientJobGetGCStatus state (sizeof 0x148 from server.dll:0x31fea0)
};
static_assert(sizeof(CGCClientJobGetGCStatus) == 0x148, "CGCClientJobGetGCStatus size");

class CPathCostRecorder {
public:
    CPathCostRecorder();
    virtual ~CPathCostRecorder();
    uint8_t m_OpaqueState[0x98 - 0x08]; // RULE-EXCEPTION: filler-member, opaque non-schema CPathCostRecorder state (sizeof 0x98 from server.dll:0x9eca50)
};
static_assert(sizeof(CPathCostRecorder) == 0x98, "CPathCostRecorder size");

class CNavSearchHexLattice {
public:
    CNavSearchHexLattice();
    virtual ~CNavSearchHexLattice();
    uint8_t m_OpaqueState[0x4168 - 0x08]; // RULE-EXCEPTION: filler-member, opaque non-schema CNavSearchHexLattice state (sizeof 0x4168 from server.dll:0xa3d1b0)
};
static_assert(sizeof(CNavSearchHexLattice) == 0x4168, "CNavSearchHexLattice size");

class CNavBreadthFirstSearchLattice {
public:
    CNavBreadthFirstSearchLattice();
    virtual ~CNavBreadthFirstSearchLattice();
    uint8_t m_OpaqueState[0x148 - 0x08]; // RULE-EXCEPTION: filler-member, opaque non-schema CNavBreadthFirstSearchLattice state (sizeof 0x148 from server.dll:0xa49dd0)
};
static_assert(sizeof(CNavBreadthFirstSearchLattice) == 0x148, "CNavBreadthFirstSearchLattice size");

class CTensorFlowSession {
public:
    CTensorFlowSession();
    virtual ~CTensorFlowSession();
    uint8_t m_OpaqueState[0xa8 - 0x08]; // RULE-EXCEPTION: filler-member, opaque non-schema CTensorFlowSession state (sizeof 0xa8 from server.dll:0xa6c6f0)
};
static_assert(sizeof(CTensorFlowSession) == 0xa8, "CTensorFlowSession size");

class CDACDialogVariableHandlers {
public:
    CDACDialogVariableHandlers();
    virtual ~CDACDialogVariableHandlers();
    uint8_t m_OpaqueState[0xd0 - 0x08]; // RULE-EXCEPTION: filler-member, opaque non-schema CDACDialogVariableHandlers state (sizeof 0xd0 from client.dll:0x0e5920)
};
static_assert(sizeof(CDACDialogVariableHandlers) == 0xd0, "CDACDialogVariableHandlers size");

class CDACCameraParamsBlenderKillerAndVictim {
public:
    CDACCameraParamsBlenderKillerAndVictim();
    virtual ~CDACCameraParamsBlenderKillerAndVictim();
    uint8_t m_OpaqueState[0xa8 - 0x08]; // RULE-EXCEPTION: filler-member, opaque non-schema CDACCameraParamsBlenderKillerAndVictim state (sizeof 0xa8 from client.dll:0x63e800)
};
static_assert(sizeof(CDACCameraParamsBlenderKillerAndVictim) == 0xa8, "CDACCameraParamsBlenderKillerAndVictim size");

class CDynamicFaceOcclusionRendererObject {
public:
    CDynamicFaceOcclusionRendererObject();
    virtual ~CDynamicFaceOcclusionRendererObject();
    uint8_t m_OpaqueState[0x460 - 0x08]; // RULE-EXCEPTION: filler-member, opaque non-schema CDynamicFaceOcclusionRendererObject state (sizeof 0x460 from client.dll:0x7d2060)
};
static_assert(sizeof(CDynamicFaceOcclusionRendererObject) == 0x460, "CDynamicFaceOcclusionRendererObject size");

#include "client_game_instructor.h"
