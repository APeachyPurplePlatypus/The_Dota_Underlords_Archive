// src: RTTI .?AVC_GameInstructor@@; public SDK (Alien Swarm) c_gameinstructor.cpp
#include "source2/client_game_instructor.h"
#include "source2/filesystem.h"

__declspec(dllimport) void DevWarning(const char* pMsg, ...);                                // src: imp:tier0.dll
extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll

extern IFileSystem* g_pFullFileSystem; // src: client.dll:0x111bc20

// public SDK strtools.h
template <size_t maxLenInChars>
inline void V_strcpy_safe(char (&pDest)[maxLenInChars], const char* pSrc) {
    _V_strncpy(pDest, pSrc, static_cast<int>(maxLenInChars));
}

// client.dll:0x7facd0 (701 B)
void C_GameInstructor::ReadLessonsFromFile(const char* pchFileName) {
    KeyValues lessonKeys("instructor_lessons");
    lessonKeys.LoadFromFile(g_pFullFileSystem, pchFileName);

    for (m_pScriptKeys = lessonKeys.GetFirstTrueSubKey(); m_pScriptKeys; m_pScriptKeys = m_pScriptKeys->GetNextTrueSubKey()) {
        if (V_stricmp_fast(m_pScriptKeys->GetName(), "GroupConVarToggle") == 0) {
            const int nToggle = m_LessonGroupConVarToggles.AddToTail(LessonGroupConVarToggle_t(m_pScriptKeys->GetString("convar")));
            LessonGroupConVarToggle_t* pLessonGroupConVarToggle = &m_LessonGroupConVarToggles[nToggle];
            V_strcpy_safe(pLessonGroupConVarToggle->szLessonGroupName, m_pScriptKeys->GetString("group"));
            continue;
        }

        if (GetLesson_Internal(m_pScriptKeys->GetName()))
            DevWarning("Lesson \"%s\" defined twice!\n", m_pScriptKeys->GetName());
    }
    m_pScriptKeys = nullptr;
}
