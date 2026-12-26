// src: RTTI .?AVC_ClientRagdoll@@, .?AVC_EntityFlame@@, .?AVCDACWorldParticleSystem@@, .?AVC_MaterialModifyControl@@;
//      schema class bindings of the same names (ops function stored at binding +0x68: work/cal/so1/symmap_client.dll.json).
// Schema class ops (ops 2..6: new, delete, construct in place, destruct in place, binding) of ragdoll, flame, material-modify and world-particle entity classes.
// The inline constructor of each class is what the function is made of: see the class headers.
//   client.dll:0x2ff610 (251 B) C_ClientRagdoll
//   client.dll:0x304440 (248 B) C_EntityFlame
//   client.dll:0x633960 (317 B) CDACWorldParticleSystem
//   client.dll:0x7fb770 (249 B) C_MaterialModifyControl
#include "source2/client_client_ragdoll.h"
#include "source2/client_entity_flame.h"
#include "source2/client_dac_worldparticles.h"
#include "source2/client_material_modify_control.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualClassOps<C_ClientRagdoll>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_EntityFlame>(int, void*, const void*);
template void* SchemaVirtualClassOps<CDACWorldParticleSystem>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_MaterialModifyControl>(int, void*, const void*);
