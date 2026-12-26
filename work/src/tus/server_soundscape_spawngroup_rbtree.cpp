// src: RTTI .?AVCSoundscapeSystem@@ (server.dll), str "CSoundscapeSystem::InitGlobalSoundscapes",
//      str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\soundscape_system.cpp",
//      str "scripts/soundscapes_manifest.txt", str "scripts/soundscapes_%s.txt";
//      public Source SDK filesystem.h, tier1/convar.h, tier1/utlmap.h, tier1/utlrbtree.h,
//      tier1/utlvector.h, tier1/utlstring.h, stringregistry.h.
// Authentic /GL LTCG unity group matching 5 real soundscape_system.cpp functions (11 .pdata rows, 2,046 B):
//   - server.dll:0x961290 (541 B, 3 chunks = 3 .pdata rows): CSoundscapeSystemLtcg::LoadSpawnGroupSoundscapes
//   - server.dll:0x9610b0 (468 B, 1 chunk  = 1 .pdata row ): CSoundscapeSystemLtcg::InitGlobalSoundscapes
//   - server.dll:0x960a80 (415 B, 3 chunks = 3 .pdata rows): CSoundscapeSystemLtcg::LoadSoundscapeFile (dead-arg `this`)
//   - server.dll:0x963550 (378 B, 1 chunk  = 1 .pdata row ): CUtlRBTree::Insert(node, 0)
//   - server.dll:0x963450 (244 B, 3 chunks = 3 .pdata rows): CUtlVector<CUtlVector<CUtlString>>::RemoveAll
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/GL /Ob3 /fp:fast /d2OptimizeMagicStatics-`).

#include "include/server_soundscape_rbtree.h"

// src: server.dll:0x960a80 (415 B, 3 chunks)
void CSoundscapeSystemLtcg::LoadSoundscapeFile(const char* pszFilename, SoundscapeInfo_t* pInfo) {
    KeyValues kv(pszFilename);
    if (filesystem->LoadKeyValues(&kv, TYPE_SOUNDSCAPE, pszFilename, nullptr)) {
        for (KeyValues* pKeys = &kv; pKeys != nullptr; pKeys = pKeys->GetNextKey()) {
            if (pKeys->GetFirstSubKey()) {
                int nCount = pInfo->m_Registry.Count();
                if (g_pDeveloperSoundscape->GetInt()) {
                    if (SoundscapeStrStr(pKeys->GetName(), "{")) {
                        Warning("Error parsing soundscape file %s after %s\n",
                            pszFilename,
                            nCount ? pInfo->m_Registry.GetStringText(nCount - 1) : "FIRST");
                    }
                }
                pInfo->m_Registry.AddString(pKeys->GetName(), nCount);
            }
        }
    }
}

// src: server.dll:0x9610b0 (468 B, 1 chunk)
void CSoundscapeSystemLtcg::InitGlobalSoundscapes() {
    m_Table.m_Registry.ClearStrings();
    m_Table.m_Soundscapes.RemoveAll();
    const char* pszManifest = "scripts/soundscapes_manifest.txt";
    KeyValues kv(pszManifest);
    if (filesystem->LoadKeyValues(&kv, TYPE_SOUNDSCAPE, pszManifest, nullptr)) {
        for (KeyValues* pSub = kv.GetFirstSubKey(); pSub != nullptr; pSub = pSub->GetNextKey()) {
            if (!V_stricmp_fast(pSub->GetName(), "file")) {
                LoadSoundscapeFile(pSub->GetString(nullptr, "", nullptr, nullptr), &m_Table);
            } else {
                Warning("CSoundscapeSystem::Init:  Manifest '%s' with bogus file type '%s', expecting 'file'\n",
                    pszManifest, pSub->GetName());
            }
        }
        m_nSoundscapes = m_Table.m_Registry.Count();
        return;
    }
    UTL_ERROR("C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\soundscape_system.cpp",
              0xac, "CSoundscapeSystem::InitGlobalSoundscapes",
              "Unable to load manifest file '%s'\n", pszManifest);
}

// src: server.dll:0x961290 (541 B, 3 chunks)
void CSoundscapeSystemLtcg::LoadSpawnGroupSoundscapes(unsigned int hSpawnGroup) {
    int nIndex = m_ById.FindKey(hSpawnGroup);
    if (nIndex != MapTree_t::InvalidIndex()) {
        SoundscapeInfo_t* pInfo = m_ById.Element(static_cast<uint16_t>(nIndex)).elem;
        pInfo->m_Registry.ClearStrings();
        pInfo->m_Soundscapes.RemoveAll();
    }
    SpawnGroupEntrySoundscape* pEntry = g_pSpawnGroupMgrSoundscape->FindSpawnGroup(hSpawnGroup);
    if (!pEntry) {
        return;
    }
    const char* pszMapName = pEntry->m_pSpawnGroup->GetMapName();
    if (!pszMapName || pszMapName[0] == '\0') {
        return;
    }
    char szDir[260];
    _V_ExtractFilePath(pszMapName, szDir, sizeof(szDir));
    if (szDir[0] != '\0') {
        return;
    }
    const char* pszScriptPath = SharedVarArgs("scripts/soundscapes_%s.txt", pszMapName);
    if (!filesystem->FileExists(pszScriptPath, nullptr)) {
        return;
    }
    if (nIndex == MapTree_t::InvalidIndex()) {
        SoundscapeInfo_t* pInfo = new SoundscapeInfo_t();
        Node_t node;
        node.key = hSpawnGroup;
        node.elem = pInfo;
        nIndex = m_ById.Insert(node, 0);
    }
    LoadSoundscapeFile(pszScriptPath, m_ById.Element(static_cast<uint16_t>(nIndex)).elem);
}
