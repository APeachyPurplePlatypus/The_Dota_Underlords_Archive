#pragma once
// src: RTTI (.?AVCNavConnectionBlockerMgr@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!g_pMemAlloc);
//      reads server_entities.h read-only.
// Standalone Source 2 server CNavConnectionBlockerMgr engine header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

// ---- CNavConnectionBlockerMgr (server.dll engine navigation connection blocker manager) ----
class CNavConnectionBlockerMgr {
public:
    virtual void Clear(); // slot 0 (+0x00), server.dll:0xa09a20 (71 B)

    CUtlVector<CBaseEntity*> m_Blockers; // +0x08
};
static_assert(offsetof(CNavConnectionBlockerMgr, m_Blockers) == 0x08, "CNavConnectionBlockerMgr::m_Blockers");
static_assert(sizeof(CNavConnectionBlockerMgr) == 0x20, "CNavConnectionBlockerMgr size");
