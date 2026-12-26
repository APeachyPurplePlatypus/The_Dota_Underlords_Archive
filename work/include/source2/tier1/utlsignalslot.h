#pragma once
// src: RTTI .?AVCUtlSlot@@; str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlsignalslot.h" (server.dll:0xc93360). The header is
//      not in the public SDK branches, so the member names are guesses from what the destructor does (server.dll:0xb46f0).
#include <stddef.h>
#include <stdint.h>

#include "../tier0_fastmutex.h"
#include "utlvector.h"

class CUtlSignaller_Base; // a receiver and the function that it is told with that a slot is gone (server.dll:0xb4760)

struct CUtlSlot {
    ~CUtlSlot(); // server.dll:0xb46f0, client.dll:0x2598d0

    CUtlVector<CUtlSignaller_Base*> m_ConnectedSignallers; // +0x00
    CThreadFastMutex m_Mutex;                              // +0x18
    uint64_t m_unk28 = 0;                                  // +0x28 cleared by the constructors, not read by the destructor
    uint64_t m_unk30 = 0;                                  // +0x30
};
static_assert(offsetof(CUtlSlot, m_Mutex) == 0x18, "CUtlSlot::m_Mutex offset");
static_assert(sizeof(CUtlSlot) == 0x38, "CUtlSlot size");
