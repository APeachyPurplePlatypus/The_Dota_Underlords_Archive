// src: RTTI .?AVC_GameInstructor@@; public SDK (Alien Swarm) c_gameinstructor.cpp
#include "source2/client_game_instructor.h"

// client.dll:0x7fa5d0 (265 B)
void C_GameInstructor::EvaluateLessonsForGameRules() {
    for (int i = 0; i < m_Lessons.Count(); ++i)
        m_Lessons[i]->m_bDisabled = false;

    for (int nConVar = 0; nConVar < m_LessonGroupConVarToggles.Count(); ++nConVar) {
        LessonGroupConVarToggle_t* pLessonGroupConVarToggle = &m_LessonGroupConVarToggles[nConVar];
        if (!pLessonGroupConVarToggle->var.IsValid() || !pLessonGroupConVarToggle->var.GetBool())
            continue;
        for (int i = 0; i < m_Lessons.Count(); ++i) {
            if (V_stricmp_fast(pLessonGroupConVarToggle->szLessonGroupName, m_Lessons[i]->GetGroup()) == 0)
                m_Lessons[i]->m_bDisabled = true;
        }
    }
}
