#pragma once
// SpawnGroupDebugOverlays_t: the debug overlays of one spawn group, in its own header so that a source can use it with either hash
// table header. CDebugOverlayGameSystem keeps them in a table whose key is a CUtlStringToken (client.dll:0x6d9a10 takes the key
// from CSpawnGroupMgrGameSystem::GetWorldGroupId, 0x2caba0).
// guess: every name.
#include <stdint.h>

class IDebugOverlay;

struct SpawnGroupDebugOverlays_t {
    SpawnGroupDebugOverlays_t() : m_pOverlay(nullptr), m_pPausedOverlay(nullptr), m_nScope(0), m_nRefCount(0) {} // client.dll:0x721900

    IDebugOverlay* m_pOverlay;       // +0x00
    IDebugOverlay* m_pPausedOverlay; // +0x08
    int32_t m_nScope;                // +0x10
    int32_t m_nRefCount;             // +0x14 spawn group loads (0x6d9a10) minus unloads (0x6d9a60)
};
static_assert(sizeof(SpawnGroupDebugOverlays_t) == 0x18, "SpawnGroupDebugOverlays_t size");
