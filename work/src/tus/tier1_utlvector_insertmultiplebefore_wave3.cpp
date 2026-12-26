// src: public Source SDK tier1/utlvector.h CUtlVector<T, A>::InsertMultipleBefore(int elem, int num)
// Verified out-of-line instantiations across server.dll and client.dll (Wave 3).
// Canonical recipe: area=tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/server_dac_npc_incident.h"
#include "source2/tier1/utlvector.h"

// src: guess - 24-byte zero-initialized sub-object inside 184-byte element (server.dll:0x771e60, client.dll:0x729860)
struct CUtlZeroSubBlock24 {
    void* m_pFirst;
    void* m_pSecond;
    uint64_t m_nThird;
    CUtlZeroSubBlock24() : m_pFirst(nullptr), m_pSecond(nullptr), m_nThird(0) {}
};
static_assert(sizeof(CUtlZeroSubBlock24) == 24, "CUtlZeroSubBlock24 size");

// src: guess - 184-byte element with zeroed sub-object at +0x78, flags at +0x90/+0x94, and out-of-line init helper
//      (server.dll:0x771e60, client.dll:0x729860, 388 B, 3 chunks each)
struct CUtlInitEntry184 {
    uint64_t m_aPrefixWords[15];
    CUtlZeroSubBlock24 m_SubBlock;
    uint32_t m_nStateFlags;
    uint32_t m_nTypeFlags;
    uint64_t m_aSuffixWords[4];

    void InitDefaults();
    CUtlInitEntry184() {
        m_nTypeFlags = 0x07000000u;
        m_nStateFlags = 0u;
        InitDefaults();
    }
};
static_assert(sizeof(CUtlInitEntry184) == 184, "CUtlInitEntry184 size");

// server.dll:0x0c3b50 (613 B, 6 chunks) — CDAC_NPC_Incident (RTTI .?AVCDAC_NPC_Incident@@)
template int CUtlVector<CDAC_NPC_Incident>::InsertMultipleBefore(int, int);
// server.dll:0x771e60 / client.dll:0x729860 (388 B, 3 chunks each)
template int CUtlVector<CUtlInitEntry184>::InsertMultipleBefore(int, int);
