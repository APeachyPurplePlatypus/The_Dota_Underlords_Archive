// src: server.dll:0x43c100. The class info getter of CBreakable, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CBaseModelEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CBreakable;
class CBaseModelEntity;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CBreakable_DataDescMap; // src: server.dll:0x119e398; guess: name (the class's m_DataMap)
extern datamap_t g_CBaseModelEntity_DataDescMap; // src: server.dll:0x117cac0; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CBaseModelEntity, CBaseEntity, "basemodelentity", "CBaseModelEntity",
                            &SchemaClassBindingStorage<CBaseModelEntity>::s_Binding, &g_CBaseModelEntity_DataDescMap); // info server.dll:0x1298aa8
DECLARE_ENTITY_CLASS_INFO(CBreakable);

EntClassInfo_t* CBreakable_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CBaseModelEntity_ClassInfo> s_info("func_breakable", "CBreakable", "CBreakable",
        &SchemaClassBindingStorage<CBreakable>::s_Binding, &g_CBreakable_DataDescMap); // server.dll:0x12ab3a8
    return &s_info;
}

} // namespace ServerEntityClassInit
