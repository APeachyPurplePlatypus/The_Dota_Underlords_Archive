// src: str "Script_SetAttacker" (script description of CTakeDamageInfo, server.dll:0x3e1be6, client.dll:0x29f446)
// server.dll:0x3e5060, client.dll:0x29ea00 (155 B each)
#include "source2/server_entities.h"
#include "source2/entity_handle_parts.h"
#include "source2/vscript/script_scope.h"

ScriptClassDesc_t* GetScriptDesc(CEntityInstance*); // src: server.dll:0xb15d60, client.dll:0xa64bf0

// src: public Source SDK 2013 game/server/baseentity.h ToEnt
static CEntityInstance* ToEnt(HSCRIPT hScript) {
    if (!hScript)
        return nullptr;
    return static_cast<CEntityInstance*>(g_pScriptVM->GetInstanceValue(hScript, GetScriptDesc(static_cast<CEntityInstance*>(nullptr))));
}

void CTakeDamageInfo::Script_SetAttacker(HSCRIPT hAttacker) {
    SetHandlePartsFromEntity(m_hAttacker, ToEnt(hAttacker));
}
