// src: str "ScriptGetHMDAvatar" / "GetHMDAvatar" ("Returns the HMD Avatar entity for this player if it exists.";
//      VScript binding of "CBasePlayer", registered by server.dll:0x442f55); schema CBasePlayer m_hPropHMDAvatar (+0xf4c);
//      FUN_b18510 = CEntityScriptIO::AttachScriptInstance.
// HSCRIPT CBasePlayer::ScriptGetHMDAvatar(): the script instance of the player's HMD avatar entity (ToHScript).
// The handle is resolved through g_pGameEntitySystem (entity-system form, include/w174_dac_entity_lookup.h).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/entity_script_instance.h"
#include "include/w174_dac_entity_lookup.h"

// server.dll:0x8df6b0 (150 B)
HSCRIPT CBasePlayer::ScriptGetHMDAvatar()
{
    return reinterpret_cast<HSCRIPT>(CEntityInstance_GetScriptInstanceOrNull(GameEntityFromHandle(m_hPropHMDAvatar)));
}
