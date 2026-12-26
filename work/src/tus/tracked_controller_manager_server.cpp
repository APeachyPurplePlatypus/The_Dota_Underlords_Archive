// src: RTTI (.?AVCTrackedControllerManager@@);
//      disasm server.dll:0x96dd70 (67 B, sizeof 0x50, exact-refs).
// Canonical recipe: area=unattributed (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tracked_controller_manager.h"

CTrackedControllerManager::CTrackedControllerManager() = default;
