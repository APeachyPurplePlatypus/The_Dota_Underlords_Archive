// src: schema class operations and scalar deleting destructors of seven entities (server.dll). The constructors are implicit: ops 2 and 4
//      carry them inline, and the destructor follows from the members. Classes: RTTI of the stored vtables; members: schema.
// Unproven references: the base constructor CBaseEntity (0x7cfa00) and g_pMemAlloc in the operations, the output cleanup in the destructors.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/schemasystem/schema_class_binding.h"
#include "source2/server_env_cubemap_fog.h"
#include "source2/server_env_entity_maker.h"
#include "source2/server_env_global.h"
#include "source2/server_filter_enemy.h"
#include "source2/server_filter_proximity.h"
#include "source2/server_phys_convert.h"
#include "source2/server_point_entity_finder.h"

template void* SchemaVirtualClassOps<CEnvCubemapFog>(int, void*, const void*);                      // server.dll:0x3b5380, destructor 0x3b5170
template void* SchemaVirtualClassOps<CFilterProximity>(int, void*, const void*);                    // server.dll:0x43b6c0, destructor 0x43b980
template void* SchemaVirtualClassOps<CEnvEntityMaker>(int, void*, const void*);                     // server.dll:0x81f640, destructor 0x81f730
template void* SchemaVirtualClassOps<CFilterEnemy>(int, void*, const void*);                        // server.dll:0x83a950, destructor 0x83aa40
template void* SchemaVirtualClassOps<CEnvGlobal>(int, void*, const void*);                          // server.dll:0x889da0, destructor 0x889e80
template void* SchemaVirtualClassOps<CPhysConvert>(int, void*, const void*);                        // server.dll:0x8d8520, destructor 0x8898e0
template void* SchemaVirtualClassOpsWithFieldTypes<CPointEntityFinder>(int, void*, const void*);    // server.dll:0x8fe470, destructor 0x442570
