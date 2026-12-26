// src: RTTI (13 unique non-schema Source 2 RTTI classes -> 15 legacy 52 B scalar deleting dtors:
//            8 server.dll + 7 client.dll = 780 B, including 2-DLL CTimeOfDayStaticKeyValues & CTEPhysicsProp).
// Canonical recipe: area=game/engine (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/utility_scalar_dtors.h"
#include "source2/client_dac_camera_manager.h"

CMLBotManager::CMLBotManager() = default;
CGCClientJobGetGCStatus::CGCClientJobGetGCStatus() = default;
CTimeOfDayStaticKeyValues::CTimeOfDayStaticKeyValues() = default;
CPathCostRecorder::CPathCostRecorder() = default;
CNavSearchHexLattice::CNavSearchHexLattice() = default;
CNavBreadthFirstSearchLattice::CNavBreadthFirstSearchLattice() = default;
CTEPhysicsProp::CTEPhysicsProp() = default;
CTensorFlowSession::CTensorFlowSession() = default;
CDACDialogVariableHandlers::CDACDialogVariableHandlers() = default;
CDACCameraManager::CDACCameraManager() = default;
CDACCameraParamsBlenderKillerAndVictim::CDACCameraParamsBlenderKillerAndVictim() = default;
CDynamicFaceOcclusionRendererObject::CDynamicFaceOcclusionRendererObject() = default;
C_GameInstructor::C_GameInstructor() = default;
