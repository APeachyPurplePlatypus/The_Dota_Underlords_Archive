// server.dll:0x995b60: schema class ops (ops 0, 2..6) of CEconEntity
// src: schema class binding of the same name (its class ops member points here); str "CAttributeContainer"
#include "source2/server_econ_entity.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CEconEntity::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<CEconEntity> Fields_t;
    Fields_t::s_Fields[0].m_pSchemaType = pScope->FindType_DeclaredClass("CAttributeContainer");
}

template void* SchemaVirtualClassOpsWithFieldTypes<CEconEntity>(int, void*, const void*);
