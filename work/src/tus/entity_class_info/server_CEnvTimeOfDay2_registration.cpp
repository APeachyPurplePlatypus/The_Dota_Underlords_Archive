// src: server.dll:0x52a00. Entity class registration of CEnvTimeOfDay2: the initialiser of its cache pointer, with the getter expanded in it. Names and addresses are the ones it loads.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CEnvTimeOfDay2;

template <> ScriptClassDesc_t* GetScriptDesc<CEnvTimeOfDay2>(); // src: server.dll:0x3bc7b0

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CEnvTimeOfDay2_DataDescMap; // src: server.dll:0x1152e88; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CEnvTimeOfDay2, CBaseEntity, "env_time_of_day", "Entity for controlling time of day and weather effects",
                            &SchemaClassBindingStorage<CEnvTimeOfDay2>::s_Binding, &g_CEnvTimeOfDay2_DataDescMap); // info server.dll:0x12a7930, binding 0x1151830

DECLARE_ENTITY_CLASS(CEnvTimeOfDay2);
IMPLEMENT_ENTITY_CLASS(CEnvTimeOfDay2, CEnvTimeOfDay2);

} // namespace ServerEntityClassInit
