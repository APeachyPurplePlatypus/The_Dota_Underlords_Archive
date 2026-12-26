// src: schema (work/schemas/server.dll.json: CEnvEntityMaker 0x4e0, base CPointEntity: m_iszTemplate +0x488);
//      RTTI (.?AVCBaseEntity@@, .?AVCPointTemplate@@); str "env_entity_maker %s failed to find template %s.\n"
//      (0xf10b58); public Source SDK game/server/env_entity_maker.cpp; server.dll:0x81e1b0 (199 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_point_template.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

class CEnvEntityMaker : public CPointEntity {
public:
    CPointTemplate* FindTemplate(); // src: guess - resolves m_iszTemplate to CPointTemplate*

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

CPointTemplate* CEnvEntityMaker::FindTemplate() {
    CBaseEntity* pEnt = FindEntityByName(nullptr, m_iszTemplate.String(), this);
    CPointTemplate* pTemplate = dynamic_cast<CPointTemplate*>(pEnt);
    if (!pTemplate) {
        const char* pszTemplate = m_iszTemplate.String();
        Warning("env_entity_maker %s failed to find template %s.\n",
                m_pEntity->m_name ? m_pEntity->m_name : "",
                pszTemplate);
    }
    return pTemplate;
}
