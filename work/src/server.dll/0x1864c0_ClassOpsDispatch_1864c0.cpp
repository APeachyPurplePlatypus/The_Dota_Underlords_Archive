// server.dll:0x1864c0: schema class ops (ops 0, 2..6) of CDAC_Ability_Windrunner_Powershot
// src: schema class binding of the same name (its class ops member points here); str "ParticleIndex_t"
#include "source2/server_abilities.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CDAC_Ability_Windrunner_Powershot::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<CDAC_Ability_Windrunner_Powershot> Fields_t;
    Fields_t::s_Fields[1].m_pSchemaType = pScope->FindType_DeclaredClass("ParticleIndex_t");
}

template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Windrunner_Powershot>(int, void*, const void*);
