#include "include/w168_panorama_transition.h"

namespace panorama {

// src: guess - animation lists repeat the last settings for each new, unnamed entry.
void CStylePropertyAnimationProperties::AddEntry() {
    constexpr int controlPointCount = 4;
    constexpr uint16_t unnamedAnimation = 0xffff;
    constexpr uint8_t defaultDirection = 0;
    const int index = m_vecAnimations.AddToTail();
    AnimationProperties_t& entry = m_vecAnimations[index];
    if (index == 0) {
        entry.m_eTimingFunction = k_EAnimationTimingFunctionUnset;
        entry.m_flDuration = k_flUnsetSeconds;
        Vector2D points[controlPointCount];
        GetTimingFunctionControlPoints(entry.m_eTimingFunction, points);
        for (int point = 0; point < controlPointCount; ++point)
            entry.m_curve.m_vecPoints[point] = points[point];
        entry.m_flIterationCount = FLT_MIN;
        entry.m_eDirection = defaultDirection;
        entry.m_flDelay = k_flUnsetSeconds;
    } else {
        entry = m_vecAnimations[index - 1];
        entry.m_symName.m_nId = unnamedAnimation;
    }
}

} // namespace panorama
