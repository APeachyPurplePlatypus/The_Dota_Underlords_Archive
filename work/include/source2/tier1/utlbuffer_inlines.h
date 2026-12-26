#pragma once
// Header-inline CUtlBuffer members for units in which the shipped code expands them.
// src: public SDK tier1/utlbuffer.h; expanded twice in CUtlOctree::Unserialize (server.dll:0xbf79e0), which returns the
//      16-bit zero of GetUnsignedShort when the text cannot be read (`movzx eax,bx`).
// utlbuffer.h only declares them, because other units call the out-of-line readers (host.dll:0x289650,
// client.dll:0x665a50 / 0x665920); do not include this file where the shipped code calls them.

#include "utlbuffer.h"

inline unsigned short CUtlBuffer::GetUnsignedShort() {
    unsigned short us;
    GetType(us);
    return us;
}

// NOTE: text mode reads a number, not one character
inline unsigned char CUtlBuffer::GetUnsignedChar() {
    unsigned char c;
    if (!IsText()) {
        GetTypeBin(c);
    } else {
        c = (unsigned char)GetUnsignedShort();
    }
    return c;
}

// src: public SDK tier1/utlbuffer.h; text form "%hu" at the seven expansions in the KeyValues binary writer
//      (server.dll:0xbe8450).
template <>
inline const char* GetFmtStr<unsigned char>(int nRadix, bool bPrint) { return "%hu"; }

inline void CUtlBuffer::PutUnsignedChar(unsigned char uc) { PutType(uc); }
