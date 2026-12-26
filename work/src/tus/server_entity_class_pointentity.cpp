// src: str "CPointEntity" (class registration strings); disasm server.dll:0x3c68a0 (642 B), 0x051ab0 (21 B).
// Entity class registration of CPointEntity in the shared-header form (source2/entity_class_init.h):
// the getter has callers besides the 21-byte dynamic initialiser of its cache pointer and stays out of line; that
// initialiser is in entity_class_instances_server.cpp.
#include "source2/entity_class_init.h"
#include "source2/vscript/ivscript.h"

class CPointEntity;
class CBaseEntity;
// src: server.dll:0x427f00 (script description builder of CBaseEntity, out of line in the shipped module)
template <> ScriptClassDesc_t* GetScriptDesc<CBaseEntity>();

namespace ServerEntityClassInit {
using namespace EntityClassInit;

// src: server.dll:0x0a3bd0 (class info getter of CBaseEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBaseEntity);

// src: str "CBodyComponent" / "CBodyComponentPoint"
IMPLEMENT_ENTITY_COMPONENT_INFO(CBodyComponentPoint, "CBodyComponent");

extern datamap_t g_CPointEntity_DataMap; // src: server.dll:0x1156290
extern datamap_t g_CPointEntity_PredMap; // src: server.dll:0x1156be0
// src: str "CPointEntity" (no designer name); static at server.dll:0x12a7d58
IMPLEMENT_ENTITY_CLASS_INFO(CPointEntity, CBaseEntity, nullptr, "CPointEntity",
                            &g_CPointEntity_DataMap, &g_CPointEntity_PredMap);

// src: server.dll:0x3c68a0 (642 B) str "CPointEntity"; cache pointer server.dll:0x1277198, initialiser server.dll:0x051ab0 (21 B)
DECLARE_ENTITY_CLASS(CPointEntity);
ENTITY_CLASS_GETTER_COMPONENT(CPointEntity, CBaseEntity, CBodyComponentPoint)
} // namespace ServerEntityClassInit
