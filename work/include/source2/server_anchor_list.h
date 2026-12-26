#pragma once
// src: RTTI (.?AVCAnchorList@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!g_pMemAlloc);
//      reads entity_common.h & tier1/utlmemory.h read-only.
// Standalone Source 2 server CAnchorList header.

#include <stddef.h>
#include <stdint.h>

#include "entity_common.h"

// ---- CAnchorList (inherits frozen CBaseGameSystem 0x18) ----
class CAnchorList : public CBaseGameSystem {
public:
    void LevelShutdownPostEntity(); // server.dll:0x3e5510 (71 B, exact-refs)

    CUtlVectorRaw m_vecAnchors; // +0x18..+0x30
};
static_assert(offsetof(CAnchorList, m_vecAnchors) == 0x18, "CAnchorList::m_vecAnchors");
static_assert(sizeof(CAnchorList) == 0x30, "CAnchorList size");
