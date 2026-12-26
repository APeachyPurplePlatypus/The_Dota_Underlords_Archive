// src: server.dll 0xc38ec0..0xc4aceb: atexit destructors (`.text$yd`, 123 B each) of file-scope
//      CUtlVector<T> objects: ~CUtlVector (RemoveAll, CUtlMemory::Purge) followed by ~CUtlMemory (Purge again),
//      public tier1/utlvector.h + utlmemory.h. One definition per shipped global; the compiler emits one
//      `??__F<name>@@YAXXZ` per object.
// The objects belong to many different translation units; they are gathered here per module until those units
// are reconstructed. Names marked `guess:` are descriptive guesses from the code that reads the object; names
// marked `src:` are the ones recorded sources already use for the same address. Element types are known only
// where a class is named; the destructor code is the same for every trivially destructible element type, so
// the others are declared with `void*` elements (guess).
// Canonical recipe: area=game (14.29, --profile valve, /Ob3 /fp:fast); also identical on 14.29.30037.

#include "../../include/source2/tier1/utlvector.h"

class IGameSystemHost;
// guess: 16-byte game-system slot, declared as in work/include/source2/host_systems.h (that header cannot be
//        included next to tier1/utlmemory.h: its tier0 logging declarations clash)
struct GameSystemSlot_t {
    IGameSystemHost* m_pSystem; // +0x00
    uint64_t m_nFlags;          // +0x08
};

class CDAC_Underlord_Thinker;
class CEnvTimeOfDayPreviewer;
class CTeam;
class IGameSystem;

// src: server.dll:0xc38ec0 (123 B), object at server.dll:0x12be3c0
// guess: only reader FUN_099c14 sits among the CServerAchievementManager methods
static CUtlVector<void*> s_AchievementManagerVector;

// src: server.dll:0xc38f80 (123 B), object at server.dll:0x126f010
// guess: read by CPointClientUIWorldPanel methods
static CUtlVector<void*> s_PointClientUIWorldPanels;

// src: server.dll:0xc39200 (123 B), object at server.dll:0x126f2e8
// guess: read by CInfoDynamicShadowHint::Spawn
static CUtlVector<void*> s_InfoDynamicShadowHints;

// src: server.dll:0xc3acc0 (123 B), object at server.dll:0x12c9858
// guess: readers carry str "!vecRemainingTeams.IsEmpty()" / "CDAC_GM_Duos::FindCombatAssignmentsMatchingCriteria"
static CUtlVector<void*> s_DuosRemainingTeamsScratch;

// src: server.dll:0xc3ad40 (123 B), object at server.dll:0x12c9878
// guess: reader carries str "CDAC_GM_Duos::CalculateCombatAssignments"
static CUtlVector<void*> s_DuosCombatAssignmentsScratch;

// src: server.dll:0xc3b920 (123 B), object at server.dll:0x11efcd0
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector1;

// src: server.dll:0xc3bb70 (123 B), object at server.dll:0x1274078
// src: name from work/include/source2/server_engine_dac_concommands.h (76 readers: FindUnitsInCellRange, CC_DAC_DestroyNPCs, modifiers)
CUtlVector<void*> g_DACActiveNPCs;

// src: server.dll:0xc3c860 (123 B), object at server.dll:0x1276b38
// src: name from work/src/server.dll/include/w140_think_ents.h
CUtlVector<CDAC_Underlord_Thinker*> g_vecUnderlordThinkers;

// src: server.dll:0xc3cb40 (123 B), object at server.dll:0x12a7b38
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector2;

// src: server.dll:0xc3cef0 (123 B), object at server.dll:0x1277a78
// src: name from work/include/source2/server_engine_dac_concommands.h
CUtlVector<CEnvTimeOfDayPreviewer*> g_TimeOfDayPreviewers;

// src: server.dll:0xc3d1b0 (123 B), object at server.dll:0x11f30d8
// src: same object as host.dll:0x39a730 (dynamic initializer server.dll:0x055380 is the twin of host.dll:0x001800)
CUtlVector<GameSystemSlot_t> g_vecHostSystems(0, 4);

