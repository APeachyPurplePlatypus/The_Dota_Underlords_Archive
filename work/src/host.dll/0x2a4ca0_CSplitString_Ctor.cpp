// src: tier1/strtools.cpp (`host.dll:0x2a4ca0..0x2a4cd0`, CSplitString::CSplitString(const char*, const char*), 48 B)
// Reconstructed Source 2 Translation Unit: Tier 1 CSplitString single-separator constructor.
// Canonical recipe: area=tier1 (`14.29.30148`, `--profile valve`, flags=["/Ob3", "/fp:fast", "/Iwork/include"]).

#include "source2/tier1/splitstring.h"

CSplitString::CSplitString(const char* pString, const char* pSeparator) { // src: host.dll:0x2a4ca0 (48 B)
    Construct(pString, &pSeparator, 1);
}
