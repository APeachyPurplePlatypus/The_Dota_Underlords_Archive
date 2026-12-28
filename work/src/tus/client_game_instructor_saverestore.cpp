// Saved display and success counts of the game instructor's lessons.
// src: public SDK Alien Swarm c_gameinstructor.cpp; RTTI CGameInstructorSaveRestoreBlockHandler (slots 2 and 7);
//      str "Lessons", "lessonname" (client.dll:0xe6c948, 0xe6c938)
#include <string.h>

#include "source2/client_instructor_caption_concommands.h"
#include "source2/crestore_empty_fields.h"
#include "source2/csave_block_ops.h"

extern bool g_bInstructorSavesLessons; // src: client.dll:0x10b96ba; guess: name, both functions do nothing without it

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
    if (!g_bInstructorSavesLessons)
        return;

    const int nLessons = g_InstructorLessons.Count();
    int nLessonsToSave = 0;
    for (int i = 0; i < nLessons; ++i) {
        const CInstructorLessonMeta* pLesson = g_InstructorLessons[i];
        if (pLesson->m_nDisplayCount != 0 || pLesson->m_nSuccessCount != 0)
            ++nLessonsToSave;
    }
    pSave->WriteIntData(&nLessonsToSave, 1);

    pSave->StartBlock("Lessons");
    for (int i = 0; i < nLessons; ++i) {
        const CInstructorLessonMeta* pLesson = g_InstructorLessons[i];
        int nDisplayCount = pLesson->m_nDisplayCount;
        int nSuccessCount = pLesson->m_nSuccessCount;
        if (nDisplayCount == 0 && nSuccessCount == 0)
            continue;
        const char* pszLessonName = LookupInstructorLessonName(&g_InstructorSymbolTable, CInstructorLessonSymbol{pLesson->m_nNameSymbol});
        pSave->WriteString("lessonname", pszLessonName);
        pSave->WriteIntData(&nDisplayCount, 1);
        pSave->WriteIntData(&nSuccessCount, 1);
        --nLessonsToSave;
    }
    pSave->EndBlock();
}

// src: public SDK C_GameInstructor::GetLesson; expanded in client.dll:0x7fb3c0. The members of the instructor are separate
// globals in client_instructor_caption_concommands.h, so it is a plain function here.
static CInstructorLessonMeta* GetLesson(const char* pchLessonName) {
    for (int i = 0; i < g_InstructorLessons.Count(); ++i) {
        CInstructorLessonMeta* pLesson = g_InstructorLessons[i];
        const char* pszName = LookupInstructorLessonName(&g_InstructorSymbolTable, CInstructorLessonSymbol{pLesson->m_nNameSymbol});
        if (strcmp(pszName, pchLessonName) == 0)
            return pLesson;
    }
    return nullptr;
}

// client.dll:0x7fb3c0
void CGameInstructorSaveRestoreBlockHandler::Restore(IRestoreEmptyFields* pRestore, int nSpawnGroup, bool createPlayers) {
    if (!g_bInstructorSavesLessons || !m_bDoLoad)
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
        CInstructorLessonMeta* pLesson = GetLesson(szName);
        if (pLesson) {
            pLesson->m_nDisplayCount = nDisplayCount;
            pLesson->m_nSuccessCount = nSuccessCount;
        }
    }
    pRestore->EndBlock();
}
