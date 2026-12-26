// src: str "C_AI_BaseNPC" (class registration strings), "BaseCombatCharacter" / "C_BaseCombatCharacter" (script description);
//      disasm client.dll:0x2fc3a0 (820 B, 3 chunks), 0x029640 (21 B).
// Entity class registration of C_AI_BaseNPC in the shared-header form (source2/entity_class_init.h). The getter takes
// the nearest scripted base C_BaseCombatCharacter's script description, whose builder (no bound functions; out-of-line copy
// client.dll:0x2fcb50, recorded from its own source) is expanded in it, so the getter stays out of line behind the
// 21-byte dynamic initialiser of its cache pointer.
#include "source2/entity_class_init.h"
#include "source2/vscript/ivscript.h"

class C_BaseFlex;
class C_BaseCombatCharacter;

// src: str "BaseCombatCharacter"; base description getter client.dll:0x2fe8d0 (C_BaseFlex)
BEGIN_SCRIPTDESC(C_BaseCombatCharacter, C_BaseFlex, "BaseCombatCharacter")
END_SCRIPTDESC()

namespace ClientEntityClassInit {
using namespace EntityClassInit;

// src: client.dll:0x2fbfa0 (class info getter of C_BaseFlex, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_BaseFlex);

extern datamap_t g_C_BaseCombatCharacter_DataMap; // src: client.dll:0x1065560
extern datamap_t g_C_BaseCombatCharacter_PredMap; // src: client.dll:0x10906e8
// src: str "C_BaseCombatCharacter" (no designer name); static at client.dll:0x1185178
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseCombatCharacter, C_BaseFlex, nullptr, "C_BaseCombatCharacter",
                            &g_C_BaseCombatCharacter_DataMap, &g_C_BaseCombatCharacter_PredMap);

extern datamap_t g_C_AI_BaseNPC_DataMap; // src: client.dll:0x10654f0
extern datamap_t g_C_AI_BaseNPC_PredMap; // src: client.dll:0x1090720
// src: str "C_AI_BaseNPC" (no designer name); static at client.dll:0x1185020
IMPLEMENT_ENTITY_CLASS_INFO(C_AI_BaseNPC, C_BaseCombatCharacter, nullptr, "C_AI_BaseNPC",
                            &g_C_AI_BaseNPC_DataMap, &g_C_AI_BaseNPC_PredMap);

// src: client.dll:0x2fc3a0 (820 B) str "C_AI_BaseNPC"; cache pointer client.dll:0x114d848, initialiser client.dll:0x029640 (21 B)
DECLARE_ENTITY_CLASS(C_AI_BaseNPC);
IMPLEMENT_ENTITY_CLASS(C_AI_BaseNPC, C_BaseCombatCharacter);
} // namespace ClientEntityClassInit
