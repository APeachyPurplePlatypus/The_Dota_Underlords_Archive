// The game instructor: how the open lessons are started, updated and closed.
// src: public SDK (Alien Swarm) c_gameinstructor.cpp, c_baselesson.cpp; RTTI .?AVC_GameInstructor@@; strings "GAME INSTRUCTOR: " ...
#include "source2/client_game_instructor.h"
#include "source2/tier0/vprof.h"

extern ConVar gameinstructor_find_errors; // src: client.dll:0x1167820
extern ConVar gameinstructor_enable;      // src: client.dll:0x11678b0

inline void CBaseLesson::SetStartTime() { m_fStartTime = ReadClientCurTime(); }

inline void CBaseLesson::ResetStartTime() {
    m_fStartTime = 0.0f;
    m_bHasPlayedOnStartSound = false;
}

inline void C_GameInstructor::MarkDisplayed(const char* pchLessonName) {
    CBaseLesson* pLesson = GetLesson_Internal(pchLessonName);
    if (!pLesson)
        return;
    if (gameinstructor_verbose.GetInt() > 0) {
        ConColorMsg(g_rgbaVerbosePlain, "GAME INSTRUCTOR: ");
        ConColorMsg(g_rgbaVerboseName, "Lesson ");
        ConColorMsg(g_rgbaVerboseOpen, "\"%s\" ", pLesson->GetName());
        ConColorMsg(g_rgbaVerboseName, "marked as displayed.\n");
    }
    if (pLesson->IncDisplayCount())
        m_bDirtySaveData = true;
}

inline void C_GameInstructor::CloseAllOpenOpportunities() {
    for (int i = m_OpenOpportunities.Count() - 1; i >= 0; --i)
        CloseOpportunity(m_OpenOpportunities[i]);
}

inline void CBaseLesson::SetCloseReason(const char* pchReason) { m_stringCloseReason = pchReason; }

inline bool CBaseLesson::IsTimedOut() {
    VPROF_BUDGET("CBaseLesson::IsTimedOut", "GameInstructor");

    if (m_fTimeout == 0.0f)
        return false;

    float fStartTime = m_fStartTime;
    if (GetRoot()->IsLearned()) {
        if (!m_bBumpWithTimeoutWhenLearned)
            return true;
        fStartTime = m_fInitTime;
    }
    if (fStartTime == 0.0f) {
        if (!m_bCanTimeoutWhileInactive)
            return false;
        fStartTime = m_fInitTime;
    }

    const bool bTimedOut = fStartTime + m_fTimeout < ReadClientCurTime();
    if (bTimedOut)
        SetCloseReason("Timed out.");
    return bTimedOut;
}

static const float LESSON_MIN_TIME_BEFORE_LOCK_ALLOWED = 0.1f; // public SDK

inline bool CBaseLesson::IsLocked() const {
    if (m_fLockDuration == 0.0f)
        return false;
    if (!HasStarted() || !IsVisible())
        return false;

    float fLockTime = m_fLockTime;
    if (fLockTime == 0.0f)
        fLockTime = m_fStartTime;
    return ReadClientCurTime() > m_fStartTime + LESSON_MIN_TIME_BEFORE_LOCK_ALLOWED && ReadClientCurTime() < fLockTime + m_fLockDuration;
}

// client.dll:0x7f8df0 (1476 B), does not match yet: see the group file
void C_GameInstructor::Update(const EventClientUpdate_t&) {
    VPROF_BUDGET("C_GameInstructor::Update", "GameInstructor");

    m_bHiddenDueToOtherElements = false;

    if (!gameinstructor_enable.GetBool() || m_bNoDraw)
        return;

    if (gameinstructor_find_errors.GetBool())
        gameinstructor_find_errors.SetValue(0);

    if (m_bSpectatedPlayerChanged) {
        if (gameinstructor_verbose.GetInt() > 0) {
            ConColorMsg(g_rgbaVerbosePlain, "GAME INSTRUCTOR: ");
            ConColorMsg(g_rgbaVerboseName, "Spectated player changed...\n");
        }
        CloseAllOpenOpportunities();
        m_bSpectatedPlayerChanged = false;
    }

    for (int i = m_OpenOpportunities.Count() - 1; i >= 0; --i) {
        CBaseLesson* pRootLesson = m_OpenOpportunities[i]->GetRoot();
        if (pRootLesson->m_iInstanceType == LESSON_INSTANCE_SINGLE_ACTIVE)
            pRootLesson->SetInstanceActive(false);
    }

    int iCurrentPriority = 0;
    for (int i = m_OpenOpportunities.Count() - 1; i >= 0; --i) {
        CBaseLesson* pLesson = m_OpenOpportunities[i];
        if (!pLesson->IsOpenOpportunity() || pLesson->IsTimedOut()) {
            CloseOpportunity(pLesson);
            continue;
        }

        CBaseLesson* pRootLesson = pLesson->GetRoot();
        const bool bShouldDisplay = pLesson->ShouldDisplay();
        const bool bIsLocked = pLesson->IsLocked();
        if ((bShouldDisplay || bIsLocked) &&
            (pLesson->m_iPriority >= m_iCurrentPriority || pLesson->NoPriority() || bIsLocked) &&
            (pRootLesson && (pRootLesson->m_iInstanceType != LESSON_INSTANCE_SINGLE_ACTIVE || !pRootLesson->IsInstanceActive()))) {
            if (UpdateActiveLesson(pLesson, pRootLesson) || pRootLesson->IsLearned()) {
                if (pLesson->IsVisible() || pRootLesson->IsLearned()) {
                    pRootLesson->SetInstanceActive(true);
                    if (iCurrentPriority < pLesson->m_iPriority && !pLesson->NoPriority())
                        iCurrentPriority = pLesson->m_iPriority;
                }
            }
        } else {
            UpdateInactiveLesson(pLesson);
        }
    }

    if (gameinstructor_verbose.GetInt() > 1 && m_iCurrentPriority != iCurrentPriority) {
        ConColorMsg(g_rgbaVerbosePlain, "GAME INSTRUCTOR: ");
        ConColorMsg(g_rgbaVerboseName, "Priority changed from ");
        ConColorMsg(g_rgbaVerboseClose, "%i ", m_iCurrentPriority);
        ConColorMsg(g_rgbaVerboseName, "to ");
        ConColorMsg(g_rgbaVerboseOpen, "%i", iCurrentPriority);
        ConColorMsg(g_rgbaVerboseName, ".\n");
    }
    m_iCurrentPriority = iCurrentPriority;
}

