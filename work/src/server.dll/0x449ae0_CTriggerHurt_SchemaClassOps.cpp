// src: RTTI .?AVCTriggerHurt@@; schema class binding CTriggerHurt (sizeof 0x880; the binding stores its ops
//      function at +0x68: work/cal/so1/symmap_server.dll.json).
// Schema class ops (ops 2..6) of CTriggerHurt: the inlined constructor is the CBaseTrigger constructor call plus the
// class's own initialisers (damage cap 20, forgiveness delay 3, zero force, two outputs, the hurt-entity vector).
//   server.dll:0x449ae0 (279 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#include "source2/server_entities.h"
#include "source2/server_trigger_hurt.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualClassOps<CTriggerHurt>(int, void*, const void*);
