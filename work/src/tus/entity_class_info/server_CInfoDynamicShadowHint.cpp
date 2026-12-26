// src: server.dll:0x44bc80. The class info getter of CInfoDynamicShadowHint, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CPointEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CInfoDynamicShadowHint;
class CPointEntity;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CInfoDynamicShadowHint_DataDescMap; // src: server.dll:0x113a790; guess: name (the class's m_DataMap)
extern datamap_t g_CPointEntity_DataDescMap; // src: server.dll:0x1156be0; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CPointEntity, CBaseEntity, nullptr, "CPointEntity",
                            &SchemaClassBindingStorage<CPointEntity>::s_Binding, &g_CPointEntity_DataDescMap); // info server.dll:0x12a7d58
DECLARE_ENTITY_CLASS_INFO(CInfoDynamicShadowHint);

EntClassInfo_t* CInfoDynamicShadowHint_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CPointEntity_ClassInfo> s_info("info_dynamic_shadow_hint", "CInfoDynamicShadowHint", "CInfoDynamicShadowHint",
        &SchemaClassBindingStorage<CInfoDynamicShadowHint>::s_Binding, &g_CInfoDynamicShadowHint_DataDescMap); // server.dll:0x12b0c88
    return &s_info;
}

} // namespace ServerEntityClassInit
