// src: str "ScriptGetOwnerEntity" / "GetOwnerEntity" and "GetScriptOwnerEntity" / "GetOwner" (VScript bindings of
//      "CBaseEntity", registered by server.dll:0x427f2e); schema CBaseEntity m_hOwnerEntity (+0x31c);
//      FUN_b18510 = CEntityScriptIO::AttachScriptInstance.
// HSCRIPT CBaseEntity::ScriptGetOwnerEntity(): the script instance of the owner entity (ToHScript(GetOwnerEntity())).
// The owner handle is resolved through g_pGameEntitySystem (entity-system form, include/w174_dac_entity_lookup.h).
// note: the frozen shared CBaseEntity (server_entities.h) cannot take new methods, so the member is written as a
//       free function taking the entity; the code is the same (this in rcx).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/entity_script_instance.h"
#include "include/w174_dac_entity_lookup.h"

// server.dll:0x7dd860 (150 B)
uint64_t CBaseEntity::ScriptGetOwnerEntity()
{
    return CEntityInstance_GetScriptInstanceOrNull(GameEntityFromHandle(m_hOwnerEntity));
}
