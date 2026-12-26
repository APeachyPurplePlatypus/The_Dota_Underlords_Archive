// src: RTTI (.?AVCTimeline@@), schema CTimeline (sizeof 0x268, base IntervalTimer @ +0x0)
// server.dll:0x44abe0 (897 B) - CTimeline::operator=

#include <functional>
#include <stddef.h>
#include <stdint.h>

#define GAME_DLL
#include "source2/server_entities.h"

template <class T, int COUNT>
struct CNetworkArrayBase {
    T m_Value[COUNT];
};

class CTimeline : public IntervalTimer {
public:
    typedef CTimeline ThisClass;

    CNetworkArrayBase<float, 64> m_flValues;        // +0x010
    CNetworkArrayBase<int32_t, 64> m_nValueCounts;  // +0x110
    CNetworkVar(int32_t, m_nBucketCount);       // +0x210
    CNetworkVar(float, m_flInterval);           // +0x214
    CNetworkVar(float, m_flFinalValue);         // +0x218
    CNetworkVar(int32_t, m_nCompressionType);   // +0x21c
    CNetworkVar(bool, m_bStopped);              // +0x220
    std::function<void()> m_fnCallback;         // +0x228 (guess: callback field name)

    CTimeline& operator=(const CTimeline& src);
};
static_assert(sizeof(CTimeline) == 0x268, "CTimeline size");

CTimeline& CTimeline::operator=(const CTimeline& src) = default;
