// src: str (3 GameInstructor ConCommands in client.dll:0x7fafb0, 0x7fb040, 0x7fb140, 7 .pdata rows, 602 B)
//      reads concommand_base.h 100% read-only.
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_instructor_caption_concommands.h"

// client.dll:0x7fafb0 (141 B, 1 .pdata row)
void ConCmd_gameinstructor_reset_counts(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (g_pConVarGameInstructorVerbose->m_nValue > 0) {
        ConColorMsg(g_clrInstructorTag, "GAME INSTRUCTOR: ");
        ConColorMsg(g_clrInstructorText, "Reset all lesson display and success counts.\n");
    }
    for (int32_t i = 0; i < g_InstructorLessons.m_Size; ++i) {
        CInstructorLessonMeta* pLesson = g_InstructorLessons.m_Memory.m_pMemory[i];
        pLesson->m_nFlags &= static_cast<uint8_t>(~2u);
        pLesson->m_nDisplayCount = 0;
        pLesson->m_nSuccessCount = 0;
    }
    g_bInstructorDirty = false;
}

// client.dll:0x7fb040 (249 B, 3 .pdata rows)
void ConCmd_gameinstructor_dump_open_lessons(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    ConColorMsg(g_clrInstructorTag, "GAME INSTRUCTOR: ");
    ConColorMsg(g_clrInstructorText, "Open lessons...\n");
    for (int32_t i = g_InstructorOpenLessons.m_Size - 1; i >= 0; --i) {
        CInstructorOpenLesson* pLesson = g_InstructorOpenLessons.m_Memory.m_pMemory[i];
        CInstructorLessonMeta* pRoot = pLesson->m_pRoot;
        uint32_t nClr = 0;
        if (!(0.0f >= pLesson->m_flTimeout)) {
            nClr = g_nClrInstructorOpenActive;
        } else if (!g_bInstructorDisabled
            && ((pRoot->m_nDisplayLimit > 0 && pRoot->m_nDisplayCount >= pRoot->m_nDisplayLimit)
                || (pRoot->m_nSuccessLimit > 0 && pRoot->m_nSuccessCount >= pRoot->m_nSuccessLimit))
            && pLesson->m_nPriority >= g_nInstructorMinPriority) {
            nClr = g_nClrInstructorOpenReady;
        } else {
            nClr = g_nClrInstructorOpenBlocked;
        }
        CInstructorLessonSymbol sym;
        sym.m_Id = pLesson->m_nNameSymbol;
        ConColorMsg(*static_cast<const Color*>(static_cast<const void*>(&nClr)),
            "\t%s\n", LookupInstructorLessonName(&g_InstructorSymbolTable, sym));
    }
}

// client.dll:0x7fb140 (212 B, 3 .pdata rows)
void ConCmd_gameinstructor_dump_run_lessons(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    ConColorMsg(g_clrInstructorTag, "GAME INSTRUCTOR: ");
    ConColorMsg(g_clrInstructorText, "Run lessons (Displayed / Success)...\n");
    uint32_t nClr = g_nClrInstructorOpenReady;
    for (int32_t i = 0; i < g_InstructorLessons.m_Size; ++i) {
        CInstructorLessonMeta* pLesson = g_InstructorLessons.m_Memory.m_pMemory[i];
        int32_t nDisplay = pLesson->m_nDisplayCount;
        int32_t nSuccess = pLesson->m_nSuccessCount;
        if (nDisplay != 0 || nSuccess != 0) {
            CInstructorLessonSymbol sym;
            sym.m_Id = pLesson->m_nNameSymbol;
            ConColorMsg(*static_cast<const Color*>(static_cast<const void*>(&nClr)),
                "\t%s %d/%d \n",
                LookupInstructorLessonName(&g_InstructorSymbolTable, sym),
                nDisplay, nSuccess);
        }
    }
}
