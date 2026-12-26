#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier0\tslist.h`
//      str `CTSListBase::CTSListBase`, `CTSListBase: Misaligned list\n` (server.dll:0x781c10, client.dll:0x2f66d0, 3 ch x2, 207 B x2);
//      reads frozen source2/tier1/utlmemory.h read-only.
// Canonical Source 2 tier0 CTSListBase header.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlmemory.h"

#define TIER0_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier0\\"

struct TSLNodeBase_t {
    TSLNodeBase_t* Next;
};

struct TSLHead_t {
    TSLNodeBase_t* Next;
    int64_t m_nDepthSeq;
};
static_assert(sizeof(TSLHead_t) == 16, "TSLHead_t size");

class CTSListBase {
public:
    CTSListBase(); // src: server.dll:0x781c10, client.dll:0x2f66d0 (3 ch, 207 B)

    // src: public/tier0/tslist.h (Source SDK 2013)
    TSLNodeBase_t* Push(TSLNodeBase_t* pNode); // src: server.dll:0x781b30 (212 B; lock cmpxchg16b on the head)
    TSLNodeBase_t* Pop();
    TSLNodeBase_t* Detach();

    TSLHead_t m_Head;
};
static_assert(sizeof(CTSListBase) == 16, "CTSListBase size");