// client.dll:0x7fa6e0 (437 B)
bool C_GameInstructor::UpdateActiveLesson(CBaseLesson* pLesson, const CBaseLesson* pRootLesson) {
    VPROF_BUDGET("C_GameInstructor::UpdateActiveLesson", "GameInstructor");

    bool bIsOpen = pLesson->HasStarted();
    if (!bIsOpen && !pRootLesson->IsLearned()) {
        pLesson->SetStartTime();
        pLesson->Start();

        bIsOpen = pLesson->IsOpenOpportunity() && pLesson->ShouldDisplay();
        if (bIsOpen) {
            if (gameinstructor_verbose.GetInt() > 0) {
                ConColorMsg(g_rgbaVerbosePlain, "GAME INSTRUCTOR: ");
                ConColorMsg(g_rgbaVerboseName, "Started lesson ");
                ConColorMsg(g_rgbaVerboseOpen, "\"%s\"", pLesson->GetName());
                ConColorMsg(g_rgbaVerboseName, ".\n");
            }
        } else {
            pLesson->Stop();
            pLesson->ResetStartTime();
        }
    }

    if (bIsOpen) {
        pLesson->Update();
        return true;
    }
    pLesson->UpdateInactive();
    return false;
}

// client.dll:0x7fa8a0 (272 B)
void C_GameInstructor::UpdateInactiveLesson(CBaseLesson* pLesson) {
    VPROF_BUDGET("C_GameInstructor::UpdateInactiveLesson", "GameInstructor");

    if (pLesson->HasStarted()) {
        if (gameinstructor_verbose.GetInt() > 0) {
            ConColorMsg(g_rgbaVerbosePlain, "GAME INSTRUCTOR: ");
            ConColorMsg(g_rgbaVerboseName, "Stopped lesson ");
            ConColorMsg(g_rgbaVerboseClose, "\"%s\"", pLesson->GetName());
            ConColorMsg(g_rgbaVerboseName, ".\n");
        }
        pLesson->Stop();
        pLesson->ResetStartTime();
    }
    pLesson->UpdateInactive();
}

// client.dll:0x7fa9b0 (787 B)
void C_GameInstructor::CloseOpportunity(CBaseLesson* pLesson) {
    UpdateInactiveLesson(pLesson);

    if (pLesson->WasDisplayed())
        MarkDisplayed(pLesson->GetName());

    if (gameinstructor_verbose.GetInt() > 0) {
        ConColorMsg(g_rgbaVerbosePlain, "GAME INSTRUCTOR: ");
        ConColorMsg(g_rgbaVerboseName, "Opportunity ");
        ConColorMsg(g_rgbaVerboseClose, "\"%s\" ", pLesson->GetName());
        ConColorMsg(g_rgbaVerboseName, "closed for reason: ");
        ConColorMsg(g_rgbaVerboseClose, "%s\n", pLesson->GetCloseReason());
    }

    pLesson->StopListeningForAllEvents();
    m_OpenOpportunities.FindAndRemove(pLesson);

    IGameEvent* pEvent = g_pGameEventManager2->CreateEvent("clientside_lesson_closed");
    if (pEvent) {
        pEvent->SetString("lesson_name", pLesson->GetName());
        g_pGameEventManager2->FireEventClientSide(pEvent);
    }

    delete pLesson;
}
