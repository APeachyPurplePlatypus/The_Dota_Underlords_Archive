// src: str "**COULD NOT CREATE SOUNDENT**\n", "soundent"; public Source SDK world.cpp (CWorld::Precache)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"
#include "source2/entity_spawner.h"
#include "source2/server_gamerules_system.h"

class CWorld;
class CSoundEnt;
extern CSoundEnt* g_pSoundEnt; // server.dll:0x12ba960; public Source SDK soundent.cpp
extern const QAngle vec3_angle;
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

// server.dll:0x85c680 (388 B)
void CGameRulesGameSystem::GameActivate(const EventGameActivate_t& msg) {
    {
        CEntitySpawner<CWorld> spawner;
        spawner.Spawn();
    }

    g_pSoundEnt = reinterpret_cast<CSoundEnt*>(CBaseEntity::Create("soundent", vec3_origin, vec3_angle, nullptr));
    if (!g_pSoundEnt)
        Warning("**COULD NOT CREATE SOUNDENT**\n");

    if (g_pGameRules) {
        g_pGameRules->RuleSlot4(msg);
        g_pGameRules->CreateStandardEntities();
        g_pGameRules->InitDefaultAIRelationships();
    }
}
