// src: client.dll:0x896fa0. The class info getter of C_SoundOpvarSetAABBEntity, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// C_SoundOpvarSetPointEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class C_SoundOpvarSetAABBEntity;
class C_SoundOpvarSetPointEntity;

namespace ClientEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_C_SoundOpvarSetAABBEntity_DataDescMap; // src: client.dll:0x10a2200; guess: name (the class's m_DataMap)
extern datamap_t g_C_SoundOpvarSetPointEntity_DataDescMap; // src: client.dll:0x10a2270; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(C_BaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(C_SoundOpvarSetPointEntity, C_BaseEntity, "snd_opvar_set_point", "C_SoundOpvarSetPointEntity",
                            &SchemaClassBindingStorage<C_SoundOpvarSetPointEntity>::s_Binding, &g_C_SoundOpvarSetPointEntity_DataDescMap); // info client.dll:0x118f4d8
DECLARE_ENTITY_CLASS_INFO(C_SoundOpvarSetAABBEntity);

EntClassInfo_t* C_SoundOpvarSetAABBEntity_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<C_SoundOpvarSetPointEntity_ClassInfo> s_info("snd_opvar_set_aabb", "C_SoundOpvarSetAABBEntity", "C_SoundOpvarSetAABBEntity",
        &SchemaClassBindingStorage<C_SoundOpvarSetAABBEntity>::s_Binding, &g_C_SoundOpvarSetAABBEntity_DataDescMap); // client.dll:0x118f3c0
    return &s_info;
}

} // namespace ClientEntityClassInit
