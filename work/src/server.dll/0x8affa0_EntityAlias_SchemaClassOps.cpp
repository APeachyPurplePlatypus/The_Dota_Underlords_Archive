// src: RTTI .?AVCPhysHingeAlias_phys_hinge_local@@, .?AVCDynamicPropAlias_dynamic_prop@@,
//      .?AVCDynamicPropAlias_prop_dynamic_override@@,
//      .?AVCRagdollPropAlias_physics_prop_ragdoll@@, .?AVCSceneEntityAlias_logic_choreographed_scene@@,
//      .?AVCDevtestHierarchyChild@@, .?AVCBaseAttributableItem@@; schema class bindings of the same names
//      (each binding stores its ops function at +0x68: work/cal/so1/symmap_server.dll.json).
// Schema class ops (ops 2..6) of seven entity classes that add nothing to their base: the inlined constructor is the
// base constructor call plus the class's own vtables.
//   server.dll:0x438610 (202 B) CDynamicPropAlias_dynamic_prop          0x438730 (202 B) CDynamicPropAlias_prop_dynamic_override
//   server.dll:0x8affa0 (188 B) CPhysHingeAlias_phys_hinge_local        0x8c8c40 (188 B) CRagdollPropAlias_physics_prop_ragdoll
//   server.dll:0x9478f0 (188 B) CSceneEntityAlias_logic_choreographed_scene
//   server.dll:0x995c50 (188 B) CBaseAttributableItem                   0xa71860 (202 B) CDevtestHierarchyChild
#include "source2/server_entities.h"
#include "source2/server_phys_hinge.h"
#include "source2/server_devtest.h"
#include "source2/server_econ_entity.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualClassOps<CDynamicPropAlias_dynamic_prop>(int, void*, const void*);
template void* SchemaVirtualClassOps<CDynamicPropAlias_prop_dynamic_override>(int, void*, const void*);
template void* SchemaVirtualClassOps<CPhysHingeAlias_phys_hinge_local>(int, void*, const void*);
template void* SchemaVirtualClassOps<CRagdollPropAlias_physics_prop_ragdoll>(int, void*, const void*);
template void* SchemaVirtualClassOps<CSceneEntityAlias_logic_choreographed_scene>(int, void*, const void*);
template void* SchemaVirtualClassOps<CBaseAttributableItem>(int, void*, const void*);
template void* SchemaVirtualClassOps<CDevtestHierarchyChild>(int, void*, const void*);
