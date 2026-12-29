// Saved display and success counts of the game instructor's lessons.
// src: public SDK Alien Swarm c_gameinstructor.cpp; RTTI CGameInstructorSaveRestoreBlockHandler (slots 2 and 7);
//      str "Lessons", "lessonname" (client.dll:0xe6c948, 0xe6c938)
#include <string.h>

#include "source2/client_game_instructor.h"
#include "source2/crestore_empty_fields.h"
#include "source2/csave_block_ops.h"

// src: RTTI .?AVCGameInstructorSaveRestoreBlockHandler@@
class CGameInstructorSaveRestoreBlockHandler {
public:
    virtual const char* GetBlockName(); // public SDK name
    virtual void PreSave();
    virtual void Save(ISaveFull* pSave); // slot 2, public SDK name
    virtual void WriteSaveHeaders();
    virtual void PostSave();
    virtual void PreRestore();
    virtual void ReadRestoreHeaders(); // client.dll:0x7fb390
    virtual void Restore(IRestoreEmptyFields* pRestore, int nSpawnGroup, bool createPlayers); // slot 7, public SDK name; nSpawnGroup: phys_saverestore_handler.h

    bool m_bDoLoad; // +0x08 public SDK name
};

// client.dll:0x7fb230
void CGameInstructorSaveRestoreBlockHandler::Save(ISaveFull* pSave) {
    if (!GetGameInstructor().m_bSavesLessons)
        return;

    const int nLessons = GetGameInstructor().m_Lessons.Count();
    int nLessonsToSave = 0;
    for (int i = 0; i < nLessons; ++i) {
        const CBaseLesson* pLesson = GetGameInstructor().m_Lessons[i];
        if (pLesson->m_iDisplayCount != 0 || pLesson->m_iSuccessCount != 0)
            ++nLessonsToSave;
    }
    pSave->WriteIntData(&nLessonsToSave, 1);

    pSave->StartBlock("Lessons");
    for (int i = 0; i < nLessons; ++i) {
        const CBaseLesson* pLesson = GetGameInstructor().m_Lessons[i];
        int nDisplayCount = pLesson->m_iDisplayCount;
        int nSuccessCount = pLesson->m_iSuccessCount;
        if (nDisplayCount == 0 && nSuccessCount == 0)
            continue;
        const char* pszLessonName = pLesson->GetName();
        pSave->WriteString("lessonname", pszLessonName);
        pSave->WriteIntData(&nDisplayCount, 1);
        pSave->WriteIntData(&nSuccessCount, 1);
        --nLessonsToSave;
    }
    pSave->EndBlock();
}

// client.dll:0x7fb3c0
void CGameInstructorSaveRestoreBlockHandler::Restore(IRestoreEmptyFields* pRestore, int nSpawnGroup, bool createPlayers) {
    if (!GetGameInstructor().m_bSavesLessons || !m_bDoLoad)
        return;

    const int nSavedLessons = pRestore->ReadInt();
    pRestore->SkipHeader();
    for (int i = 0; i < nSavedLessons; ++i) {
        char szName[256];
        szName[0] = '\0';
        int nNameSize = pRestore->GetCurrentBlockSize();
        pRestore->ReadString(szName, sizeof(szName), nNameSize);
        int nDisplayCount = pRestore->ReadInt();
        int nSuccessCount = pRestore->ReadInt();
        CBaseLesson* pLesson = GetGameInstructor().GetLesson_Internal(szName);
        if (pLesson) {
            pLesson->m_iDisplayCount = nDisplayCount;
            pLesson->m_iSuccessCount = nSuccessCount;
        }
    }
    pRestore->EndBlock();
}
