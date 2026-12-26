// src: public Source SDK 2013 game/shared/choreoscene.cpp CheckEventCompletion (server.dll:0xb06130),
//      GetPlayingSoundName (0xb06960), HasUnplayedSpeech (0xb06a30), ResumeSimulation (0xb07b00) and choreoprintf (0xb08a50)

#include <stdarg.h>
#include <stdio.h>

#include "source2/choreo_scene.h"

extern "C" __declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int nChannelID, LoggingSeverity_t nSeverity, const char* pszFormat, ...); // src: imp:tier0.dll
extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen); // src: imp:tier0.dll
extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int nMaxLen, const char* pszFormat, va_list params); // src: imp:tier0.dll

bool CChoreoScene::CheckEventCompletion() {
    bool bAllCompleted = true;
    for (int i = 0; i < m_ActiveResumeConditions.Count(); i++) {
        CChoreoEvent* pEvent = m_ActiveResumeConditions[i];
        bAllCompleted = bAllCompleted && pEvent->CheckProcessing(m_pIChoreoEventCallback, this, m_flCurrentTime);
    }
    return bAllCompleted;
}

bool CChoreoScene::GetPlayingSoundName(char* pchBuff, int iBuffLength) {
    for (int i = 0; i < m_Events.Count(); i++) {
        CChoreoEvent* pEvent = m_Events[i];
        if (pEvent->GetType() == CChoreoEvent::SPEAK && pEvent->IsProcessing()) {
            const char* pszSoundName = pEvent->GetParameters();
            _V_strncpy(pchBuff, pszSoundName, iBuffLength);
            return true;
        }
    }
    return false;
}

bool CChoreoScene::HasUnplayedSpeech() {
    for (int i = 0; i < m_Events.Count(); i++) {
        CChoreoEvent* pEvent = m_Events[i];
        if (pEvent->GetType() == CChoreoEvent::SPEAK) {
            if (pEvent->GetStartTime() > m_flCurrentTime) {
                return true;
            }
        }
    }
    return false;
}

void CChoreoScene::ResumeSimulation() {
    if (m_nLastPauseEvent >= 0 && m_nLastPauseEvent < m_PauseEvents.Count()) {
        CUtlVector<CChoreoEvent*> vecRelatedEvents;
        CChoreoEvent* pPauseEvent = m_PauseEvents[m_nLastPauseEvent];
        pPauseEvent->GetStartTime();
        pPauseEvent->AppendRelatedEvents(vecRelatedEvents);

        for (int i = 0; i < vecRelatedEvents.Count(); i++) {
            vecRelatedEvents[i]->DispatchStop(m_pIChoreoEventCallback, this, m_flCurrentTime);
        }
    }

    m_ActiveResumeConditions.RemoveAll();
    m_nLastPauseEvent = -1;
}

void CChoreoScene::choreoprintf(int nLevel, const char* pszFormat, ...) {
    char szText[2048];
    va_list args;
    va_start(args, pszFormat);
    V_vsnprintf(szText, sizeof(szText), pszFormat, args);
    va_end(args);

    while (nLevel > 0) {
        nLevel--;
        if (m_pfnPrint) {
            (*m_pfnPrint)("  ");
        } else {
            printf("  ");
        }
        if (LoggingSystem_IsChannelEnabled(m_nLoggingChannel, LS_WARNING)) {
            LoggingSystem_Log(m_nLoggingChannel, LS_WARNING, "  ");
        }
    }

    if (m_pfnPrint) {
        (*m_pfnPrint)(szText);
    } else {
        printf("%s", szText);
    }
    if (LoggingSystem_IsChannelEnabled(m_nLoggingChannel, LS_WARNING)) {
        LoggingSystem_Log(m_nLoggingChannel, LS_WARNING, "%s", szText);
    }
}
