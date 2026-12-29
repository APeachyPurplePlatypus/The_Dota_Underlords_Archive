#include "include/game_instructor_save.h"

// src: guess - client.dll:0x7fb230 writes the "Lessons" block and each "lessonname".
void CGameInstructorSaveRestoreBlockHandler::Save(ISaveFull* save)
{
    if (!GetGameInstructor().m_bSavesLessons)
        return;

    constexpr int valuesPerField = 1;
    constexpr const char* lessonsBlock = "Lessons";
    constexpr const char* lessonNameField = "lessonname";
    const int lessonCount = GetGameInstructor().m_Lessons.Count();
    int lessonsRemaining = 0;
    for (int i = 0; i < lessonCount; ++i) {
        const auto* lesson = GetGameInstructor().m_Lessons[i];
        if (lesson->m_iDisplayCount || lesson->m_iSuccessCount)
            ++lessonsRemaining;
    }

    save->WriteIntData(&lessonsRemaining, valuesPerField);
    save->StartBlock(lessonsBlock);
    for (int i = 0; i < lessonCount; ++i) {
        const auto* lesson = GetGameInstructor().m_Lessons[i];
        int displays = lesson->m_iDisplayCount;
        int successes = lesson->m_iSuccessCount;
        if (!displays && !successes)
            continue;

        const char* lessonName = lesson->GetName();
        save->WriteString(lessonNameField, lessonName);
        save->WriteIntData(&displays, valuesPerField);
        save->WriteIntData(&successes, valuesPerField);
        --lessonsRemaining;
    }
    save->EndBlock();
}