// src: server.dll:0xc3d230 (123 B), object at server.dll:0x11f30a8
// src: same object as host.dll:0x39a718 (dynamic initializer server.dll:0x0553c0)
CUtlVector<void*> g_vecActiveHostSystems(0, 4);

// src: server.dll:0xc3d370 (123 B), object at server.dll:0x1277c28
// guess: next global after s_GameSystems (+0x18); a reader carries str "%s:  IGameSystem::LoopInitAllSystems(finish)"
static CUtlVector<void*> s_GameSystemsSecondary;

// src: server.dll:0xc3d480 (123 B), object at server.dll:0x1277c10
// guess: str "IGameSystem::InitAllSystems" (game/gamecore/igamesystem.cpp); public SDK name
static CUtlVector<IGameSystem*> s_GameSystems;

// src: server.dll:0xc3d650 (123 B), object at server.dll:0x1277cb8
// guess: readers carry str "-loose" / "-multiple" / "-toggle" and "Server Physics"
static CUtlVector<void*> s_PhysicsDebugCommandVector;

// src: server.dll:0xc3db20 (123 B), object at server.dll:0x1278b98
// guess: readers carry str "CPhysicsGameSystem::PullKinematicTransformsWorker"
static CUtlVector<void*> s_PhysicsGameSystemVector;

// src: server.dll:0xc3dbc0 (123 B), object at server.dll:0x1278c38
// guess: two readers (FUN_400f10, FUN_40117a) just before the CRenderGameSystem methods
static CUtlVector<void*> s_RenderGameSystemVector;

// src: server.dll:0xc3f1d0 (123 B), object at server.dll:0x127a920
// guess: read by CFogVolume methods, str "Fog Volume %s found at position (%f %f %f)"
static CUtlVector<void*> s_FogVolumes;

// src: server.dll:0xc3f700 (123 B), object at server.dll:0x127ab18
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector3;

// src: server.dll:0xc3fd50 (123 B), object at server.dll:0x127b7a8
// guess: readers FUN_759240 / FUN_75a630 among the CGameSceneNode update functions
static CUtlVector<void*> s_SceneNodeVectorA;

// src: server.dll:0xc3fdd0 (123 B), object at server.dll:0x127b848
// guess: readers FUN_759240 / FUN_75a90f among the CGameSceneNode update functions
static CUtlVector<void*> s_SceneNodeVectorB;

// src: server.dll:0xc3fe50 (123 B), object at server.dll:0x127b8e8
// guess: readers FUN_6fb646 / FUN_75a349 (scene node update)
static CUtlVector<void*> s_SceneNodeVectorC;

// src: server.dll:0xc41fa0 (123 B), object at server.dll:0x127c388
// guess: read by a CInfoSpawnGroupLoadUnload method
static CUtlVector<void*> s_InfoSpawnGroupLoadUnloads;

// src: server.dll:0xc42020 (123 B), object at server.dll:0x127c488
// guess: readers FUN_7daf00..FUN_7db16b between the CBaseEntity input handlers and CEntFireAutoCompletionFunctor
static CUtlVector<void*> s_EntityInputVector;

// src: server.dll:0xc429d0 (123 B), object at server.dll:0x127dc58
// guess: readers follow the CEnvPlayerSurfaceTrigger data description (FUN_8238a0, FUN_82390d)
static CUtlVector<void*> s_EnvPlayerSurfaceTriggers;

// src: server.dll:0xc42bd0 (123 B), object at server.dll:0x127e278
// guess: reader FUN_830ae0 follows CEnvMicrophone::Activate
static CUtlVector<void*> s_EnvMicrophones;

// src: server.dll:0xc43010 (123 B), object at server.dll:0x11f8f28
// guess: only reader FUN_84b3af sits among the CSource2Server methods
static CUtlVector<void*> s_Source2ServerVector;

