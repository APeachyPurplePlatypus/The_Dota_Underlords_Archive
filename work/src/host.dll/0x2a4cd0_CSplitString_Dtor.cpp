// src: tier1/strtools.cpp (`host.dll:0x2a4cd0..0x2a4d4e`, CSplitString::~CSplitString(), 126 B)
// Reconstructed Source 2 Translation Unit: Tier 1 CSplitString::~CSplitString().
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, flags=["/Iwork/include"]).

#include "source2/tier1/splitstring.h"

CSplitString::~CSplitString() { // src: host.dll:0x2a4cd0 (126 B)
    if (m_szBuffer) {
        delete[] m_szBuffer;
    }
}
