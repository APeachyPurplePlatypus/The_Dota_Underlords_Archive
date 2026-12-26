// src: RTTI .?AVC_BaseAnimatingOverlay@@, .?AVCBaseProp@@, .?AVCLogicalEntity@@, .?AVC_BaseToggle@@, .?AVC_World@@,
//      .?AVC_DevtestHierarchy2@@; schema class bindings of the same names (ops function stored at binding +0x68:
//      work/cal/so1/symmap_client.dll.json).
// Schema class ops (ops 2..6: new, delete, construct in place, destruct in place, binding) of six client entity classes
// whose own constructor only chains to the base constructor and stores the vftables:
//   client.dll:0x2fa910 (196 B) C_BaseAnimatingOverlay   0x2fba90 (196 B) CBaseProp
//   client.dll:0x2fe4b0 (196 B) CLogicalEntity           0x2ff0b0 (196 B) C_BaseToggle
//   client.dll:0x7a16f0 (196 B) C_World                  0x981e30 (196 B) C_DevtestHierarchy2
#include "source2/client_entities.h"
#include "source2/client_props.h"
#include "source2/client_logic_relay.h"
#include "source2/client_base_trigger.h"
#include "source2/client_world.h"
#include "source2/client_devtest_hierarchy2.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualClassOps<C_BaseAnimatingOverlay>(int, void*, const void*);
template void* SchemaVirtualClassOps<CBaseProp>(int, void*, const void*);
template void* SchemaVirtualClassOps<CLogicalEntity>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_BaseToggle>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_World>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_DevtestHierarchy2>(int, void*, const void*);
