// src: public Source SDK 2013 game/shared/choreoscene.cpp: CChoreoScene::ReconcileTags (server.dll:0xb06ff0)
//      and the deletion of the scene objects (server.dll:0xb07540)

#include "source2/choreo_scene.h"

// src: server.dll:0x1253728, public SDK s_bEditingDisabled
extern bool s_bEditingDisabled;

inline float CChoreoScene::FindStopTime() {
    if (m_flPrecomputedStopTime != 0.0f) {
        return m_flPrecomputedStopTime;
    }

    float lasttime = 0.0f;
    int c = m_Events.Count();
    for (int i = 0; i < c; i++) {
        CChoreoEvent* e = m_Events[i];
        float checktime = e->HasEndTime() ? e->GetEndTime() : e->GetStartTime();
        if (checktime > lasttime) {
            lasttime = checktime;
        }
    }
    return lasttime;
}

void CChoreoScene::ReconcileTags() {
    ReconcileGestureTimes();

    for (int i = 0; i < m_Actors.Count(); i++) {
        CChoreoActor* a = m_Actors[i];
        if (!a) {
            continue;
        }
        for (int j = 0; j < a->GetNumChannels(); j++) {
            CChoreoChannel* c = a->GetChannel(j);
            if (c) {
                c->ReconcileGestureTimes();
            }
        }
    }

    for (int i = 0; i < m_Actors.Count(); i++) {
        CChoreoActor* a = m_Actors[i];
        if (!a) {
            continue;
        }
        for (int j = 0; j < a->GetNumChannels(); j++) {
            CChoreoChannel* c = a->GetChannel(j);
            if (c) {
                c->ReconcileCloseCaption();
            }
        }
    }

    m_bitvecHasEventOfType.ClearAll();
    for (int i = 0; i < m_Actors.Count(); i++) {
        CChoreoActor* a = m_Actors[i];
        if (!a) {
            continue;
        }
        for (int j = 0; j < a->GetNumChannels(); j++) {
            CChoreoChannel* c = a->GetChannel(j);
            if (!c) {
                continue;
            }
            for (int k = 0; k < c->GetNumEvents(); k++) {
                CChoreoEvent* e = c->GetEvent(k);
                if (e) {
                    m_bitvecHasEventOfType.Set(e->GetType());
                }
            }
        }
    }

    if (s_bEditingDisabled) {
        m_flPrecomputedStopTime = FindStopTime();
    }
}

void CChoreoScene::DeleteSceneObjects() {
    for (int i = 0; i < m_Actors.Count(); i++) {
        delete m_Actors[i];
    }
    for (int i = 0; i < m_Channels.Count(); i++) {
        delete m_Channels[i];
    }
    for (int i = 0; i < m_Events.Count(); i++) {
        delete m_Events[i];
    }
    m_Actors.Purge();
    m_Channels.Purge();
    m_Events.Purge();
}
