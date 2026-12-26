// client.dll:0x303d60: schema class ops (ops 0, 2..6) of CClient_Precipitation
// src: schema class binding of the same name (its class ops member points here); str "PrecipitationType_t"
#include "source2/client_precipitation.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CClient_Precipitation::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<CClient_Precipitation> Fields_t;
    Fields_t::s_Fields[0].m_pSchemaType = pScope->FindType_DeclaredEnum("PrecipitationType_t");
}

template void* SchemaVirtualClassOpsWithFieldTypes<CClient_Precipitation>(int, void*, const void*);
