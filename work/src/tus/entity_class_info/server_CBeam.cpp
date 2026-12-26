// src: server.dll:0x3dbec0. The class info getter of CBeam, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CBaseModelEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CBeam;
class CBaseModelEntity;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CBeam_DataDescMap; // src: server.dll:0x118d468; guess: name (the class's m_DataMap)
extern datamap_t g_CBaseModelEntity_DataDescMap; // src: server.dll:0x117cac0; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CBaseModelEntity, CBaseEntity, "basemodelentity", "CBaseModelEntity",
                            &SchemaClassBindingStorage<CBaseModelEntity>::s_Binding, &g_CBaseModelEntity_DataDescMap); // info server.dll:0x1298aa8
DECLARE_ENTITY_CLASS_INFO(CBeam);

EntClassInfo_t* CBeam_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CBaseModelEntity_ClassInfo> s_info("beam", "CBeam", "CBeam",
        &SchemaClassBindingStorage<CBeam>::s_Binding, &g_CBeam_DataDescMap); // server.dll:0x12a8ec8
    return &s_info;
}

} // namespace ServerEntityClassInit
