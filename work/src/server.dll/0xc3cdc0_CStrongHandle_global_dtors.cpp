// Atexit destructor of a global strong resource handle of server.dll whose defining source file is not reconstructed yet.
// The global is one CStrongHandle<T> (work/include/source2/resource_strong_handle.h); the compiler emits a 128-byte
// `dynamic atexit destructor` for it in .text$yd. The name and the resource type tag are guesses.
// Recipe: game area translation units, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast. The destructor itself sits in the
// linker's .text$yd block above the positional game range (server.dll >= 0xb0fe80).
#include "../../include/source2/resource_strong_handle.h"

// src: RTTI CBaseLightProbeVolume: its destructor FUN_3b5e90 (server.dll 0x3b5e90) releases this handle when the last
//      volume goes away; the client twin of that destructor (client.dll 0x273320) releases client.dll:0x1149f68, which
//      client code fills with the texture it creates as "LightProbeVolumeDebugColors". Destructor server.dll 0xc3cdc0.
CStrongHandle<InfoForResourceTypeCTextureBase> g_hLightProbeVolumeDebugColors; // src: server.dll:0x1277748 (name guess)
