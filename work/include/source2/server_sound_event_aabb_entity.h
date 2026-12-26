#pragma once
// src: RTTI (.?AVCSoundEventAABBEntity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CSoundEventAABBEntity 0x508 [2 fields], base CSoundEventEntity 0x4f0);
//      reads server_sound_event_entity.h read-only.
// Standalone Source 2 server CSoundEventAABBEntity header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "server_sound_event_entity.h"

namespace SoundEventAABBDetail {

void BaseSoundEventSpawn(CSoundEventEntity* pSelf); // src: server.dll:0x95b480

} // namespace SoundEventAABBDetail

// ---- CSoundEventAABBEntity (schema server.dll.json: sizeof 0x508, 2 fields, base frozen CSoundEventEntity 0x4f0) ----
class CSoundEventAABBEntity : public CSoundEventEntity {
public:
    void UpdateAABBExtents(); // src: server.dll:0x95c560
    void Activate();          // server.dll:0x95ca20 (27 B)

    Vector m_vMins; // +0x4f0
    Vector m_vMaxs; // +0x4fc
};
static_assert(offsetof(CSoundEventAABBEntity, m_vMins) == 0x4f0, "CSoundEventAABBEntity::m_vMins");
static_assert(offsetof(CSoundEventAABBEntity, m_vMaxs) == 0x4fc, "CSoundEventAABBEntity::m_vMaxs");
static_assert(sizeof(CSoundEventAABBEntity) == 0x508, "CSoundEventAABBEntity size");
