// src: RTTI .?AVCBaseModelEntity@@, .?AVCBaseAnimating@@; schema classes of the same names in work/schemas/server.dll.json;
//      str "CGlowProperty", "CNetworkViewOffsetVector", "CBaseAnimatingEasings_t".
// Schema class ops (ops 0, 2..6) of two server entity base classes whose constructors are out of line:
//   server.dll:0x42edd0 (292 B) CBaseModelEntity: op 0 registers the classes of m_Glow (field 10) and m_vecViewOffset (field 21).
//   server.dll:0x424a40 (228 B) CBaseAnimating: op 0 registers the class of m_Easings (field 9).
#include "source2/server_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CBaseModelEntity::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<CBaseModelEntity> Fields_t;
    Fields_t::s_Fields[10].m_pSchemaType = pScope->FindType_DeclaredClass("CGlowProperty");
    Fields_t::s_Fields[21].m_pSchemaType = pScope->FindType_DeclaredClass("CNetworkViewOffsetVector");
}

inline void CBaseAnimating::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<CBaseAnimating>::s_Fields[9].m_pSchemaType = pScope->FindType_DeclaredClass("CBaseAnimatingEasings_t");
}

template void* SchemaVirtualClassOpsWithFieldTypes<CBaseModelEntity>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CBaseAnimating>(int, void*, const void*);
