// src: str "CLogicScript" (class registration strings), "Container for game scripts." / "CLogicScript" (script description);
//      disasm server.dll:0x87e240 (831 B, 3 chunks), 0x072eb0 (21 B).
// Entity class registration of CLogicScript in the shared-header form (source2/entity_class_init.h). The getter takes
// its own script description, whose builder (no bound functions; out-of-line copy
// server.dll:0x87e5a0, recorded from its own source) is expanded in it, so the getter stays out of line behind the
// 21-byte dynamic initialiser of its cache pointer.
#include "source2/entity_class_init.h"
#include "source2/vscript/ivscript.h"

class CBaseEntity;
class CLogicScript;

// src: str "Container for game scripts."; base description getter server.dll:0x427f00 (CBaseEntity)
BEGIN_SCRIPTDESC(CLogicScript, CBaseEntity, "Container for game scripts.")
END_SCRIPTDESC()

namespace ServerEntityClassInit {
using namespace EntityClassInit;

// src: server.dll:0x0a3bd0 (class info getter of CBaseEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBaseEntity);

extern datamap_t g_CPointEntity_DataMap; // src: server.dll:0x1156290
extern datamap_t g_CPointEntity_PredMap; // src: server.dll:0x1156be0
// src: str "CPointEntity" (no designer name); static at server.dll:0x12a7d58
IMPLEMENT_ENTITY_CLASS_INFO(CPointEntity, CBaseEntity, nullptr, "CPointEntity",
                            &g_CPointEntity_DataMap, &g_CPointEntity_PredMap);

extern datamap_t g_CLogicScript_DataMap; // src: server.dll:0x11a78e0
extern datamap_t g_CLogicScript_PredMap; // src: server.dll:0x11af440
// src: str "logic_script" / "CLogicScript"; static at server.dll:0x12b6b38
IMPLEMENT_ENTITY_CLASS_INFO(CLogicScript, CPointEntity, "logic_script", "CLogicScript",
                            &g_CLogicScript_DataMap, &g_CLogicScript_PredMap);

// src: server.dll:0x87e240 (831 B) str "CLogicScript"; cache pointer server.dll:0x12802a8, initialiser server.dll:0x072eb0 (21 B)
DECLARE_ENTITY_CLASS(CLogicScript);
IMPLEMENT_ENTITY_CLASS(CLogicScript, CLogicScript);
} // namespace ServerEntityClassInit
