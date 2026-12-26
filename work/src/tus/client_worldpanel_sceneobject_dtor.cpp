// game/client/panorama_world_panel.cpp (client build)
// src: RTTI (.?AVCPanoramaWorldPanelSceneObject@@ vtable client.dll:0xd080a8 slot 0 = 0x078b10,
//            .?AVCBasePanelSceneObject@@ vtable client.dll:0xd080c8 slot 0 = 0x078bf0,
//            .?AVCSceneObject@@ vtable client.dll:0xd080f8, .?AVIGenericInterface@@ vtable client.dll:0xd080e8,
//            .?AVCPanoramaWorldPanel_CPanoramaProceduralLayer@@ vtable client.dll:0xd08148,
//            .?AVIProceduralLayerRenderer@@ vtable client.dll:0xd08160);
//      imp:tier0.dll!??1CThreadMutex@@QEAA@XZ; global g_pSceneSystem client.dll:0x111bd68,
//      g_pResourceHandleUtils client.dll:0x111bc68;
//      str "C:\buildworker\dac_rel_win64\build\src\game\client\panorama_world_panel.cpp" @ client.dll:0xd01070.
// Compiled with canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// so MSVC schedules the g_pSceneSystem load ahead of the CSceneObject vptr store (0x078ba1..0x078baf, 0x078c0c..0x078c1a).

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_worldpanel_scenedesc.h"

// CreateObject client.dll:0x078910 (215 B, one register differs); the vtables bring the scalar deleting destructors
// client.dll:0x078bf0 (99 B) and client.dll:0x078b10 (222 B).
template class ISceneObjectDescBase<CPanoramaWorldPanelSceneObject>;
