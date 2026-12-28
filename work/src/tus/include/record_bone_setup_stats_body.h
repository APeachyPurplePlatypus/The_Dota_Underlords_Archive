#pragma once
// Starts a recording of the bone setup statistics; the text of the console commands of the client and the server. skeletoninstance.cpp (str)
#include "source2/bone_setup_stats.h"
#include "source2/client_command_args.h"

#include <stdlib.h>

extern "C" __declspec(dllimport) double Plat_FloatTime(); // src: imp:tier0.dll!Plat_FloatTime

#define SKELETON_INSTANCE_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\skeletoninstance.cpp"

inline void CBoneSetupStats::ResetCounters() {
    m_nAnimationBones = 0;
    m_nParentSpaceBones = 0;
    m_nWorldSpaceBones = 0;
    m_nAnimationCalls = 0;
    m_nParentSpaceCalls = 0;
    m_nWorldSpaceCalls = 0;
}

inline void CBoneSetupStats::StartRecording(double flDuration) {
    CAutoLockT<volatile CThreadFastMutex> lock(m_mutex, SKELETON_INSTANCE_FILE, 0xa97); // volatile: tier0_fastmutex.h
    m_bIsRecording = true;
    double flNow = Plat_FloatTime();
    m_flStartTime = flNow;
    m_flEndTime = flNow + flDuration;
    ResetCounters();
}

inline void RecordBoneSetupStats(const CCommand& args) { // guess: name
    double flDuration = args.ArgC() < 2 ? 1.0 : atof(args[1]);
    g_BoneSetupStats.StartRecording(flDuration);
}
