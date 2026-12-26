// client.dll:0x866a0: schema class ops (ops 0, 2..6) of C_PointHintUi
// src: schema class binding of the same name (its class ops member points here); str "WorldTextAttachmentType_t"
#include "source2/client_point_hint_ui.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void C_PointHintUi::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_PointHintUi> Fields_t;
    Fields_t::s_Fields[3].m_pSchemaType = pScope->FindType_DeclaredEnum("WorldTextAttachmentType_t");
}

template void* SchemaVirtualClassOpsWithFieldTypes<C_PointHintUi>(int, void*, const void*);
