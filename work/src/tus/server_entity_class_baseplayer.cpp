// src: str "CBasePlayer" (class registration strings); disasm server.dll:0x4458e0 (416 B), 0x05d180 (21 B).
// Entity class registration of CBasePlayer in the shared-header form (source2/entity_class_init.h):
// the getter has callers besides the 21-byte dynamic initialiser of its cache pointer and stays out of line; that
// initialiser is in entity_class_instances_server.cpp.
#include "source2/entity_class_init.h"
#include "source2/vscript/ivscript.h"

class CBasePlayer;
// src: server.dll:0x442f30 (script description builder of CBasePlayer, out of line in the shipped module)
template <> ScriptClassDesc_t* GetScriptDesc<CBasePlayer>();

namespace ServerEntityClassInit {
using namespace EntityClassInit;

// src: server.dll:0x0c6ec0 (class info getter of CBasePlayer, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBasePlayer);

// src: server.dll:0x4458e0 (416 B) str "CBasePlayer"; cache pointer server.dll:0x127a7a8, initialiser server.dll:0x05d180 (21 B)
DECLARE_ENTITY_CLASS(CBasePlayer);
ENTITY_CLASS_GETTER(CBasePlayer, CBasePlayer)
} // namespace ServerEntityClassInit
