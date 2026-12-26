// client.dll:0x29e4f0: schema class ops (ops 0, 2..6) of C_Sprite
// src: schema class binding of the same name (its class ops member points here)
#include "source2/client_sprite.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void C_Sprite::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_Sprite> Fields_t;
    Fields_t::s_Fields[22].m_pSchemaType = pScope->FindType_Bitfield();
}

template void* SchemaVirtualClassOpsWithFieldTypes<C_Sprite>(int, void*, const void*);
