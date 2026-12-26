// src: RTTI .?AVCAreaPortal@@, .?AVCConstraintAnchor@@, .?AVCAISound@@, .?AVCInstancedSceneEntity@@, .?AVCTriggerPhysics@@,
//      .?AVCFuncNavObstruction@@; schema class bindings of the same names (ops function at binding +0x68:
//      work/cal/so1/symmap_server.dll.json).
// Schema class ops (ops 2..6) of six entity classes whose constructors are inline:
//   server.dll:0x83f5c0 (184 B) CAreaPortal             0x8afb00 (184 B) CConstraintAnchor
//   server.dll:0x956850 (209 B) CAISound                0x9479c0 (198 B) CInstancedSceneEntity
//   server.dll:0x9883e0 (199 B) CTriggerPhysics         0xa03550 (188 B) CFuncNavObstruction
#include "source2/server_entities.h"
#include "source2/server_func_areaportal_window.h"
#include "source2/server_instanced_scene.h"
#include "source2/server_trigger_physics.h"
#include "source2/server_func_nav_obstruction.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualClassOps<CAreaPortal>(int, void*, const void*);
template void* SchemaVirtualClassOps<CConstraintAnchor>(int, void*, const void*);
template void* SchemaVirtualClassOps<CAISound>(int, void*, const void*);
template void* SchemaVirtualClassOps<CInstancedSceneEntity>(int, void*, const void*);
template void* SchemaVirtualClassOps<CTriggerPhysics>(int, void*, const void*);
template void* SchemaVirtualClassOps<CFuncNavObstruction>(int, void*, const void*);
