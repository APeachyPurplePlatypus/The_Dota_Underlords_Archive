// src: str "C_ModelPointEntity" (class registration strings); disasm client.dll:0x0293f0 (528 B).
// Entity class registration of C_ModelPointEntity in the shared-header form (source2/entity_class_init.h):
// the getter is only called by the initialiser of its cache pointer and is expanded there (the dynamic initialiser is the shipped function).
#include "source2/entity_class_init.h"
#include "source2/vscript/ivscript.h"

class C_ModelPointEntity;
class C_BaseModelEntity;
// src: client.dll:0x2fb400 (script description builder of C_BaseModelEntity, out of line in the shipped module)
template <> ScriptClassDesc_t* GetScriptDesc<C_BaseModelEntity>();

namespace ClientEntityClassInit {
using namespace EntityClassInit;

// src: client.dll:0x302d80 (class info getter of C_ModelPointEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_ModelPointEntity);

// src: str "CBodyComponent" / "CBodyComponentPoint"
IMPLEMENT_ENTITY_COMPONENT_INFO(CBodyComponentPoint, "CBodyComponent");

// src: client.dll:0x0293f0 (528 B) str "C_ModelPointEntity"
DECLARE_ENTITY_CLASS(C_ModelPointEntity);
IMPLEMENT_ENTITY_CLASS_COMPONENT(C_ModelPointEntity, C_BaseModelEntity, CBodyComponentPoint);
} // namespace ClientEntityClassInit
