// src: RTTI .?AV?$CEntitySpawnerAsync@VCBaseEntity@@@@ (server.dll:0xe35050),
//      .?AVCSpawnGroupCompletionCallbackGameSystem@@ (server.dll:0x742330);
//      /GL LTCG group linking SpawnAsync (server.dll:0x418870, 482 B) with
//      CSpawnGroupCompletionCallbackGameSystem::AddSpawnGroupEntityCallback (server.dll:0x742330, 519 B)
//      so MSVC eliminates the dead `this` register (rcx) at both call sites.

#include "source2/entity_spawner_async.h"
#include "spawngroup_completion_callbacks.cpp"

template uint32_t CEntitySpawnerAsync<CBaseEntity>::SpawnAsync(CEntityInstance* pOwner, const CUtlDelegate<void(CBaseEntity*, CEntityKeyValues*)>& callback); // server.dll:0x418870
