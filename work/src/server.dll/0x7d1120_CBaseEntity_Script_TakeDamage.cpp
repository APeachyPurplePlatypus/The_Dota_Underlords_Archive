// src: str "Script_TakeDamage" (script binding "TakeDamage" of CBaseEntity).
#include "source2/server_entity_take_damage.h"
#include "source2/vscript/script_scope.h"

template <typename T>
ScriptClassDesc_t* GetScriptDesc(); // src: public Source 2 SDK vscript/ivscript.h; server.dll:0x3e1760 for CTakeDamageInfo

// server.dll:0x7d1120 (213 B)
int CBaseEntity::Script_TakeDamage(HSCRIPT hInfo) {
    CTakeDamageInfo* pInfo = static_cast<CTakeDamageInfo*>(g_pScriptVM->GetInstanceValue(hInfo, GetScriptDesc<CTakeDamageInfo>()));
    if (pInfo)
        return TakeDamage(*pInfo);
    return 0;
}
