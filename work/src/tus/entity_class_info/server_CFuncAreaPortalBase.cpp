// src: server.dll:0x43be60. The class info getter of CFuncAreaPortalBase, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CBaseModelEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CFuncAreaPortalBase;
class CBaseModelEntity;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CFuncAreaPortalBase_DataDescMap; // src: server.dll:0x119ed90; guess: name (the class's m_DataMap)
extern datamap_t g_CBaseModelEntity_DataDescMap; // src: server.dll:0x117cac0; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CBaseModelEntity, CBaseEntity, "basemodelentity", "CBaseModelEntity",
                            &SchemaClassBindingStorage<CBaseModelEntity>::s_Binding, &g_CBaseModelEntity_DataDescMap); // info server.dll:0x1298aa8
DECLARE_ENTITY_CLASS_INFO(CFuncAreaPortalBase);

EntClassInfo_t* CFuncAreaPortalBase_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CBaseModelEntity_ClassInfo> s_info(nullptr, "CFuncAreaPortalBase", "CFuncAreaPortalBase",
        &SchemaClassBindingStorage<CFuncAreaPortalBase>::s_Binding, &g_CFuncAreaPortalBase_DataDescMap); // server.dll:0x12ab658
    return &s_info;
}

} // namespace ServerEntityClassInit
