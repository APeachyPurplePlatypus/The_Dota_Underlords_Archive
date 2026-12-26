// src: str "Script_GetAttacker" / "GetAttacker" (VScript binding of CTakeDamageInfo, registered by server.dll:0x3e179c);
//      schema CTakeDamageInfo (m_hAttacker +0x3c); FUN_b18510 = CEntityScriptIO::AttachScriptInstance.
// HSCRIPT CTakeDamageInfo::Script_GetAttacker(): the script instance of the attacker entity (ToHScript).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/entity_script_instance.h"
#include "include/w174_dac_entity_lookup.h"

// server.dll:0x3e5100 (119 B)
HSCRIPT CTakeDamageInfo::Script_GetAttacker() const
{
    return reinterpret_cast<HSCRIPT>(CEntityInstance_GetScriptInstanceOrNull(EntityFromHandle(m_hAttacker)));
}
