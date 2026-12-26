// src: str "CBaseAnimatingOverlay" (class registration strings); disasm server.dll:0x437320 (649 B), 0x0589e0 (21 B).
// Entity class registration of CBaseAnimatingOverlay in the shared-header form (source2/entity_class_init.h):
// the getter has callers besides the 21-byte dynamic initialiser of its cache pointer and stays out of line; that
// initialiser is in entity_class_instances_server.cpp.
#include "source2/entity_class_init.h"
#include "source2/vscript/ivscript.h"

class CBaseAnimatingOverlay;
class CBaseAnimating;
// src: server.dll:0x424b40 (script description builder of CBaseAnimating, out of line in the shipped module)
template <> ScriptClassDesc_t* GetScriptDesc<CBaseAnimating>();

namespace ServerEntityClassInit {
using namespace EntityClassInit;

// src: server.dll:0x0c6c40 (class info getter of CBaseAnimating, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBaseAnimating);

// src: str "CBodyComponent" / "CBodyComponentBaseAnimatingOverlay"
IMPLEMENT_ENTITY_COMPONENT_INFO(CBodyComponentBaseAnimatingOverlay, "CBodyComponent");

extern datamap_t g_CBaseAnimatingOverlay_DataMap; // src: server.dll:0x1166620
extern datamap_t g_CBaseAnimatingOverlay_PredMap; // src: server.dll:0x117cba0
// src: str "baseanimating_overlay" / "CBaseAnimatingOverlay"; static at server.dll:0x1299258
IMPLEMENT_ENTITY_CLASS_INFO(CBaseAnimatingOverlay, CBaseAnimating, "baseanimating_overlay", "CBaseAnimatingOverlay",
                            &g_CBaseAnimatingOverlay_DataMap, &g_CBaseAnimatingOverlay_PredMap);

// src: server.dll:0x437320 (649 B) str "CBaseAnimatingOverlay"; cache pointer server.dll:0x1278f18, initialiser server.dll:0x0589e0 (21 B)
DECLARE_ENTITY_CLASS(CBaseAnimatingOverlay);
ENTITY_CLASS_GETTER_COMPONENT(CBaseAnimatingOverlay, CBaseAnimating, CBodyComponentBaseAnimatingOverlay)
} // namespace ServerEntityClassInit
