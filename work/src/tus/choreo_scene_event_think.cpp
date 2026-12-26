// src: public Source SDK 2013 game/shared/choreoscene.cpp CChoreoScene::EventThink (server.dll:0xb06520, client.dll:0xa3aae0)

#include "source2/choreo_scene.h"

enum {
    IN_RANGE = 0,
    BEFORE,
    AFTER
};

static int IsTimeInRange(float t, float starttime, float endtime) {
    if (t > endtime) {
        return AFTER;
    }
    if (t < starttime) {
        return BEFORE;
    }
    return IN_RANGE;
}

static CChoreoEvent* FindPauseBetweenTimes(const CUtlVector<CChoreoEvent*>& pauseEvents, float starttime, float endtime) {
    for (int i = 0; i < pauseEvents.Count(); i++) {
        CChoreoEvent* e = pauseEvents[i];
        if (!e) {
            continue;
        }
        if (IsTimeInRange(e->GetStartTime(), starttime, endtime) == IN_RANGE) {
            return e;
        }
    }
    return nullptr;
}

int CChoreoScene::EventThink(CChoreoEvent* e, float flFrameStartTime, float flFrameEndTime, bool bPlayingForward,
                             PROCESSING_TYPE& disposition) {
    disposition = PROCESSING_TYPE_IGNORE;

    int iret = 0;

    bool hasend = e->HasEndTime();
    float starttime = e->GetStartTime();
    float flOrigStartTime = starttime;
    float endtime = hasend ? e->GetEndTime() : e->GetStartTime();

    if (!bPlayingForward) {
        // Swap intervals
        float temp = flFrameStartTime;
        flFrameStartTime = flFrameEndTime;
        flFrameEndTime = temp;
    }

    // Don't think inactive objects
    if (!e->GetActive()) {
        return iret;
    }
    CChoreoChannel* channel = e->GetChannel();
    if (channel && !channel->GetActive()) {
        return iret;
    }
    CChoreoActor* actor = e->GetActor();
    if (actor && !actor->GetActive()) {
        return iret;
    }

    bool suppressed = false;

    switch (e->GetType()) {
    default:
        break;
    case CChoreoEvent::SUBSCENE:
        if (m_bSubScene) {
            suppressed = true;
        }
        break;
    case CChoreoEvent::SPEAK:
        if (bPlayingForward) {
            starttime -= m_flSoundSystemLatency;
            CChoreoEvent* pause = FindPauseBetweenTimes(m_PauseEvents, starttime, flOrigStartTime);
            if (pause && (flFrameStartTime <= pause->GetStartTime())) {
                pause->AddEventDependency(e);
                suppressed = true;
            }
        }
        break;
    }

    if (suppressed) {
        if (e->IsProcessing()) {
            disposition = PROCESSING_TYPE_STOP;
        }
        return iret;
    }

    if (e->IsProcessing()) {
        int where_is_event = IsTimeInRange(flFrameStartTime, starttime, endtime);
        if (where_is_event == IN_RANGE) {
            disposition = PROCESSING_TYPE_CONTINUE;
            iret = 1;
        } else {
            disposition = PROCESSING_TYPE_STOP;
        }
    } else {
        int where_is_event = IsTimeInRange(flFrameStartTime, starttime, endtime);
        if (where_is_event == IN_RANGE) {
            disposition = e->IsResumeCondition() ? PROCESSING_TYPE_START_RESUMECONDITION : PROCESSING_TYPE_START;
            iret = 1;
        } else if (!hasend) {
            // Single fire event inside this frame
            if (IsTimeInRange(starttime, flFrameStartTime, flFrameEndTime) == IN_RANGE) {
                disposition = PROCESSING_TYPE_START;
                iret = 1;
            }
        }
    }
    return iret;
}
