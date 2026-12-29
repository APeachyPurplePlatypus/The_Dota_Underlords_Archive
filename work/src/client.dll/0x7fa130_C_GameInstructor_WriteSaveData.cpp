// src: RTTI .?AVC_GameInstructor@@; public SDK (Alien Swarm) c_gameinstructor.cpp
#include "source2/client_game_instructor.h"
#include "source2/filesystem.h"
#include "source2/gameentitysystem.h"
#include "source2/interfaces/ivengineclient2.h"
#include "source2/ientity2_save_restore.h"
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/utlstring.h"

extern CGameEntitySystem* g_pClientEntitySystem; // src: client.dll:0x118d6b0, as in client_entity_index_lookup.h
extern IFileSystem* filesystem; // src: client.dll:0x118e7b8; SDK global name

static const char* const SAVE_DIR = "save";
static const char* const SAVE_FILE = "save/game_instructor_counts.txt";

// guess: names. The folder of the running game below "save", or null
static inline const char* GetSaveDirName() {
    return g_pClientEntitySystem ? static_cast<IEntity2SaveRestore*>(g_pClientEntitySystem->m_pListenerAux)->GetSaveDirectory() : nullptr;
}

static inline CUtlString GetCountsFileName() {
    CUtlString sFileName(SAVE_FILE);
    const char* pszSaveDir = GetSaveDirName();
    if (pszSaveDir && *pszSaveDir) {
        sFileName.Format("save/%s/%s", pszSaveDir, "game_instructor_counts.txt");
        sFileName.FixSlashes();
    }
    return sFileName;
}

// client.dll:0x7fa130 (829 B)
bool C_GameInstructor::WriteSaveData() {
    if (m_bSavesLessons)
        return true;
    // guess: slot 31 is IsPlayingDemo here, as in the public SDK text; the header has another guess for the slot
    if (g_pEngineClient->IsConnected())
        return false;
    if (!m_bDirtySaveData)
        return true;

    m_bDirtySaveData = false;

    KeyValues data("Game Instructor Counts");
    for (int i = 0; i < m_Lessons.Count(); ++i) {
        CBaseLesson* pLesson = m_Lessons[i];
        const int iDisplayCount = pLesson->m_iDisplayCount;
        const int iSuccessCount = pLesson->m_iSuccessCount;
        if (iDisplayCount || iSuccessCount) {
            KeyValues* pKVData = new KeyValues(pLesson->GetName());
            if (iDisplayCount)
                pKVData->SetInt("display", iDisplayCount);
            if (iSuccessCount)
                pKVData->SetInt("success", iSuccessCount);
            data.AddSubKey(pKVData);
        }
    }

    CUtlBuffer buf(0, 0, CUtlBuffer::TEXT_BUFFER);
    data.RecursiveSaveToFile(buf, 0);

    CUtlString sFileName = GetCountsFileName();
    const char* pszSaveDir = GetSaveDirName();
    if (pszSaveDir && *pszSaveDir) {
        CUtlString sPath;
        sPath.Format("save/%s", pszSaveDir);
        filesystem->CreateDirHierarchy(sPath.Get(), "MOD");
    } else {
        filesystem->CreateDirHierarchy(SAVE_DIR, "MOD");
    }
    return filesystem->WriteFile(sFileName.Get(), "MOD", buf);
}
