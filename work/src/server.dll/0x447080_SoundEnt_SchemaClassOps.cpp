// src: RTTI .?AVCSoundEnt@@, .?AVCSoundEventEntity@@; schema class bindings of the same names (ops function at binding
//      +0x68: work/cal/so1/symmap_server.dll.json); str "CSound", "CEntityOutputTemplate"
// Schema class ops (ops 0, 2..6) of two sound entities whose constructors are out of line:
//   server.dll:0x447080 (272 B, 3 chunks) CSoundEnt           (constructor 0x953760)
//   server.dll:0x95cc80 (272 B, 3 chunks) CSoundEventEntity   (constructor 0x95ac70)
// Op 0 registers the templated field types: CSound[128] and CEntityOutputTemplate<uint64>.
#include "source2/server_soundent.h"
#include "source2/server_sound_event_entity.h"
#include "source2/entity_io.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CSoundEnt::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pClass = pScope->FindType_DeclaredClass("CSound");
    SchemaAtomicTypeStorage<CSound[MAX_WORLD_SOUNDS_MP]>::s_pType =
        pScope->FindType_FixedArray(pClass, MAX_WORLD_SOUNDS_MP, sizeof(CSound), alignof(CSound));
}

inline void CSoundEventEntity::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pValue = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_UINT64);
    SchemaAtomicTypeStorage<CEntityOutputTemplate<uint64_t> >::s_pType =
        pScope->FindType_AtomicT("CEntityOutputTemplate", sizeof(CEntityOutputTemplate<uint64_t>),
                                 alignof(CEntityOutputTemplate<uint64_t>), pValue);
}

template void* SchemaVirtualClassOpsWithFieldTypes<CSoundEnt>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CSoundEventEntity>(int, void*, const void*);
