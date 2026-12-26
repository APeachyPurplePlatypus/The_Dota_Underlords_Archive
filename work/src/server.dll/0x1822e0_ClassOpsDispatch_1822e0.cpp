// server.dll:0x1822e0: schema class ops (ops 0, 2..6) of CDAC_Ability_Puck_IllusoryOrb
// src: schema class binding of the same name (its class ops member points here)
#include "source2/tier0_memalloc.h"
#include "source2/dac_ability_item_dtors.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CDAC_Ability_Puck_IllusoryOrb::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<CDAC_Ability_Puck_IllusoryOrb> Fields_t;
    Fields_t::s_Fields[0].m_pSchemaType = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_INT32);
}

template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Puck_IllusoryOrb>(int, void*, const void*);
