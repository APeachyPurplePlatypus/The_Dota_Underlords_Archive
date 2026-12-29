// src: RTTI .?AV?$CEntitySpawnerAsync@VC_ParticleSystem@@@@ (client.dll),
//      .?AVCSpawnGroupCompletionCallbackGameSystem@@ (client.dll:0x701500);
//      /GL LTCG group linking SpawnAsync (client.dll:0x1b70a0, 482 B) with
//      CSpawnGroupCompletionCallbackGameSystem::AddSpawnGroupEntityCallback (client.dll:0x701500, 519 B)
//      so MSVC eliminates the dead `this` register (rcx) at both call sites.

#define CLIENT_DLL
#include "source2/entity_spawner_async.h"
#include "spawngroup_completion_callbacks.cpp"

class C_ParticleSystem;

template uint32_t CEntitySpawnerAsync<C_ParticleSystem>::SpawnAsync(CEntityInstance* pOwner, const CUtlDelegate<void(CBaseEntity*, CEntityKeyValues*)>& callback); // client.dll:0x1b70a0
