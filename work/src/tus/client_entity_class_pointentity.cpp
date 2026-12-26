// src: str "C_PointEntity" (class registration strings); disasm client.dll:0x2865a0 (642 B), 0x021a90 (21 B).
// Entity class registration of C_PointEntity in the shared-header form (source2/entity_class_init.h):
// the getter has callers besides the 21-byte dynamic initialiser of its cache pointer and stays out of line; that
// initialiser is in entity_class_instances_client.cpp.
#include "source2/entity_class_init.h"
#include "source2/vscript/ivscript.h"

class C_PointEntity;
class C_BaseEntity;
// src: client.dll:0x2fdfc0 (script description builder of C_BaseEntity, out of line in the shipped module)
template <> ScriptClassDesc_t* GetScriptDesc<C_BaseEntity>();

namespace ClientEntityClassInit {
using namespace EntityClassInit;

// src: client.dll:0x090ac0 (class info getter of C_BaseEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_BaseEntity);

// src: str "CBodyComponent" / "CBodyComponentPoint"
IMPLEMENT_ENTITY_COMPONENT_INFO(CBodyComponentPoint, "CBodyComponent");

extern datamap_t g_C_PointEntity_DataMap; // src: client.dll:0x1059590
extern datamap_t g_C_PointEntity_PredMap; // src: client.dll:0x105a000
// src: str "C_PointEntity" (no designer name); static at client.dll:0x11822d8
IMPLEMENT_ENTITY_CLASS_INFO(C_PointEntity, C_BaseEntity, nullptr, "C_PointEntity",
                            &g_C_PointEntity_DataMap, &g_C_PointEntity_PredMap);

// src: client.dll:0x2865a0 (642 B) str "C_PointEntity"; cache pointer client.dll:0x1149778, initialiser client.dll:0x021a90 (21 B)
DECLARE_ENTITY_CLASS(C_PointEntity);
ENTITY_CLASS_GETTER_COMPONENT(C_PointEntity, C_BaseEntity, CBodyComponentPoint)
} // namespace ClientEntityClassInit
