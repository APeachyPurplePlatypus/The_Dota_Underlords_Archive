// src: server.dll:0x3c7190. The class info getter of CBaseToggle, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CBaseModelEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CBaseToggle;
class CBaseModelEntity;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CBaseToggle_DataDescMap; // src: server.dll:0x11e1468; guess: name (the class's m_DataMap)
extern datamap_t g_CBaseModelEntity_DataDescMap; // src: server.dll:0x117cac0; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CBaseModelEntity, CBaseEntity, "basemodelentity", "CBaseModelEntity",
                            &SchemaClassBindingStorage<CBaseModelEntity>::s_Binding, &g_CBaseModelEntity_DataDescMap); // info server.dll:0x1298aa8
DECLARE_ENTITY_CLASS_INFO(CBaseToggle);

EntClassInfo_t* CBaseToggle_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CBaseModelEntity_ClassInfo> s_info(nullptr, "CBaseToggle", "CBaseToggle",
        &SchemaClassBindingStorage<CBaseToggle>::s_Binding, &g_CBaseToggle_DataDescMap); // server.dll:0x12a7d98
    return &s_info;
}

} // namespace ServerEntityClassInit
