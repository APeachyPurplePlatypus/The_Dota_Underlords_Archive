#pragma once
// src: RTTI (.?AVCPerfVisualBenchmark@@, .?AVIGameSystem@@ in client.dll:0x86f2f0)
// Canonical Source 2 CPerfVisualBenchmark header (reads entity_common.h & gameeventmanager.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"
#include "entity_common.h"
#include "tier1/utlvector.h"

class CPerfVisualBenchmark : public IGameSystem {
public:
    struct RunInfo_t {
        const char* m_pVarName;
        const char* m_pOnVal;
        const char* m_pOffVal;
        const char* m_pDescription;
        float m_flTime;
        float m_flFPS; // src: client.dll:0x86f8d8 Update stores frames/elapsed at +0x24
    };

    struct RunInfoVector_t : public CUtlVector<RunInfo_t> {
        int AddToTail(const RunInfo_t& run); // src: client.dll:0x8837f0
    };

    uint8_t m_Opaque10[0x08];            // +0x10..+0x18 // RULE-EXCEPTION: filler-member, opaque base prefix before m_Samples (+0x18)
    RunInfoVector_t m_Samples;           // +0x18..+0x30
    bool m_bIsOn;                        // +0x30 src: client.dll:0x86f859, 0x86f963
    int32_t m_nCurrentRun;               // +0x34 src: client.dll:0x86f8c5, 0x86f948
    float m_flTimer;                     // +0x38 src: client.dll:0x86f871, 0x86f889
    float m_flStartTime;                 // +0x3c src: client.dll:0x86f890, 0x86f8a6
    int32_t m_nStartFrame;               // +0x40 src: client.dll:0x86f896, 0x86f8be
    bool m_bHasSavedState;               // +0x44 src: client.dll:0x86f950 (guess: name)
    bool m_bWaiting;                     // +0x45 src: client.dll:0x86f87b, 0x86f8f2 (guess: name)

    bool Init() override;                // src: client.dll:0x86f3a0 (1185 B)
    void v20() override;                 // src: client.dll:0x86f850 (397 B); public SDK PreRender, IGameSystem has no name for slot 20 yet
    ~CPerfVisualBenchmark() override;    // src: client.dll:0x86f2f0
};
static_assert(offsetof(CPerfVisualBenchmark, m_Samples) == 0x18, "CPerfVisualBenchmark::m_Samples");
static_assert(offsetof(CPerfVisualBenchmark, m_bIsOn) == 0x30, "CPerfVisualBenchmark::m_bIsOn");
static_assert(sizeof(CPerfVisualBenchmark) == 0x48, "CPerfVisualBenchmark size");
