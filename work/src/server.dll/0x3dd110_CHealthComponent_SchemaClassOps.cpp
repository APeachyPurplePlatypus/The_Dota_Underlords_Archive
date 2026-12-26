// src: RTTI .?AVCHealthComponent@@ : CEntityComponent; schema CHealthComponent (sizeof 0x18) in work/schemas/server.dll.json;
//      str "LifeState_t".
// server.dll:0x3dd110 (276 B): schema class ops of CHealthComponent (ops 0..6). Op 0 registers the enum of m_lifeState
// (field 0); the inline constructor zeroes m_lifeState, m_iMax and m_iHealth; the destructor is trivial; op 6 is the
// virtual Schema_DynamicBinding of slot 0.
#include "source2/server_health_component.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CHealthComponent::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<CHealthComponent>::s_Fields[0].m_pSchemaType = pScope->FindType_DeclaredEnum("LifeState_t");
}

template void* SchemaVirtualValueClassOpsWithFieldTypes<CHealthComponent>(int, void*, const void*);
