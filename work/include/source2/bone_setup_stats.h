#pragma once
// How many bones the three steps of the bone setup calculate. src: str "Bone Setup Stats:" and the row names (client.dll:0x76b2f0),
// console command "cl_record_bone_setup_stats" (client.dll:0x76b6c0), "sv_record_bone_setup_stats"
// (server.dll:0x7885b0). Class and member names: guess
#include <stdint.h>

#include "tier0_fastmutex.h"

class CBoneSetupStats {
public:
    bool IsRecording() const { return m_bIsRecording; }
    void StartRecording(double flDuration);
    // Adds one call to a step. The first call after the end of the recording prints the table instead.
    void RecordCall(int nBones, uint64_t& nStepBones, uint64_t& nStepCalls); // client.dll:0x76b2f0

    bool m_bIsRecording;          // +0x00
    CThreadFastMutex m_mutex;     // +0x08
    double m_flStartTime;         // +0x18
    double m_flEndTime;           // +0x20
    uint64_t m_nAnimationBones;   // +0x28
    uint64_t m_nParentSpaceBones; // +0x30
    uint64_t m_nWorldSpaceBones;  // +0x38
    uint64_t m_nAnimationCalls;   // +0x40
    uint64_t m_nParentSpaceCalls; // +0x48
    uint64_t m_nWorldSpaceCalls;  // +0x50

private:
    void PrintStep(const char* pszName, uint64_t nBones, uint64_t nCalls, double flDuration) const;
    void ResetCounters();
};

extern CBoneSetupStats g_BoneSetupStats; // client.dll:0x119b4e0, server.dll:0x12d94f0
