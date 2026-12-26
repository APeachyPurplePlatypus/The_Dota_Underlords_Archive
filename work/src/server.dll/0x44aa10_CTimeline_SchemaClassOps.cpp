// src: RTTI (.?AVCTimeline@@), schema CTimeline (sizeof 0x268, base IntervalTimer @ +0x0);
//      server.dll:0x44aa10 (464 B, 3 chunks): SchemaVirtualValueClassDeleteOps<CTimeline>
#include <functional>
#include <stddef.h>
#include <stdint.h>

#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

template <class T, int COUNT>
struct CNetworkArrayBase {
    T m_Value[COUNT];
};

class CTimeline : public IntervalTimer {
public:
    typedef CTimeline ThisClass;

    CTimeline() { ClearValues(); }
    void ClearValues(); // src: server.dll:0x791ec0
    CTimeline& operator=(const CTimeline& src); // src: server.dll:0x44abe0

    CNetworkArrayBase<float, 64> m_flValues;        // +0x010
    CNetworkArrayBase<int32_t, 64> m_nValueCounts;  // +0x110
    CNetworkVar(int32_t, m_nBucketCount);           // +0x210
    CNetworkVar(float, m_flInterval);               // +0x214
    CNetworkVar(float, m_flFinalValue);             // +0x218
    CNetworkVar(int32_t, m_nCompressionType);       // +0x21c
    CNetworkVar(bool, m_bStopped);                  // +0x220
    std::function<void()> m_fnCallback;             // +0x228
};
static_assert(sizeof(CTimeline) == 0x268, "CTimeline size");

template void* SchemaVirtualValueClassDeleteOps<CTimeline>(int, void*, const void*);
