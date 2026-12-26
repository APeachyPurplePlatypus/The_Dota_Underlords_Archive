// src: str "C_BaseModelEntity" (class registration strings); disasm client.dll:0x303270 (649 B), 0x029370 (21 B).
// Entity class registration of C_BaseModelEntity in the shared-header form (source2/entity_class_init.h):
// the getter has callers besides the 21-byte dynamic initialiser of its cache pointer and stays out of line; that
// initialiser is in entity_class_instances_client.cpp.
#include "source2/entity_class_init.h"
#include "source2/vscript/ivscript.h"

class C_BaseModelEntity;
// src: client.dll:0x2fb400 (script description builder of C_BaseModelEntity, out of line in the shipped module)
template <> ScriptClassDesc_t* GetScriptDesc<C_BaseModelEntity>();

namespace ClientEntityClassInit {
using namespace EntityClassInit;

// src: client.dll:0x090ac0 (class info getter of C_BaseEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_BaseEntity);

// src: str "CBodyComponent" / "CBodyComponentBaseModelEntity"
IMPLEMENT_ENTITY_COMPONENT_INFO(CBodyComponentBaseModelEntity, "CBodyComponent");

extern datamap_t g_C_BaseModelEntity_DataMap; // src: client.dll:0x106a1c0
extern datamap_t g_C_BaseModelEntity_PredMap; // src: client.dll:0x107d240
// src: str "basemodelentity" / "C_BaseModelEntity"; static at client.dll:0x1131808
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseModelEntity, C_BaseEntity, "basemodelentity", "C_BaseModelEntity",
                            &g_C_BaseModelEntity_DataMap, &g_C_BaseModelEntity_PredMap);

// src: client.dll:0x303270 (649 B) str "C_BaseModelEntity"; cache pointer client.dll:0x114d478, initialiser client.dll:0x029370 (21 B)
DECLARE_ENTITY_CLASS(C_BaseModelEntity);
ENTITY_CLASS_GETTER_COMPONENT(C_BaseModelEntity, C_BaseModelEntity, CBodyComponentBaseModelEntity)
} // namespace ClientEntityClassInit
