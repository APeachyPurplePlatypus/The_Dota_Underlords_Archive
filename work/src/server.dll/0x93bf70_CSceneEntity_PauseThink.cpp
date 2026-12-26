// src: public Source SDK game/server/sceneentity.cpp CSceneEntity::PauseThink; str "PauseThink canceling playback".
#include "source2/choreo_scene.h"
#include "source2/server_entity_handle_lookup.h"

enum { SCENE_ACTION_CANCEL = 1, SCENE_ACTION_RESUME = 2 }; // public Source SDK sceneentity.cpp

// server.dll:0x93bf70 (448 B)
void CSceneEntity::PauseThink() {
    if (!m_pScene)
        return;

    // Stay paused if pause occurred from interrupt
    if (m_bInterrupted)
        return;

    // If entity I/O paused the scene, then it'll have to resume/cancel the scene...
    if (m_bPausedViaInput) {
        // If we're waiting for a resume scene to finish, continue when it's done
        if (m_bWaitingForResumeScene && !EntityInstanceFromHandle(g_pEntityList, m_hWaitingForThisResumeScene)) {
            m_bWaitingForResumeScene = false;
        } else {
            return;
        }
    }

    if (!m_bAutomated) {
        // FIXME:  Game code should check for AI waiting conditions being met, etc.
        bool bAllFinished = m_pScene->CheckEventCompletion();
        if (bAllFinished) {
            // Perform action
            switch (m_nAutomatedAction) {
            case SCENE_ACTION_RESUME:
                ResumePlayback();
                break;
            case SCENE_ACTION_CANCEL:
                ScenePrintf("%s : PauseThink canceling playback\n", m_iszSceneFile.String());
                CancelPlayback();
                break;
            default:
                ResumePlayback();
                break;
            }

            // Reset
            m_bAutomated = false;
            m_nAutomatedAction = 0;
            m_flAutomationDelay = 0.0f;
            m_flAutomationTime = 0.0f;
            m_bPausedViaInput = false;
        }
        return;
    }

    // Otherwise, see if resume/cancel is automatic and act accordingly if enough time has passed
    m_flAutomationTime += gpGlobals->m_flFrameTime;

    if (m_flAutomationDelay > 0.0f && m_flAutomationTime < m_flAutomationDelay)
        return;

    // Perform action
    switch (m_nAutomatedAction) {
    case SCENE_ACTION_RESUME:
        ScenePrintf("%s : Automatically resuming playback\n", m_iszSceneFile.String());
        ResumePlayback();
        break;
    case SCENE_ACTION_CANCEL:
        ScenePrintf("%s : Automatically canceling playback\n", m_iszSceneFile.String());
        CancelPlayback();
        break;
    default:
        ScenePrintf("%s : Unknown action %i, automatically resuming playback\n", m_iszSceneFile.String(), m_nAutomatedAction);
        ResumePlayback();
        break;
    }

    // Reset
    m_bAutomated = false;
    m_nAutomatedAction = 0;
    m_flAutomationDelay = 0.0f;
    m_flAutomationTime = 0.0f;
    m_bPausedViaInput = false;
}