// src: server.dll:0xc43100 (123 B), object at server.dll:0x11f89a8
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector4;

// src: server.dll:0xc43260 (123 B), object at server.dll:0x11f8a28
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector5;

// src: server.dll:0xc43550 (123 B), object at server.dll:0x127f1b8
// guess: read by CGameWeaponManager and CBaseCombatWeapon methods
static CUtlVector<void*> s_GameWeaponManagerWeapons;

// src: server.dll:0xc43b40 (123 B), object at server.dll:0x1281af8
// guess: read by CMessageEntity methods
static CUtlVector<void*> s_MessageEntities;

// src: server.dll:0xc45050 (123 B), object at server.dll:0x1285de8
// guess: readers carry the path str game/shared/querycache.cpp
static CUtlVector<void*> s_QueryCacheEntries;

// src: server.dll:0xc450d0 (123 B), object at server.dll:0x1285f18
// guess: readers carry str "UpdateQueryCache" (game/shared/querycache.cpp)
static CUtlVector<void*> s_QueryCacheUpdateList;

// src: server.dll:0xc45810 (123 B), object at server.dll:0x12872a8
// src: name from work/src/server.dll/0x380240_CBasePlayer.cpp; public SDK team.cpp `CUtlVector<CTeam*> g_Teams;`
CUtlVector<CTeam*> g_Teams;

// src: server.dll:0xc45950 (123 B), object at server.dll:0x1287348
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector6;

// src: server.dll:0xc45bf0 (123 B), object at server.dll:0x12883d8
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector7;

// src: server.dll:0xc460e0 (123 B), object at server.dll:0x1288d78
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector8;

// src: server.dll:0xc46380 (123 B), object at server.dll:0x1288e18
// src: name from work/include/source2/dac_item_system_g12.h (CDACItemSystem::RegisterListener)
CUtlVector<void*> g_vecDACItemSystemListeners;

// src: server.dll:0xc473c0 (123 B), object at server.dll:0x13097b8
// guess: readers carry str "Finding light intensity..." (nav mesh generation)
static CUtlVector<void*> s_NavGenerationVectorA;

// src: server.dll:0xc47440 (123 B), object at server.dll:0x1309798
// guess: readers carry str "Finding light intensity..." (nav mesh generation)
static CUtlVector<void*> s_NavGenerationVectorB;

// src: server.dll:0xc49b00 (123 B), object at server.dll:0x12500b8
// src: name from work/src/client.dll/0xa34420_CLabelledDebugHelper.cpp (client twin), read by CLabelledDebugHelper::PopDebugScope
CUtlVector<void*> g_vecDebugScopes;

// src: server.dll:0xc49d00 (123 B), object at server.dll:0x1253978
// guess: only reader FUN_b27df3 in the entity system range
static CUtlVector<void*> s_EntitySystemVectorA;

// src: server.dll:0xc49d80 (123 B), object at server.dll:0x1253960
// guess: readers carry str "target input not found" (entity2/entitysystem.cpp)
static CUtlVector<void*> s_EntitySystemVectorB;

// src: server.dll:0xc49e80 (123 B), object at server.dll:0x1254098
// guess: read by GCSDK::FindMsgHandlerById
static CUtlVector<void*> s_GCMsgHandlers;

// src: server.dll:0xc4a170 (123 B), object at server.dll:0x1259db0
// guess: readers FUN_ba06d6 / FUN_ba0a7a in the navlib range
static CUtlVector<void*> s_NavlibVector;

// src: server.dll:0xc4a230 (123 B), object at server.dll:0x125a148
// src: name from work/include/source2/navlib_ext.h (FindNavAttributeByName)
CUtlVector<void*> g_NavAttributes;

// src: server.dll:0xc4ac70 (123 B), object at server.dll:0x125b9a8
// guess: reader carries str "const unsigned int __cdecl Reflection::Object..."
static CUtlVector<void*> s_ReflectionObjectVector;
