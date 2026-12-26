// src: str "env_sky" / "CEnvSky" / "Draws the 2D skybox" (class registration strings),
//      "basemodelentity" / "CBaseModelEntity" (base class registration),
//      "Enable", "Disable" (input names); disasm server.dll:0x3b7c70 (894 B).
// Entity class registration getter of CEnvSky in the shared-header form (source2/entity_class_init.h) with its
// input table (source2/entity_class_inputs.h).
#include "source2/entity_class_inputs.h"
#include "source2/schema_class_ops.h"
#include "source2/server_env_sky.h"

template <> ScriptClassDesc_t* GetScriptDesc<CBaseModelEntity>(); // src: server.dll:0x42eef0 (script description getter of CBaseModelEntity)

namespace ServerEntityClassInit {
using namespace EntityClassInit;

DECLARE_ENTITY_CLASS_INFO(CBaseEntity); // src: server.dll:0x0a3bd0 (class info getter of CBaseEntity, out of line)

// src: str "basemodelentity" / "CBaseModelEntity"; info static server.dll:0x1298aa8, schema binding 0x11664d0, datamap 0x117cac0
IMPLEMENT_ENTITY_CLASS_INFO(CBaseModelEntity, CBaseEntity, "basemodelentity", "CBaseModelEntity",
                            &SchemaClassBindingStorage<CBaseModelEntity>::s_Binding, &CBaseModelEntity::m_DataMap);

// src: str "env_sky" / "CEnvSky" / "Draws the 2D skybox"; info static server.dll:0x12a7968, schema binding 0x11517c0, datamap 0x11537d0
IMPLEMENT_ENTITY_CLASS_INFO(CEnvSky, CBaseModelEntity, "env_sky", "Draws the 2D skybox",
                            &SchemaClassBindingStorage<CEnvSky>::s_Binding, &CEnvSky::m_DataMap);

// src: server.dll:0x3b7c70 (894 B): getter; input handlers server.dll:0x3b8790 / 0x3b87d0 through adapter server.dll:0x3c67e0
DECLARE_ENTITY_CLASS(CEnvSky);
ENTITY_CLASS_GETTER_INPUTS(CEnvSky, CBaseModelEntity,
                           DEFINE_ENTITY_INPUT("Enable", CEnvSky, InputEnable),
                           DEFINE_ENTITY_INPUT("Disable", CEnvSky, InputDisable))
} // namespace ServerEntityClassInit
