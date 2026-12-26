// src: RTTI .?AVC_SoundscapeSystem@@ (client.dll vtable 0xe78740), str "scripts/soundscapes_%s.txt",
//      str "GAME"; public Source SDK filesystem.h and tier1/utlrbtree.h.
// Authentic /GL LTCG unity group matching:
//   - client.dll:0x808870 (507 B, 5 chunks = 5 .pdata rows): C_SoundscapeSystemLtcg::LoadSpawnGroupSoundscapes
//   - client.dll:0x8081c0 (538 B, 5 chunks = 5 .pdata rows): C_SoundscapeSystemLtcg::LoadSoundscapeFile (dead-arg `this`)
//   - client.dll:0x813160 (378 B, 1 chunk  = 1 .pdata row ): CUtlRBTree::Insert(node, 0)
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/GL /Ob3 /fp:fast /d2OptimizeMagicStatics-`).

#include "include/client_soundscape_rbtree.h"

// src: client.dll:0x8081c0 (538 B, 5 chunks)
void C_SoundscapeSystemLtcg::LoadSoundscapeFile(const char* pszFileName, SoundscapeInfo_t* pInfo) {
    KeyValues* pScript = new KeyValues(pszFileName);
    if (filesystem->LoadKeyValues(pScript, TYPE_SOUNDSCAPE, pszFileName, "GAME")) {
        for (KeyValues* pKeys = pScript; pKeys != nullptr; pKeys = pKeys->GetNextKey()) {
            if (pKeys->GetFirstSubKey()) {
                pInfo->m_Soundscapes.AddToTail(pKeys);
            }
        }
        pInfo->m_SoundscapeScripts.AddToTail(pScript);
        return;
    }
    pScript->deleteThis();
}

// src: client.dll:0x808870 (507 B, 5 chunks)
void C_SoundscapeSystemLtcg::LoadSpawnGroupSoundscapes(unsigned int hSpawnGroup) {
    int nIndex = m_SpawnGroupSoundscapes.FindKey(hSpawnGroup);
    if (nIndex != MapTree_t::InvalidIndex()) {
        m_SpawnGroupSoundscapes.Element(static_cast<uint16_t>(nIndex)).elem->DeleteScripts();
    }
    const char* pszMapName = g_pMapListServiceSS->GetSpawnGroupName(hSpawnGroup);
    if (!pszMapName || pszMapName[0] == '\0') {
        return;
    }
    char szDir[260];
    _V_ExtractFilePath(pszMapName, szDir, sizeof(szDir));
    if (szDir[0] != '\0') {
        return;
    }
    const char* pszScriptPath = UTIL_VarArgs_Soundscape("scripts/soundscapes_%s.txt", pszMapName);
    if (!filesystem->FileExists(pszScriptPath, nullptr)) {
        return;
    }
    if (nIndex == MapTree_t::InvalidIndex()) {
        SoundscapeInfo_t* pInfo = new SoundscapeInfo_t();
        Node_t node;
        node.key = hSpawnGroup;
        node.elem = pInfo;
        nIndex = m_SpawnGroupSoundscapes.Insert(node, 0);
    }
    LoadSoundscapeFile(pszScriptPath, m_SpawnGroupSoundscapes.Element(static_cast<uint16_t>(nIndex)).elem);
}
