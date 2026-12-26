// src: disasm server.dll:0x792cf0 / client.dll:0x7a0020 (164 B x2, CWeaponScriptParser lookup, exact-refs).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/weapon_script_lookup_g14.h"

void* CWeaponScriptParserLookup::FindWeaponScript(const char* pszName) { // src: server.dll:0x792cf0, client.dll:0x7a0020 (164 B x2)
    const char* key = pszName;
    if (!key) {
        return nullptr;
    }
    int32_t cur = m_ScriptMap.m_Root;
    while (cur != -1) {
        if (m_ScriptMap.m_LessFunc(key, m_ScriptMap.m_Elements[cur].m_Data.key)) {
            cur = (cur != -1) ? m_ScriptMap.m_Elements[cur].m_Left : -1;
        } else if (m_ScriptMap.m_LessFunc(m_ScriptMap.m_Elements[cur].m_Data.key, key)) {
            cur = (cur != -1) ? m_ScriptMap.m_Elements[cur].m_Right : -1;
        } else {
            break;
        }
    }
    if (cur == -1) {
        return nullptr;
    }
    return m_ScriptMap.m_Elements[cur].m_Data.elem;
}
