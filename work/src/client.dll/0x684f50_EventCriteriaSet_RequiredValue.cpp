#include "source2/dac_event_challenges.h"

// src: guess - client.dll:0x684f50 searches this set before its children.
uint32_t EventCriteriaSet_t::RequiredValue(EEventCriteriaType type, uint32_t target) const {
    constexpr uint32_t kNoRequirement = 0;

    for (const auto& criterion : m_vecCriteria) {
        if (criterion.m_eType == type && criterion.m_nTarget == target)
            return criterion.m_vecValues[0];
    }

    for (const auto& child : m_vecChildSets) {
        const uint32_t value = child.RequiredValue(type, target);
        if (value != kNoRequirement)
            return value;
    }
    return kNoRequirement;
}
