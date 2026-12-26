#pragma once
// src: RTTI CSpawnGroupCompletionCallbackGameSystem (server.dll:0x7426a0 scalar deleting dtor);
//      callers server.dll:0x742190 (appends m_vecPreLoadCallbacks at +0x08) and
//      server.dll:0x742330 (appends m_vecPostLoadCallbacks at +0x20);
//      paired twins server.dll:0x742540 / client.dll:0x701710 (7ch 349 B x2 = 14 rows).
//      Inherits frozen CBaseGameSystem from entity_common.h read-only (zero invented spacer fields).

#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"

struct CSpawnGroupCompletionEntry {
    uint32_t m_hSpawnGroup;                   // +0x00 src: server.dll:0x742564, 0x742674
    CUtlVector<void*> m_vecPreLoadCallbacks;  // +0x08 src: server.dll:0x7421cc, 0x742643
    CUtlVector<void*> m_vecPostLoadCallbacks; // +0x20 src: server.dll:0x742373, 0x742652
    CUtlVector<void*> m_vecUnloadCallbacks;   // +0x38 src: server.dll:0x742661
    int32_t m_nCallbackCount;                 // +0x50 src: server.dll:0x74267b

    CSpawnGroupCompletionEntry() {}
};
static_assert(offsetof(CSpawnGroupCompletionEntry, m_vecPreLoadCallbacks) == 0x08, "m_vecPreLoadCallbacks offset");
static_assert(offsetof(CSpawnGroupCompletionEntry, m_vecPostLoadCallbacks) == 0x20, "m_vecPostLoadCallbacks offset");
static_assert(offsetof(CSpawnGroupCompletionEntry, m_vecUnloadCallbacks) == 0x38, "m_vecUnloadCallbacks offset");
static_assert(offsetof(CSpawnGroupCompletionEntry, m_nCallbackCount) == 0x50, "m_nCallbackCount offset");
static_assert(sizeof(CSpawnGroupCompletionEntry) == 0x58, "CSpawnGroupCompletionEntry size");

class CSpawnGroupCompletionCallbackOps : public CBaseGameSystem {
public:
    int FindOrAddGroup(uint32_t hSpawnGroup);

    CUtlVector<CSpawnGroupCompletionEntry> m_vecGroups; // +0x18 src: server.dll:0x742549, 0x7426b5 (CSpawnGroupCompletionCallbackGameSystem)
};
static_assert(offsetof(CSpawnGroupCompletionCallbackOps, m_vecGroups) == 0x18, "m_vecGroups offset");
static_assert(sizeof(CSpawnGroupCompletionCallbackOps) == 0x30, "CSpawnGroupCompletionCallbackOps size");
