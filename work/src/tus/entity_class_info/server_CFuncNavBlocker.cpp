// src: server.dll:0x44ce50. The class info getter of CFuncNavBlocker, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CBaseModelEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CFuncNavBlocker;
class CBaseModelEntity;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CFuncNavBlocker_DataDescMap; // src: server.dll:0x11ec5c0; guess: name (the class's m_DataMap)
extern datamap_t g_CBaseModelEntity_DataDescMap; // src: server.dll:0x117cac0; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CBaseModelEntity, CBaseEntity, "basemodelentity", "CBaseModelEntity",
                            &SchemaClassBindingStorage<CBaseModelEntity>::s_Binding, &g_CBaseModelEntity_DataDescMap); // info server.dll:0x1298aa8
DECLARE_ENTITY_CLASS_INFO(CFuncNavBlocker);

EntClassInfo_t* CFuncNavBlocker_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CBaseModelEntity_ClassInfo> s_info("func_nav_blocker", "CFuncNavBlocker", "CFuncNavBlocker",
        &SchemaClassBindingStorage<CFuncNavBlocker>::s_Binding, &g_CFuncNavBlocker_DataDescMap); // server.dll:0x12b0f48
    return &s_info;
}

} // namespace ServerEntityClassInit
