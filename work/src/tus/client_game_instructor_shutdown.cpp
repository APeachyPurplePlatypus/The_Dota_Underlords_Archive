// The game instructor: lessons that explain the game to the player.
// src: public SDK (Alien Swarm) c_gameinstructor.cpp; RTTI .?AVC_GameInstructor@@; strings "GAME INSTRUCTOR: " ...
#include "source2/client_game_instructor.h"

inline void C_GameInstructor::CloseAllOpenOpportunities() {
    for (int i = m_OpenOpportunities.Count() - 1; i >= 0; --i)
        CloseOpportunity(m_OpenOpportunities[i]);
}

// client.dll:0x7f8c90 (349 B)
void C_GameInstructor::Shutdown() {
    if (gameinstructor_verbose.GetInt() > 0) {
        ConColorMsg(g_rgbaVerbosePlain, "GAME INSTRUCTOR: ");
        ConColorMsg(g_rgbaVerboseName, "Shutting down...\n");
    }

    WriteSaveData();
    CloseAllOpenOpportunities();

    for (int i = 0; i < m_Lessons.Count(); ++i) {
        if (m_Lessons[i]) {
            m_Lessons[i]->StopListeningForAllEvents();
            delete m_Lessons[i];
            m_Lessons[i] = nullptr;
        }
    }
    m_Lessons.RemoveAll();
    m_LessonGroupConVarToggles.RemoveAll();

    StopListeningForAllEvents();
}
