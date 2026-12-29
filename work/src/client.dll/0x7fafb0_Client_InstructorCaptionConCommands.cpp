// src: str "Reset all lesson display and success counts.\n", "Open lessons...\n", "Run lessons (Displayed / Success)...\n";
//      public SDK (Alien Swarm) c_gameinstructor.cpp (con_gameinstructor_reset_counts and the PrintOpenLessons methods)
#include "source2/client_instructor_caption_concommands.h"

// client.dll:0x7fafb0 (141 B)
void ConCmd_gameinstructor_reset_counts(const CCommandContext&, const CCommand&) {
    GetGameInstructor().ResetDisplaysAndSuccesses();
}

// client.dll:0x7fb040 (249 B)
void ConCmd_gameinstructor_dump_open_lessons(const CCommandContext&, const CCommand&) {
    C_GameInstructor& instructor = GetGameInstructor();
    ConColorMsg(g_rgbaVerbosePlain, "GAME INSTRUCTOR: ");
    ConColorMsg(g_rgbaVerboseName, "Open lessons...\n");
    for (int i = instructor.m_OpenOpportunities.Count() - 1; i >= 0; --i) {
        CBaseLesson* pLesson = instructor.m_OpenOpportunities[i];
        CBaseLesson* pRootLesson = pLesson->m_pRoot;
        Color color;
        if (pLesson->HasStarted())
            color = g_rgbaVerboseOpen;
        else if (pRootLesson->IsLearned() && pLesson->m_iPriority >= instructor.m_iCurrentPriority)
            color = g_rgbaVerboseReady;
        else
            color = g_rgbaVerboseClose;
        ConColorMsg(color, "\t%s\n", pLesson->GetName());
    }
}

// client.dll:0x7fb140 (212 B)
void ConCmd_gameinstructor_dump_run_lessons(const CCommandContext&, const CCommand&) {
    ConColorMsg(g_rgbaVerbosePlain, "GAME INSTRUCTOR: ");
    ConColorMsg(g_rgbaVerboseName, "Run lessons (Displayed / Success)...\n");
    const Color color = g_rgbaVerboseReady;
    for (int i = 0; i < GetGameInstructor().m_Lessons.Count(); ++i) {
        CBaseLesson* pLesson = GetGameInstructor().m_Lessons[i];
        const int iDisplayCount = pLesson->m_iDisplayCount;
        const int iSuccessCount = pLesson->m_iSuccessCount;
        if (iDisplayCount || iSuccessCount)
            ConColorMsg(color, "\t%s %d/%d \n", pLesson->GetName(), iDisplayCount, iSuccessCount);
    }
}
