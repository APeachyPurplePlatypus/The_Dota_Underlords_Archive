// src: RTTI .?AVCClientPrecacheGameSystem@@ : CAutoGameSystem (slot 7 calls this function); str "cfg/cpu_level_%d_pc.ekv"
// server.dll:0x7fc010 (327 B): announces the quality level files that a client may load. guess: function name
#include <stddef.h>

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int nDestSize, const char* pFormat, ...);

#include "../../include/source2/interfaces/ivengineserver2.h"

// server.dll:0x7fc010
void AddQualityLevelFilesForClients() {
    char szPath[260];
    for (int i = 0; i < 3; ++i) {
        V_snprintf(szPath, sizeof(szPath), "cfg/cpu_level_%d_pc.ekv", i);
        engine->AddClientFile(szPath);
        V_snprintf(szPath, sizeof(szPath), "cfg/cpu_level_%d_pc_ss.ekv", i);
        engine->AddClientFile(szPath);
    }
    for (int i = 0; i < 4; ++i) {
        V_snprintf(szPath, sizeof(szPath), "cfg/gpu_level_%d_pc.ekv", i);
        engine->AddClientFile(szPath);
    }
    for (int i = 0; i < 3; ++i) {
        V_snprintf(szPath, sizeof(szPath), "cfg/mem_level_%d_pc.ekv", i);
        engine->AddClientFile(szPath);
    }
    for (int i = 0; i < 3; ++i) {
        V_snprintf(szPath, sizeof(szPath), "cfg/gpu_mem_level_%d_pc.ekv", i);
        engine->AddClientFile(szPath);
    }
}
