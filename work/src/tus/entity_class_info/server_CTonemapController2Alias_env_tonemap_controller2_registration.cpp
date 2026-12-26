// src: server.dll:0x3bf410. Entity class registration of CTonemapController2Alias_env_tonemap_controller2: the getter, which the module keeps out of line. Names and addresses are the ones it loads.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CTonemapController2Alias_env_tonemap_controller2;
class CTonemapController2;
class CBaseEntity;

template <> ScriptClassDesc_t* GetScriptDesc<CBaseEntity>(); // src: server.dll:0x427f00

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CTonemapController2Alias_env_tonemap_controller2_DataDescMap; // src: server.dll:0x1151b40; guess: name (the class's m_DataMap)
extern datamap_t g_CTonemapController2_DataDescMap; // src: server.dll:0x11523e8; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CTonemapController2, CBaseEntity, "env_tonemap_controller", "Entity for controlling tonemap values from the map.",
                            &SchemaClassBindingStorage<CTonemapController2>::s_Binding, &g_CTonemapController2_DataDescMap); // info server.dll:0x12a7698, binding 0x11518a0
IMPLEMENT_ENTITY_CLASS_INFO(CTonemapController2Alias_env_tonemap_controller2, CTonemapController2, "env_tonemap_controller2", "CTonemapController2Alias_env_tonemap_controller2",
                            &SchemaClassBindingStorage<CTonemapController2Alias_env_tonemap_controller2>::s_Binding, &g_CTonemapController2Alias_env_tonemap_controller2_DataDescMap); // info server.dll:0x12a7620, binding 0x1151980

DECLARE_ENTITY_CLASS(CTonemapController2Alias_env_tonemap_controller2);
ENTITY_CLASS_GETTER(CTonemapController2Alias_env_tonemap_controller2, CBaseEntity)

} // namespace ServerEntityClassInit
