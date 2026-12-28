#pragma once
// src: schema (work/schemas/server.dll.json: CEnvEntityMaker 0x4e0, 11 fields, base CPointEntity); RTTI
//      .?AVCEnvEntityMaker@@; method names from the script class description (0x81f800: "SpawnEntity" /
//      "SpawnEntityFromScript") and from Source SDK 2013 game/server/env_entity_maker.cpp.
#include "server_entities.h"

extern const Vector vec3_invalid; // src: server.dll:0x1134bf0 (FLT_MAX in each component); Source SDK mathlib name
extern QAngle vec3_angle;         // src: server.dll:0x12557b0

class CPointTemplate;
struct inputdata_t; // source2/variant.h

// src: public Source SDK env_entity_maker.cpp SF_ENTMAKER_*
enum {
    SF_ENTMAKER_AUTOSPAWN = 0x0001,
    SF_ENTMAKER_WAITFORDESTRUCTION = 0x0002,
    SF_ENTMAKER_IGNOREFACING = 0x0004,
    SF_ENTMAKER_CHECK_FOR_SPACE = 0x0008,
    SF_ENTMAKER_CHECK_PLAYER_LOOKING = 0x0010,
};

class CEnvEntityMaker : public CPointEntity {
public:
    void SpawnEntity(Vector vecAlternateOrigin = vec3_invalid, QAngle vecAlternateAngles = vec3_angle); // src: server.dll:0x81e9e0
    void SpawnEntityFromScript(); // src: server.dll:0x81eb80
    bool HasRoomToSpawn();        // server.dll:0x81edb0; public Source SDK name
    bool IsPlayerLooking();       // server.dll:0x81f190; public Source SDK name
    void CheckSpawnThink();       // server.dll:0x81f330 (data description 0x81d970)
    CPointTemplate* FindTemplate();                              // server.dll:0x81e1b0
    void InputForceSpawn(inputdata_t& inputdata);               // server.dll:0x81f440 (data description 0x81d970)
    void InputForceSpawnAtEntityOrigin(inputdata_t& inputdata); // server.dll:0x81f520 (data description 0x81d970)

    bool HasSpawnFlags(uint32_t nFlags) const { return (m_spawnflags & nFlags) != 0; } // public Source SDK baseentity.h

    Vector m_vecEntityMins;               // +0x440
    Vector m_vecEntityMaxs;               // +0x44c
    CBaseHandle m_hCurrentInstance;       // +0x458
    CBaseHandle m_hCurrentBlocker;        // +0x45c
    Vector m_vecBlockerOrigin;            // +0x460
    QAngle m_angPostSpawnDirection;       // +0x46c
    float m_flPostSpawnDirectionVariance; // +0x478
    float m_flPostSpawnSpeed;             // +0x47c
    bool m_bPostSpawnUseAngles;           // +0x480
    CUtlSymbolLarge m_iszTemplate;        // +0x488
    CEntityOutput m_pOutputOnSpawned;     // +0x490
    CEntityOutput m_pOutputOnFailedSpawn; // +0x4b8
};
static_assert(offsetof(CEnvEntityMaker, m_iszTemplate) == 0x488, "CEnvEntityMaker::m_iszTemplate");
static_assert(sizeof(CEnvEntityMaker) == 0x4e0, "CEnvEntityMaker size");
