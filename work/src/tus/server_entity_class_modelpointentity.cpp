// src: str "CModelPointEntity" (class registration strings); disasm server.dll:0x0593b0 (528 B).
// Entity class registration of CModelPointEntity in the shared-header form (source2/entity_class_init.h):
// the getter is only called by the initialiser of its cache pointer and is expanded there (the dynamic initialiser is the shipped function).
#include "source2/entity_class_init.h"
#include "source2/vscript/ivscript.h"

class CModelPointEntity;
class CBaseModelEntity;
// src: server.dll:0x42eef0 (script description builder of CBaseModelEntity, out of line in the shipped module)
template <> ScriptClassDesc_t* GetScriptDesc<CBaseModelEntity>();

namespace ServerEntityClassInit {
using namespace EntityClassInit;

// src: server.dll:0x434be0 (class info getter of CModelPointEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CModelPointEntity);

// src: str "CBodyComponent" / "CBodyComponentPoint"
IMPLEMENT_ENTITY_COMPONENT_INFO(CBodyComponentPoint, "CBodyComponent");

// src: server.dll:0x0593b0 (528 B) str "CModelPointEntity"
DECLARE_ENTITY_CLASS(CModelPointEntity);
IMPLEMENT_ENTITY_CLASS_COMPONENT(CModelPointEntity, CBaseModelEntity, CBodyComponentPoint);
} // namespace ServerEntityClassInit
