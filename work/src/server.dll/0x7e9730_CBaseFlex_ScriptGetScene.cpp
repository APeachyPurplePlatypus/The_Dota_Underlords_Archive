// src: str "GetCurrentScene" ("Returns the instance of the oldest active scene entity (if any).") and "GetSceneByIndex",
//      bound by the class description builder server.dll:0x42e380 to CBaseFlex slots 270 / 271;
//      Source SDK baseflex.cpp CBaseFlex::ScriptGetOldestScene / ScriptGetSceneByIndex.
#include "include/entity_script_instance.h"
#include "include/w174_dac_entity_lookup.h"

// server.dll:0x7e9730 (160 B)
HSCRIPT CBaseFlex::ScriptGetOldestScene() {
    if (m_SceneEvents.Count() > 0) {
        CSceneEventInfo* pInfo = m_SceneEvents[0];
        return reinterpret_cast<HSCRIPT>(CEntityInstance_GetScriptInstanceOrNull(EntityFromHandle(pInfo->m_hSceneEntity)));
    }
    return nullptr;
}

// server.dll:0x7e97d0 (176 B)
HSCRIPT CBaseFlex::ScriptGetSceneByIndex(int index) {
    if (m_SceneEvents.IsValidIndex(index)) {
        CSceneEventInfo* pInfo = m_SceneEvents[index];
        return reinterpret_cast<HSCRIPT>(CEntityInstance_GetScriptInstanceOrNull(EntityFromHandle(pInfo->m_hSceneEntity)));
    }
    return nullptr;
}
