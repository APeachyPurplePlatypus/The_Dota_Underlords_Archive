#pragma once
// src: public SDK tier0/vprof.h (CVProfScope, VPROF_BUDGET); imp:tier0.dll!g_VProfCurrentProfile,
//      imp:tier0.dll!?EnterScope@CVProfile@@QEAAXPEBDH0_NH@Z, imp:tier0.dll!?ExitScope@CVProfile@@QEAAXXZ.
// The profiler object itself (CVProfile, m_nEnabled at +0x1020) is declared in ../loopmodegame.h, which this header
// reuses; sources including this header need /I work/include.
// Shipped scope form (server.dll:0xbf0ffe): the enabled word is read once, EnterScope(name, 0, group, false, 4) when it
// is non-zero, ExitScope on the saved flag. The public bool member is what gives the shipped register choice in
// CCoJobMgr::BFrameFuncRunYieldingJobs (an int member exchanges rbx / rdi there).
#include "../loopmodegame.h"

class CVProfScope {
public:
    CVProfScope(const char* pszName, int detailLevel, const char* pBudgetGroupName, bool bAssertAccounted, int budgetFlags)
        : m_bEnabled(g_VProfCurrentProfile.m_nEnabled != 0) // public SDK: m_bEnabled(g_VProfCurrentProfile.IsEnabled())
    {
        if (m_bEnabled)
            g_VProfCurrentProfile.EnterScope(pszName, detailLevel, pBudgetGroupName, bAssertAccounted, budgetFlags);
    }
    ~CVProfScope()
    {
        if (m_bEnabled)
            g_VProfCurrentProfile.ExitScope();
    }

private:
    bool m_bEnabled; // public SDK member
};

// budgetFlags 4 at every site read so far (guess: the game-side budget flag of this build)
#define VPROF_BUDGET(name, group) CVProfScope VProfScope__(name, 0, group, false, 4)
