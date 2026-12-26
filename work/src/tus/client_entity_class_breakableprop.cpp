// src: str "C_BreakableProp" class registration (cache pointer client.dll:0x114d7b8), "Animating models" / "C_BaseAnimating"
//      (client.dll:0xd87040 / 0xd08de0); disasm client.dll:0x2fbcd0 (570 B, chain), 0x029620 (21 B).
// Entity class registration of C_BreakableProp in the shared-header form (source2/entity_class_init.h). Its own class
// info is the out-of-line getter 0x2fbba0 (several derived classes name it as their base), so the info pointer is a
// call result here; the script description is the one of the nearest scripted base C_BaseAnimating, whose builder has
// no out-of-line copy in the shipped module.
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

// src: client.dll:0x2fbba0 (class info getter of C_BreakableProp, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_BreakableProp);

// src: client.dll:0x2fbcd0 (570 B) str "C_BreakableProp"; cache pointer client.dll:0x114d7b8, initialiser client.dll:0x029620 (21 B)
DECLARE_ENTITY_CLASS(C_BreakableProp);
IMPLEMENT_ENTITY_CLASS(C_BreakableProp, C_BaseAnimating);
} // namespace ClientEntityClassInit
