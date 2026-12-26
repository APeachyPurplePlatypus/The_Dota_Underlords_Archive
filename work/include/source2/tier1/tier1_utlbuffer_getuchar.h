#pragma once
// src: public/tier1/utlbuffer.h, tier1/utlbuffer.cpp
//      host.dll:0x289650 (CUtlBuffer::GetUnsignedChar, 3ch CHAININFO 163 B, exact-refs imp:tier0.dll!V_strtoui64)
// Standalone Source 2 tier1 CUtlBuffer::GetUnsignedChar header (reads frozen tier1/utlbuffer.h read-only).

#include "source2/tier1/utlbuffer.h"

struct CUtlBufferCharOps : public CUtlBuffer {
    uint8_t GetUnsignedChar(); // src: host.dll:0x289650 (3ch, 163 B)
};
