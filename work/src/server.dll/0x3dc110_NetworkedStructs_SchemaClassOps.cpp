// src: RTTI .?AUVPhysicsCollisionAttribute_t@@, .?AUaudioparams_t@@, .?AUfogplayerparams_t@@, .?AVIntervalTimer@@,
//      .?AVCountdownTimer@@; schema classes of the same names in work/schemas/server.dll.json; str "CFogController", "CHandle".
// Schema class ops (virtual binding of slot 0, trivial destructors) of five embedded networked structs, and the two
// out-of-line implicit copy assignments they call. On the server a networked member reports each change to its holder
// (`NetworkStateChanged(offset, -1, 0xffff)` through slot 1) before it stores, hence GAME_DLL (networkvar.h).
//   server.dll:0x3dc110 (240 B) VPhysicsCollisionAttribute_t class ops; 0x3dfcf0 (314 B) its copy assignment.
//   server.dll:0x3ddd70 (228 B) audioparams_t class ops; 0x3df4d0 (296 B) its copy assignment.
//   server.dll:0x3dd940 (548 B) fogplayerparams_t class ops: op 0 registers CHandle<CFogController> for m_hCtrl (field 0).
//   server.dll:0x44a6c0 (344 B) IntervalTimer, 0x44a820 (492 B) CountdownTimer class ops: the constructors store the
//                     initial values and report each member.
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/playernet_vars.h"
#include "source2/server_timers.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void fogplayerparams_t::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pInner = pScope->FindType_DeclaredClass("CFogController");
    SchemaClassFieldStorage<fogplayerparams_t>::s_Fields[0].m_pSchemaType =
        pScope->FindType_AtomicT("CHandle", sizeof(CHandle<CFogController>), alignof(CHandle<CFogController>), pInner);
}

template void* SchemaVirtualValueClassOps<VPhysicsCollisionAttribute_t>(int, void*, const void*);
template void* SchemaVirtualValueClassOps<audioparams_t>(int, void*, const void*);
template void* SchemaVirtualValueClassOpsWithFieldTypes<fogplayerparams_t>(int, void*, const void*);
template void* SchemaVirtualValueClassOps<IntervalTimer>(int, void*, const void*);
template void* SchemaVirtualValueClassOps<CountdownTimer>(int, void*, const void*);
