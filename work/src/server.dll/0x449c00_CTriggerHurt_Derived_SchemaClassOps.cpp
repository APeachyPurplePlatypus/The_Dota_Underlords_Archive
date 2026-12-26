// src: RTTI .?AVCTriggerHurtGhost@@ / .?AVCScriptTriggerHurt@@; schema class bindings CTriggerHurtGhost (sizeof 0x880)
//      and CScriptTriggerHurt (sizeof 0x890) in work/schemas/server.dll.json.
// Schema class ops (ops 2..6) of CTriggerHurtGhost and CScriptTriggerHurt:
//   server.dll:0x449c00 (279 B) CTriggerHurtGhost
//   server.dll:0x986f90 (279 B) CScriptTriggerHurt
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#include "source2/server_entities.h"
#include "source2/server_trigger_hurt.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualClassOps<CTriggerHurtGhost>(int, void*, const void*);
template void* SchemaVirtualClassOps<CScriptTriggerHurt>(int, void*, const void*);
