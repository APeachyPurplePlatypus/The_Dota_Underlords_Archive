// src: RTTI (.?AVCTrackedControllerManager@@);
//      disasm client.dll:0x8a07c0 (67 B, sizeof 0x83c0, exact-refs).
// Canonical recipe: area=unattributed (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tracked_controller_manager.h"

CTrackedControllerManager::CTrackedControllerManager() = default;
