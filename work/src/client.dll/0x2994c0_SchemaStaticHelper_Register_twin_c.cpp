// client.dll:0x2994c0: schema class ops (ops 0, 2..6) of C_Beam
// src: schema class binding of the same name (its class ops member points here); str "BeamType_t", "BeamClipStyle_t"
#include "source2/client_beam.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void C_Beam::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_Beam> Fields_t;
    Fields_t::s_Fields[9].m_pSchemaType = pScope->FindType_DeclaredEnum("BeamType_t");
    Fields_t::s_Fields[21].m_pSchemaType = pScope->FindType_DeclaredEnum("BeamClipStyle_t");
}

template void* SchemaVirtualClassOpsWithFieldTypes<C_Beam>(int, void*, const void*);
