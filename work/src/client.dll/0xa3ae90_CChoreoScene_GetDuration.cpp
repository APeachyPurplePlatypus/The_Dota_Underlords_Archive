// src: public Source SDK choreoscene.cpp CChoreoScene::FindStopTime / choreoscene.h CChoreoScene::GetDuration;
//      RTTI vtable of CChoreoScene, slot 2 (client.dll:0xa3ae90)
#include "source2/choreo_scene.h"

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

float CChoreoScene::GetDuration() {
    return FindStopTime();
}
