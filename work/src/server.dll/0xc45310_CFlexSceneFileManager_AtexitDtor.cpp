// Atexit destructor of the static CFlexSceneFileManager (server.dll:0x11fa480; class name: RTTI of the vtable the object holds in
// .data; registered as "FlexSceneFileManager"). It destroys the file dictionary at +0x20.
// Recipe: game area, 14.29.30148 valve /Ob3 /fp:fast (/d2OptimizeMagicStatics- omitted: .text$yd is outside link_domains).
#include "../../include/source2/client_flexscene.h"

CFlexSceneFileManager g_FlexSceneFileManager; // src: server.dll:0x11fa480, destructor server.dll:0xc45310 (name guess)
