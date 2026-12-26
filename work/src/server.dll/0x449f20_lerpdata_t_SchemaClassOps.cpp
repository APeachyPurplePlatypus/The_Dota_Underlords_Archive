// src: schema lerpdata_t (server.dll class binding 0x116eb80, sizeof 0x34, 7 fields); str "ParticleIndex_t".
// server.dll:0x449f20 (404 B) schema class ops of the value class lerpdata_t (ops 0..6, static binding): op 0
// registers the declared class "ParticleIndex_t" for field 5 (m_nFXIndex); the inline constructor stores the invalid
// handle, vec3_origin, quat_identity, particle index -1 and the sound guid {0, -1}.
#include "source2/server_lerpdata.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void lerpdata_t::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<lerpdata_t>::s_Fields[5].m_pSchemaType = pScope->FindType_DeclaredClass("ParticleIndex_t");
}

template void* SchemaClassBindingOpsWithFieldTypes<lerpdata_t>(int, void*, const void*);
