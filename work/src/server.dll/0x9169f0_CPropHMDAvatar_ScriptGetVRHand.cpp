// src: str "ScriptGetVRHand" / "GetVRHand" ("Get VR hand by ID", argument "nHandID"; VScript binding of
//      "CPropHMDAvatar", registered by the chain at server.dll:0x91710e); schema CPropHMDAvatar m_hVRControllers (+0x878,
//      four handles, declared in server_prop_hmd_avatar.h); FUN_b18510 = CEntityScriptIO::AttachScriptInstance.
// HSCRIPT CPropHMDAvatar::ScriptGetVRHand(int nHandID): the script instance of VR controller nHandID (0..3), or null.
// The controller handle is resolved through g_pEntityList (include/w174_dac_entity_lookup.h, form a).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/entity_script_instance.h"
#include "include/w174_dac_entity_lookup.h"
#include "../../include/source2/server_prop_hmd_avatar.h"

// server.dll:0x9169f0 (153 B in 4 chunks)
HSCRIPT CPropHMDAvatar::ScriptGetVRHand(int nHandID)
{
    if (nHandID < 0 || nHandID >= 4)
        return nullptr;
    return reinterpret_cast<HSCRIPT>(CEntityInstance_GetScriptInstanceOrNull(EntityFromHandle(m_hVRControllers[nHandID])));
}
