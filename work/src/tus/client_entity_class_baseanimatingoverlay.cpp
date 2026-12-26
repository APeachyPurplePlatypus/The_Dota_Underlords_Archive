// src: str "baseanimating_overlay" / "C_BaseAnimatingOverlay" (client.dll:0xd6e7d0 / 0xd6e790), "Animating models" /
//      "C_BaseAnimating" (0xd87040 / 0xd08de0), "CBodyComponent" / "C_BodyComponentBaseAnimatingOverlay"
//      (0xd60db7 / 0xd87478); disasm client.dll:0x2fa5e0 (807 B, 3 chunks), 0x029310 (21 B).
// Entity class registration of C_BaseAnimatingOverlay in the shared-header form (source2/entity_class_init.h): class
// info static, getter with the script description of the nearest scripted base C_BaseAnimating (whose builder has no
// out-of-line copy in the shipped module) and the body-component info static the class registers, cache pointer with
// its dynamic initialiser.
// Built as one /GL source (link-time code generation, canonical game flags).
#include "source2/entity_class_init.h"
#include "source2/vscript/ivscript.h"

class C_BaseModelEntity;
class C_BaseAnimating;

// src: str "Animating models"; base description getter client.dll:0x2fb400 (C_BaseModelEntity)
BEGIN_SCRIPTDESC(C_BaseAnimating, C_BaseModelEntity, "Animating models")
END_SCRIPTDESC()

namespace ClientEntityClassInit {
using namespace EntityClassInit;

// src: client.dll:0x0742e0 (class info getter of C_BaseAnimating, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_BaseAnimating);

// src: str "CBodyComponent" / "C_BodyComponentBaseAnimatingOverlay"; static at client.dll:0x1185c10
IMPLEMENT_ENTITY_COMPONENT_INFO(C_BodyComponentBaseAnimatingOverlay, "CBodyComponent");

extern datamap_t g_C_BaseAnimatingOverlay_DataMap; // src: client.dll:0x106a150
extern datamap_t g_C_BaseAnimatingOverlay_PredMap; // src: client.dll:0x107d1d0
// src: str "baseanimating_overlay" / "C_BaseAnimatingOverlay"; static at client.dll:0x1183c88
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseAnimatingOverlay, C_BaseAnimating, "baseanimating_overlay", "C_BaseAnimatingOverlay",
                            &g_C_BaseAnimatingOverlay_DataMap, &g_C_BaseAnimatingOverlay_PredMap);

// src: client.dll:0x2fa5e0 (807 B) str "C_BaseAnimatingOverlay"; cache pointer client.dll:0x114d2b8, initialiser client.dll:0x029310 (21 B)
DECLARE_ENTITY_CLASS(C_BaseAnimatingOverlay);
IMPLEMENT_ENTITY_CLASS_COMPONENT(C_BaseAnimatingOverlay, C_BaseAnimating, C_BodyComponentBaseAnimatingOverlay);
} // namespace ClientEntityClassInit
