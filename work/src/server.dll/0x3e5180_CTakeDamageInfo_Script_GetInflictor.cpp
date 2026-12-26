// src: str "Script_GetInflictor" / "GetInflictor" (VScript binding of CTakeDamageInfo, registered by server.dll:0x3e179c);
//      schema CTakeDamageInfo (m_hInflictor +0x38); FUN_b18510 = CEntityScriptIO::AttachScriptInstance.
// HSCRIPT CTakeDamageInfo::Script_GetInflictor(): the script instance of the inflictor entity (ToHScript).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/entity_script_instance.h"
#include "include/w174_dac_entity_lookup.h"

// server.dll:0x3e5180 (119 B)
HSCRIPT CTakeDamageInfo::Script_GetInflictor() const
{
    return reinterpret_cast<HSCRIPT>(CEntityInstance_GetScriptInstanceOrNull(EntityFromHandle(m_hInflictor)));
}
