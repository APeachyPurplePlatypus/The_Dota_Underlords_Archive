#pragma once
#include <functional>
#include <string.h>
#include "source2/server_entities.h"

// src: schema CTimeline, RTTI .?AVCTimeline@@, server.dll:0x44aa10.
class CTimeline : public IntervalTimer {
public:
    typedef CTimeline ThisClass;
    static constexpr int MaxBuckets = 64;

    CTimeline() { ClearValues(); }
    void ClearValues();
    CTimeline& operator=(const CTimeline& src);

    template <typename T, size_t FieldOffset>
    struct BucketArray {
        void Set(CTimeline* owner, int index, const T& value) {
            if (memcmp(&m_Value[index], &value, sizeof(T)) != 0) {
                int16_t invalidFieldPath = -1;
                owner->NetworkStateChanged(FieldOffset, index, ChangeAccessorFieldPathIndex_t(invalidFieldPath));
                m_Value[index] = value;
            }
        }

        T m_Value[MaxBuckets];
    };

    BucketArray<float, 0x10> m_flValues;
    BucketArray<int32_t, 0x110> m_nValueCounts;
    CNetworkVar(int32_t, m_nBucketCount);
    CNetworkVar(float, m_flInterval);
    CNetworkVar(float, m_flFinalValue);
    CNetworkVar(int32_t, m_nCompressionType);
    CNetworkVar(bool, m_bStopped);
    std::function<void()> m_fnCallback; // src: guess - callback type from server.dll:0x44abe0
};
static_assert(sizeof(CTimeline) == 0x268, "CTimeline size");
