#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\mathlib\mathlib.cpp` (line 0x12f1, "MathLib_Init",
//      "SSE and SSE2 are required.", "-sse2", "-sse3", "-sse4", "-avx");
//      imp:tier0.dll!GetCPUInformation, CommandLine, Plat_SetDenormalsAreZero;
//      host.dll:0x29ad30, server.dll:0xb8be00, client.dll:0xad96c0 (559B, 4-chunk CHAININFO, 3-DLL shared)
// Reconstructed Source 2 mathlib initialization interface (reuses read-only tier1/utlmemory.h & tier0_commandline.h).

#include <stdint.h>
#include <stddef.h>

#include "utlmemory.h"
#include "../tier0_commandline.h"

// src: public/tier0/platform.h CPUInformation (host.dll:0x29ad30)
struct CPUInformation {
    int32_t m_Size;         // +0x00
    uint16_t m_nLogicalProcessors;  // +0x04 public SDK name; read as a word at server.dll:0xb440eb
    uint16_t m_nPhysicalProcessors; // +0x06 public SDK name by position
    uint8_t m_bRDTSC : 1;   // +0x08 bit 0
    uint8_t m_bCMOV : 1;    // +0x08 bit 1
    uint8_t m_bFCMOV : 1;   // +0x08 bit 2
    uint8_t m_bMMX : 1;     // +0x08 bit 3
    uint8_t m_bSSE : 1;     // +0x08 bit 4
    uint8_t m_bSSE2 : 1;    // +0x08 bit 5
    uint8_t m_b3DNow : 1;   // +0x08 bit 6
    uint8_t m_bHT : 1;      // +0x08 bit 7
    uint8_t m_bSSE4a : 1;   // +0x09 bit 0
    uint8_t m_bSSE3 : 1;    // +0x09 bit 1
    uint8_t m_bSSSE3 : 1;   // +0x09 bit 2
    uint8_t m_bReserved : 1;// +0x09 bit 3
    uint8_t m_bSSE41 : 1;   // +0x09 bit 4
    uint8_t m_bSSE42 : 1;   // +0x09 bit 5
    uint8_t m_bAVX : 1;     // +0x09 bit 6
    uint8_t m_bAVX2 : 1;    // +0x09 bit 7
};

extern "C" {
__declspec(dllimport) const CPUInformation* GetCPUInformation(); // src: imp:tier0.dll!GetCPUInformation
__declspec(dllimport) void Plat_SetDenormalsAreZero();           // src: imp:tier0.dll!Plat_SetDenormalsAreZero
}

extern bool s_bMathLibInitialized;
extern bool s_bAllowReinit;
extern int g_nSSELevel;

void MathLib_InitRandomTable(int nSeed);
void MathLib_Init();
