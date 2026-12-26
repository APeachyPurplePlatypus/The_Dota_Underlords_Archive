#pragma once
// src: RTTI (.?AVCInfoSpawnGroupLandmark@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CInfoSpawnGroupLandmark 0x440 [0 fields], base CPointEntity 0x440);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CInfoSpawnGroupLandmark header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

void Server_SpawnGroupLandmarkRemoveKey(CEntityKeyValues* pKV, uint32_t nKeyHash); // src: server.dll:0xb38390

// ---- CInfoSpawnGroupLandmark (schema server.dll.json: sizeof 0x440, 0 fields, base CPointEntity 0x440) ----
class CInfoSpawnGroupLandmark : public CPointEntity {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x3adf50 (176 B)
};
static_assert(sizeof(CInfoSpawnGroupLandmark) == 0x440, "CInfoSpawnGroupLandmark size");
