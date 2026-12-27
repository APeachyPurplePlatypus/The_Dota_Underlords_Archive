#include "include/game_instructor_save.h"

// src: guess - client.dll:0x7fb230 writes the "Lessons" block and each "lessonname".
void CGameInstructorSaveRestoreBlockHandler::Save(ISaveFull* save)
{
    if (!g_bSaveInstructorLessons)
        return;

    constexpr int valuesPerField = 1;
    constexpr const char* lessonsBlock = "Lessons";
    constexpr const char* lessonNameField = "lessonname";
    const int lessonCount = g_InstructorLessons.Count();
    int lessonsRemaining = 0;
    for (int i = 0; i < lessonCount; ++i) {
        const auto* lesson = g_InstructorLessons[i];
        if (lesson->m_nDisplayCount || lesson->m_nSuccessCount)
            ++lessonsRemaining;
    }

    save->WriteIntData(&lessonsRemaining, valuesPerField);
    save->StartBlock(lessonsBlock);
    for (int i = 0; i < lessonCount; ++i) {
        const auto* lesson = g_InstructorLessons[i];
        int displays = lesson->m_nDisplayCount;
        int successes = lesson->m_nSuccessCount;
        if (!displays && !successes)
            continue;

        const CInstructorLessonSymbol name{lesson->m_nNameSymbol};
        const char* lessonName = LookupInstructorLessonName(&g_InstructorSymbolTable, name);
        save->WriteString(lessonNameField, lessonName);
        save->WriteIntData(&displays, valuesPerField);
        save->WriteIntData(&successes, valuesPerField);
        --lessonsRemaining;
    }
    save->EndBlock();
}
