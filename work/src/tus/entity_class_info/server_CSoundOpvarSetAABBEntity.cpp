// src: server.dll:0x950450. The class info getter of CSoundOpvarSetAABBEntity, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CSoundOpvarSetPointEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CSoundOpvarSetAABBEntity;
class CSoundOpvarSetPointEntity;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CSoundOpvarSetAABBEntity_DataDescMap; // src: server.dll:0x11da648; guess: name (the class's m_DataMap)
extern datamap_t g_CSoundOpvarSetPointEntity_DataDescMap; // src: server.dll:0x11da680; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CSoundOpvarSetPointEntity, CBaseEntity, "snd_opvar_set_point", "CSoundOpvarSetPointEntity",
                            &SchemaClassBindingStorage<CSoundOpvarSetPointEntity>::s_Binding, &g_CSoundOpvarSetPointEntity_DataDescMap); // info server.dll:0x12baf28
DECLARE_ENTITY_CLASS_INFO(CSoundOpvarSetAABBEntity);

EntClassInfo_t* CSoundOpvarSetAABBEntity_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CSoundOpvarSetPointEntity_ClassInfo> s_info("snd_opvar_set_aabb", "CSoundOpvarSetAABBEntity", "CSoundOpvarSetAABBEntity",
        &SchemaClassBindingStorage<CSoundOpvarSetAABBEntity>::s_Binding, &g_CSoundOpvarSetAABBEntity_DataDescMap); // server.dll:0x12baef0
    return &s_info;
}

} // namespace ServerEntityClassInit
