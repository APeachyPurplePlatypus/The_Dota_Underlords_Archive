// src: str "%.0f fps - %s\n"; public Source SDK game/client/perfvisualbenchmark.cpp CPerfVisualBenchmark::Print.
#include "../../include/source2/client_perf_visual_benchmark.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);

// client.dll:0x86f9e0 (386 B). Prints the runs from the fastest to the slowest.
void PerfVisualBenchmark_PrintResults(CPerfVisualBenchmark* pBench) {
    for (int i = 0; i < pBench->m_Samples.Count(); i++) {
        int nFastest = 0;
        for (int j = 0; j < pBench->m_Samples.Count(); j++) {
            if (pBench->m_Samples[j].m_flFPS > pBench->m_Samples[nFastest].m_flFPS) {
                nFastest = j;
            }
        }
        Msg("%.0f fps - %s\n", pBench->m_Samples[nFastest].m_flFPS, pBench->m_Samples[nFastest].m_pDescription);
        pBench->m_Samples[nFastest].m_flFPS = -1.0f;
    }
}
