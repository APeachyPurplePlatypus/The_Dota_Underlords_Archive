// src: str `C:\buildworker\dac_rel_win64\build\src\mathlib\mathlib.cpp` (line 0x12f1, "MathLib_Init",
//      "SSE and SSE2 are required.", "-sse2", "-sse3", "-sse4", "-avx");
//      host.dll:0x29ad30, server.dll:0xb8be00, client.dll:0xad96c0 (559B, 4-chunk CHAININFO, 3-DLL shared).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include "source2/tier1/tier1_mathlib_init.h"

void MathLib_Init() {
    if (!s_bMathLibInitialized || s_bAllowReinit) {
        const CPUInformation* pCPU = GetCPUInformation();
        if (!pCPU->m_bSSE || !pCPU->m_bSSE2) {
            UTL_ERROR(
                "C:\\buildworker\\dac_rel_win64\\build\\src\\mathlib\\mathlib.cpp",
                0x12f1,
                "MathLib_Init",
                "SSE and SSE2 are required.");
        }
        if (pCPU->m_bSSE3) {
            g_nSSELevel = 30;
        }
        if (pCPU->m_bSSE41) {
            g_nSSELevel = 40;
        }
        if (pCPU->m_bSSE42) {
            g_nSSELevel = 42;
        }
        if (pCPU->m_bAVX) {
            g_nSSELevel = 50;
        }
        if (CommandLine()->CheckParm("-sse2")) {
            g_nSSELevel = 20;
        }
        if (CommandLine()->CheckParm("-sse3")) {
            g_nSSELevel = 30;
        }
        if (CommandLine()->CheckParm("-sse4")) {
            g_nSSELevel = 40;
        }
        if (CommandLine()->CheckParm("-avx")) {
            g_nSSELevel = 50;
        }
        Plat_SetDenormalsAreZero();
        s_bMathLibInitialized = true;
        s_bAllowReinit = false;
        MathLib_InitRandomTable(0x31415926);
    }
}
