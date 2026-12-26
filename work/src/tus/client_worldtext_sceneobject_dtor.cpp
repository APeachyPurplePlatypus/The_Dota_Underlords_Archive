// game/client/c_point_worldtext.cpp (client build)
// src: RTTI (.?AVCWorldTextSceneObject@@ vtable client.dll slot 0 = 0x87bbc0,
//            .?AVCSceneObject@@ vtable client.dll:0xd080f8, .?AVIGenericInterface@@ vtable client.dll:0xd080e8);
//      global g_pSceneSystem client.dll:0x111bd68; nested CUtlVector dtor client.dll:0x08e930.
// Compiled with canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// so MSVC schedules the g_pSceneSystem load ahead of the CSceneObject vptr store (client.dll:0x87bbdb..0x87bbe9).

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_worldtext_sceneobject.h"

// CreateObject client.dll:0x87bb40 (128 B); its `new T()` clears the object first because the class has no constructor
// of its own. The vtable brings the scalar deleting destructor client.dll:0x87bbc0 (98 B).
template class ISceneObjectDescBase<CWorldTextSceneObject>;
