// src: RTTI .?AVCPhysThruster@@, .?AVCPhysTorque@@, .?AVCKeepUpright@@, .?AVCPhysicsSpring@@; schema class bindings of
//      the same names (ops function at binding +0x68: work/cal/so1/symmap_server.dll.json); SDK physconstraint.cpp /
//      physobj.cpp for the constructors.
// Schema class ops (ops 2..6) of four physics helper entities whose constructors are inline:
//   server.dll:0x8a2080 (219 B) CPhysThruster   0x8a21a0 (219 B) CPhysTorque
//   server.dll:0x8a24c0 (226 B) CKeepUpright    0x8d82b0 (227 B) CPhysicsSpring
#include "source2/server_entities.h"
#include "source2/server_phys_force.h"
#include "source2/server_keep_upright.h"
#include "source2/server_physics_spring.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualClassOps<CPhysThruster>(int, void*, const void*);
template void* SchemaVirtualClassOps<CPhysTorque>(int, void*, const void*);
template void* SchemaVirtualClassOps<CKeepUpright>(int, void*, const void*);
template void* SchemaVirtualClassOps<CPhysicsSpring>(int, void*, const void*);
