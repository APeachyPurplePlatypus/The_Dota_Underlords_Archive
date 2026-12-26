// public/tier1/utlbuffer.h - out-of-line copies of the header-inline CUtlBuffer 16-bit readers.
// src: public/tier1/utlbuffer.h (Source SDK): GetShort / GetUnsignedShort over GetType<T>.
//      imp:tier0.dll!V_strtoi64 (GetShort: server.dll:0x869d47, client.dll:0x855517) / V_strtoui64
//      (GetUnsignedShort: server.dll:0xa55a37, client.dll:0x665a27) tell the two apart; the code is otherwise identical.
// owner: ty1 b - each passes its this to CUtlBuffer::CheckGet / CheckArbitraryPeekGet.
// server.dll:0x869c40 / client.dll:0x855410 GetShort (291 B), server.dll:0xa55930 / client.dll:0x665920
// GetUnsignedShort (291 B). All four copies sit in the game range: 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
// The shared header only declares the two members (it keeps the bodies the shipped code always inlines).
#include "../../include/source2/tier1/utlbuffer.h"

short CUtlBuffer::GetShort() {
    short s;
    GetType(s);
    return s;
}

unsigned short CUtlBuffer::GetUnsignedShort() {
    unsigned short s;
    GetType(s);
    return s;
}
