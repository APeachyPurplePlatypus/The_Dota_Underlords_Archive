// src: RTTI .?AVCSceneEntity@@ slot 250; str "automate", "Cancel", "Resume"; Source SDK game/server/sceneentity.cpp
//      CSceneEntity::DispatchPauseScene.
#include "source2/choreo_scene.h"
#include "source2/server_entities.h"
#include <stdlib.h>

struct characterset_t;
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast
extern "C" __declspec(dllimport) const char* V_ParseToken(const char* pszData, char* pszToken, int nTokenSize, bool* pbQuoted, characterset_t* pBreakSet); // src: imp:vstdlib.dll!V_ParseToken

enum { SCENE_ACTION_UNKNOWN = 0, SCENE_ACTION_CANCEL, SCENE_ACTION_RESUME }; // public Source SDK sceneentity.cpp

// server.dll:0x93c130 (339 B)
void CSceneEntity::DispatchPauseScene(CChoreoScene* scene, const char* parameters) {
    // Don't pause during restore, since we'll be restoring the pause state already
    if (m_bRestoring)
        return;

    // FIXME:  Hook this up to AI, etc. somehow, perhaps poll each actor for conditions using scene resume condition iterator
    PausePlayback();

    char token[1024];

    m_bPausedViaInput = false;
    m_bAutomated = false;
    m_nAutomatedAction = SCENE_ACTION_UNKNOWN;
    m_flAutomationDelay = 0.0f;
    m_flAutomationTime = 0.0f;

    // Check for auto resume/cancel
    const char* buffer = parameters;
    buffer = V_ParseToken(buffer, token, sizeof(token), nullptr, nullptr);
    if (!V_stricmp_fast(token, "automate")) {
        buffer = V_ParseToken(buffer, token, sizeof(token), nullptr, nullptr);
        if (!V_stricmp_fast(token, "Cancel"))
            m_nAutomatedAction = SCENE_ACTION_CANCEL;
        else if (!V_stricmp_fast(token, "Resume"))
            m_nAutomatedAction = SCENE_ACTION_RESUME;

        if (m_nAutomatedAction != SCENE_ACTION_UNKNOWN) {
            buffer = V_ParseToken(buffer, token, sizeof(token), nullptr, nullptr);
            m_flAutomationDelay = (float)atof(token);

            if (m_flAutomationDelay > 0.0f) {
                // Success
                m_bAutomated = true;
                m_flAutomationTime = 0.0f;
            }
        }
    }
}
