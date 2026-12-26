// src: str "%s %s\n", "host_timescale 0", "toggleconsole"; public Source SDK game/client/perfvisualbenchmark.cpp CPerfVisualBenchmark::PreRender.
#include "source2/client_perf_visual_benchmark.h"
#include "source2/client_entities.h" // CGlobalVarsClient
#include "source2/interfaces/ivengineclient2.h"
#include "source2/tier1/convar.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);

extern ConVar cl_mouseenable; // src: client.dll:0x116f890, str "cl_mouseenable" in its constructor call 0x4b140

void PerfVisualBenchmark_PrintResults(CPerfVisualBenchmark* pBench); // src: client.dll:0x86f9e0

// client.dll:0x86f850 (397 B)
void CPerfVisualBenchmark::v20() {
    if (!m_bIsOn) {
        return;
    }
    const CGlobalVarsClient* pGlobals = g_pClientGlobalVars;
    if (pGlobals->m_flRealTime < m_flTimer) {
        return;
    }

    if (m_bWaiting) {
        m_flTimer = pGlobals->m_flRealTime + 2.0f;
        m_flStartTime = pGlobals->m_flRealTime;
        m_nStartFrame = pGlobals->m_nFrameCount;
        m_bWaiting = false;
        return;
    }

    float flTimeDelta = pGlobals->m_flRealTime - m_flStartTime;
    if (flTimeDelta == 0.0f) {
        flTimeDelta = 1.0f;
    }
    m_Samples[m_nCurrentRun].m_flFPS = static_cast<float>(pGlobals->m_nFrameCount - m_nStartFrame) / flTimeDelta;
    m_flTimer = pGlobals->m_flRealTime + 1.5f;
    m_bWaiting = true;

    char szCommand[256];
    if (m_Samples[m_nCurrentRun].m_pVarName) {
        V_snprintf(szCommand, 255, "%s %s\n", m_Samples[m_nCurrentRun].m_pVarName, m_Samples[m_nCurrentRun].m_pOffVal);
        g_pEngineClient->ClientCmd(szCommand);
    }

    m_nCurrentRun++;
    if (m_nCurrentRun == m_Samples.Count()) {
        cl_mouseenable.SetValue(m_bHasSavedState);
        m_bIsOn = false;
        PerfVisualBenchmark_PrintResults(this);
        g_pEngineClient->ClientCmd("host_timescale 0");
        g_pEngineClient->ClientCmd("toggleconsole");
    } else {
        V_snprintf(szCommand, 255, "%s %s\n", m_Samples[m_nCurrentRun].m_pVarName, m_Samples[m_nCurrentRun].m_pOnVal);
        g_pEngineClient->ClientCmd(szCommand);
    }
}
