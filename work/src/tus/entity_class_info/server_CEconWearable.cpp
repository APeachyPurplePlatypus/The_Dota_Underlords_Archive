// src: server.dll:0x9dcd20. The class info getter of CEconWearable, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CEconEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CEconWearable;
class CEconEntity;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CEconWearable_DataDescMap; // src: server.dll:0x11ebe98; guess: name (the class's m_DataMap)
extern datamap_t g_CEconEntity_DataDescMap; // src: server.dll:0x11eb2b8; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseFlex);
IMPLEMENT_ENTITY_CLASS_INFO(CEconEntity, CBaseFlex, nullptr, "CEconEntity",
                            &SchemaClassBindingStorage<CEconEntity>::s_Binding, &g_CEconEntity_DataDescMap); // info server.dll:0x12bd890
DECLARE_ENTITY_CLASS_INFO(CEconWearable);

EntClassInfo_t* CEconWearable_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CEconEntity_ClassInfo> s_info("wearable_item", "CEconWearable", "CEconWearable",
        &SchemaClassBindingStorage<CEconWearable>::s_Binding, &g_CEconWearable_DataDescMap); // server.dll:0x12bdd48
    return &s_info;
}

} // namespace ServerEntityClassInit
