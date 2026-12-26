// src: public/tier1/utlbuffer.h, tier1/utlbuffer.cpp
//      host.dll:0x2a0a60..0x2a0b1e (CUtlBuffer::EnsureCapacity, 190B x3, 5 chunks);
//      3-DLL shared across host, server, client.
// Reconstructed Source 2 Translation Unit: CUtlBuffer::EnsureCapacity.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/tier1/tier1_utlbuffer_ops.h"

void CUtlBufferOps::EnsureCapacity(int num) { // src: host.dll:0x2a0a60 (190B x3, 5 chunks)
    num += 1;
    if (m_Memory.IsExternallyAllocated()) {
        if (IsGrowable() && m_Memory.m_nAllocationCount < num) {
            m_Memory.ConvertToGrowableMemory(0);
        } else {
            num -= 1;
        }
    }
    m_Memory.EnsureCapacity(num);
}
