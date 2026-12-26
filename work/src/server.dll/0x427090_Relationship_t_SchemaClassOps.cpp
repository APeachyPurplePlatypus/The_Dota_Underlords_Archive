// src: schema Relationship_t (server.dll, sizeof 0x14: entity, classType, faction, disposition, priority); str "Class_T".
// server.dll:0x427090 (284 B) schema class ops of the value class Relationship_t (ops 0..6, static binding): op 0
// registers the enum "Class_T" for field 1 (classType); op 1 copies the five members one by one (the handle has a
// user-written assignment); the inline constructor stores the invalid handle, zeros and D_NU.
#include "source2/server_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void Relationship_t::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<Relationship_t>::s_Fields[1].m_pSchemaType = pScope->FindType_DeclaredEnum("Class_T");
}

template void* SchemaClassBindingOpsWithFieldTypes<Relationship_t>(int, void*, const void*);
