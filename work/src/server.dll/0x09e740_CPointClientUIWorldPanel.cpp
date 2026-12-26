// src: RTTI (.?AVCPointClientUIWorldPanel@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_point_clientui_world_panel.h);
//      imp (tier0.dll!g_pMemAlloc);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPointClientUIWorldPanel destructor (1 RVA / 192 B):
//   scalar_deleting_dtor (0x09e740, 192 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_point_clientui_world_panel.h"

// server.dll:0x09e740 (scalar deleting dtor, 192 B)
CPointClientUIWorldPanel::~CPointClientUIWorldPanel() = default;
