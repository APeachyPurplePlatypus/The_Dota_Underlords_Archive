// public/tier1/utlbuffer.h - CUtlBuffer::GetUnsignedChar, the copy client.dll keeps at 0x665a50 (77 B).
// src: public/tier1/utlbuffer.h (Source SDK): text mode reads a number through GetUnsignedShort.
// owner: ty1 b - passes its this to CUtlBuffer::CheckGet (client.dll:0xc10510); the text path jumps to
//        CUtlBuffer::GetUnsignedShort (client.dll:0x665920).
// In this copy GetUnsignedShort stays a call (host.dll:0x289650 / server.dll:0xb6a610 are the same member with the
// 16-bit reader expanded); the shared header only declares GetUnsignedShort, so this translation unit gives the
// call form. 14.29.30148 valve /Ob3 /fp:fast.
#include "../../include/source2/tier1/utlbuffer.h"

// NOTE: This is here so that the text-mode version of GetUnsignedChar reads a number, not one character
unsigned char CUtlBuffer::GetUnsignedChar() {
    unsigned char c;
    if (!IsText()) {
        GetTypeBin(c);
    } else {
        c = static_cast<unsigned char>(GetUnsignedShort());
    }
    return c;
}
