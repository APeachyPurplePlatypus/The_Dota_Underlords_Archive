// src: RTTI .?AUVPhysicsCollisionAttribute_t@@, .?AUaudioparams_t@@, .?AUC_fogplayerparams_t@@; schema classes of the same
//      names in work/schemas/client.dll.json (sizeof 0x28, 0x78, 0x40).
// Schema class ops (ops 1..6, virtual binding of slot 0, trivial destructors) of three embedded networked structs whose
// members are networked variables (networkvar.h: zeroing constructor, write-on-change assignment):
//   client.dll:0x2995d0 (324 B) VPhysicsCollisionAttribute_t: seven compare-and-store members.
//   client.dll:0x29b430 (444 B) audioparams_t: eight sound positions copied plainly, three compare-and-store scalars.
//   client.dll:0x29b090 (428 B) C_fogplayerparams_t: the controller handle is compare-and-store, the rest plain; the
//                     constructor is the public SDK one.
#include "source2/client_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualValueClassOps<VPhysicsCollisionAttribute_t>(int, void*, const void*);
template void* SchemaVirtualValueClassOps<audioparams_t>(int, void*, const void*);
template void* SchemaVirtualValueClassOps<C_fogplayerparams_t>(int, void*, const void*);
