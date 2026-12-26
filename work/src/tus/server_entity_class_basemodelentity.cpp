// src: str "basemodelentity" / "CBaseModelEntity" (class registration strings), "SetRenderAttribute" (input name),
//      "CBodyComponent" / "CBodyComponentBaseModelEntity"; disasm server.dll:0x4354c0 (778 B).
// Entity class registration of CBaseModelEntity in the shared-header form (source2/entity_class_init.h) with its
// input table (source2/entity_class_inputs.h): the getter has callers besides the 21-byte dynamic initialiser of its
// cache pointer and stays out of line.
#include "source2/entity_class_inputs.h"
#include "source2/schema_class_ops.h"
#include "source2/server_entities.h"

template <> ScriptClassDesc_t* GetScriptDesc<CBaseModelEntity>(); // src: server.dll:0x42eef0 (script description getter of CBaseModelEntity)

namespace ServerEntityClassInit {
using namespace EntityClassInit;

DECLARE_ENTITY_CLASS_INFO(CBaseEntity); // src: server.dll:0x0a3bd0 (class info getter of CBaseEntity, out of line in the shipped module)

// src: str "CBodyComponent" / "CBodyComponentBaseModelEntity"
IMPLEMENT_ENTITY_COMPONENT_INFO(CBodyComponentBaseModelEntity, "CBodyComponent");

// src: str "basemodelentity" / "CBaseModelEntity"; info static server.dll:0x1298aa8, schema binding server.dll:0x11664d0, data description map server.dll:0x117cac0
IMPLEMENT_ENTITY_CLASS_INFO(CBaseModelEntity, CBaseEntity, "basemodelentity", "CBaseModelEntity",
                            &SchemaClassBindingStorage<CBaseModelEntity>::s_Binding, &CBaseModelEntity::m_DataMap);

// src: server.dll:0x4354c0 (778 B): getter; input handler server.dll:0x704fb0 through the adapter server.dll:0x3c67e0
DECLARE_ENTITY_CLASS(CBaseModelEntity);
ENTITY_CLASS_GETTER_INPUTS_COMPONENT(CBaseModelEntity, CBaseModelEntity, CBodyComponentBaseModelEntity,
                                     DEFINE_ENTITY_INPUT("SetRenderAttribute", CBaseModelEntity, InputSetRenderAttribute))
} // namespace ServerEntityClassInit
