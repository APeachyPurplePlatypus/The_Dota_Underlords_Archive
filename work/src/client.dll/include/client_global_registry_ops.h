#pragma once
// src: RTTI (.?AVCLabelledDebugHelper@@ in client.dll)
//      disasm (client.dll:0xa36200)
// Client global CUtlVector labelled debug-helper append operation
// (reads frozen tier1/utlvector.h 100% read-only; 0 filler arrays, 0 unrolled spacers, 0 manual vtable fields, 0 ODR).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

struct ClientDebugLabelRecord32_t {
    uint64_t m_nTimeOrFlags;
    const char* m_pszLabel;
    float m_flPosX;
    float m_flPosY;
    float m_flPosZ;
    float m_flDuration;
};
static_assert(sizeof(ClientDebugLabelRecord32_t) == 0x20, "ClientDebugLabelRecord32_t size");

extern CUtlVector<ClientDebugLabelRecord32_t> g_ClientLabelledDebugEntries; // src: client.dll:0x11178e8

class CClientLabelledDebugOps {
public:
    void AppendLabelEntry(const ClientDebugLabelRecord32_t& rEntry); // src: client.dll:0xa36200 (ch=5, 279 B)
};
