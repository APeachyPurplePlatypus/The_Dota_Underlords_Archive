// src: schema (CTimeline sizeof=0x268, base IntervalTimer sizeof=0x10),
//      RTTI (.?AVCTimeline@@, .?AVIntervalTimer@@),
//      disasm - client.dll:0x312bf0 (714 B, CTimeline::operator=).

#include <stddef.h>
#include <stdint.h>
#include <functional>

#include "source2/client_networkvar.h"

class IntervalTimer {
public:
    virtual ~IntervalTimer() {}
    CNetworkVarBase<float> m_timestamp; // +0x08
};
static_assert(sizeof(IntervalTimer) == 0x10, "IntervalTimer size");

template <class T, int COUNT>
class CNetworkArrayBase {
public:
    T m_Value[COUNT];
};

class CTimeline : public IntervalTimer {
public:
    CNetworkArrayBase<float, 64> m_flValues;      // +0x10
    CNetworkArrayBase<int32_t, 64> m_nValueCounts;// +0x110
    CNetworkVarBase<int32_t> m_nBucketCount;      // +0x210
    CNetworkVarBase<float> m_flInterval;          // +0x214
    CNetworkVarBase<float> m_flFinalValue;        // +0x218
    CNetworkVarBase<int32_t> m_nCompressionType;  // +0x21c
    CNetworkVarBase<bool> m_bStopped;             // +0x220
    std::function<void()> m_fnCallback;           // +0x228

    CTimeline& operator=(const CTimeline& other);
};
static_assert(offsetof(CTimeline, m_flValues) == 0x10, "m_flValues");
static_assert(offsetof(CTimeline, m_nValueCounts) == 0x110, "m_nValueCounts");
static_assert(offsetof(CTimeline, m_nBucketCount) == 0x210, "m_nBucketCount");
static_assert(offsetof(CTimeline, m_bStopped) == 0x220, "m_bStopped");
static_assert(sizeof(CTimeline) == 0x268, "CTimeline size");

CTimeline& CTimeline::operator=(const CTimeline& other) = default;
