// src: RTTI .?AVCSceneManager@@ slot 24; public Source SDK game/server/sceneentity.cpp (CSceneManager::Think)
// server.dll:0x945e10 (402 B), link-time group of one member like server.dll:0x93de00: the object build stores the
// scene_clientflex flag before it loads the count of scenes, the shipped code and the link load first.
#include "source2/server_scene_manager.h"
#include "source2/entity_handle_parts.h"
#include "../server.dll/include/w204_dac_entity_lookup.h"

extern ConVar scene_clientflex;  // src: server.dll:0x128c900
extern bool g_bSceneClientFlex;  // src: server.dll:0x11d6bf0; guess: name

// The declaration of CSceneEntity has no name for slot 212
class CSceneEntityThink : public CPointEntity {
public:
    virtual void UpdateSceneState();
    virtual void OnSceneFinished(bool cancelled, bool fireoutput);
    virtual void DoThink(float frametime); // slot 212 (+0x6a0), public Source SDK name
};

// server.dll:0x945e10; guess: the simulation event of slot 24
void CSceneManager::v24() {
    g_bSceneClientFlex = !!scene_clientflex.GetInt();

    bool needCleanupPass = false;
    int c = m_ActiveScenes.Count();
    for (int i = 0; i < c; i++) {
        CSceneEntityThink* scene = static_cast<CSceneEntityThink*>(EntityFromHandle(m_ActiveScenes[i]));
        if (!scene) {
            needCleanupPass = true;
            continue;
        }

        scene->DoThink(gpGlobals->m_flFrameTime);

        if (m_ActiveScenes.Count() < c) {
            // Scene removed self while thinking. Adjust iteration.
            c = m_ActiveScenes.Count();
            i--;
        }
    }

    // Now delete any invalid ones
    if (needCleanupPass) {
        for (int i = c - 1; i >= 0; i--) {
            if (EntityFromHandle(m_ActiveScenes[i]))
                continue;

            m_ActiveScenes.Remove(i);
        }
    }
}
