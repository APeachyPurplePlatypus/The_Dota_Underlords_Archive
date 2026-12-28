#define GAME_DLL
#include "source2/server_timeline.h"

template <class T, class Changer>
static T& GetForModify(CNetworkVariableBase<T, Changer>& member) {
    Changer::NetworkStateChanged(&member);
    return member.m_Value;
}

// src: guess - server.dll:0x791ec0 clears the timeline while preserving compression settings.
void CTimeline::ClearValues() {
    constexpr float unsetTimestamp = -1.0f;
    constexpr float defaultIntervalSeconds = 0.25f;
    m_timestamp = unsetTimestamp;
    for (int i = 0; i < MaxBuckets; ++i) {
        m_flValues.Set(this, i, 0.0f);
        m_nValueCounts.Set(this, i, 0);
    }
    GetForModify(m_nBucketCount) = 0;
    GetForModify(m_flInterval) = defaultIntervalSeconds;
    GetForModify(m_flFinalValue) = 0.0f;
    GetForModify(m_bStopped) = false;
}
