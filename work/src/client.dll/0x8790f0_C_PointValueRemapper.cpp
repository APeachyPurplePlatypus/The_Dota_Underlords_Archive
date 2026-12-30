// src: schema - C_PointValueRemapper, client.dll:0x8790f0
#include "source2/client_point_value_remapper.h"

C_PointValueRemapper::C_PointValueRemapper() {
    constexpr float defaultChangeLimit = 1000.0f;
    constexpr float defaultTriggerDistance = 1000.0f;
    constexpr float noPreviousValue = -1.0f;

    m_bDisabled = false;
    m_bDisabledOld = false;
    m_bUpdateOnClient = true;
    m_flMaximumChangePerSecond = defaultChangeLimit;
    m_flDisengageDistance = defaultTriggerDistance;
    m_flEngageDistance = defaultTriggerDistance;
    m_bRequiresUseKey = false;
    m_flCurrentMomentum = 0.0f;
    m_flRatchetOffset = 0.0f;
    m_flInputOffset = 0.0f;
    m_bEngaged = false;
    m_bFirstUpdate = true;
    m_flPreviousValue = noPreviousValue;
    m_flPreviousUpdateTickTime = 0.0f;
}
