#pragma once
// src: RTTI .?AVCEnvPlayerSurfaceTrigger@@; schema work/schemas/server.dll.json (sizeof 0x4a0, base CPointEntity);
//      public Source SDK game/server/env_player_surface_trigger.cpp
#include "source2/server_entities.h"
#include "source2/tier1/utlvector.h"

class CEnvPlayerSurfaceTrigger : public CPointEntity {
public:
    ~CEnvPlayerSurfaceTrigger() override; // server.dll:0x8238a0 (486 B)

    int32_t m_iTargetGameMaterial;                // +0x440
    int32_t m_iCurrentGameMaterial;               // +0x444
    bool m_bDisabled;                             // +0x448
    CEntityIOOutput m_OnSurfaceChangedToTarget;   // +0x450
    CEntityIOOutput m_OnSurfaceChangedFromTarget; // +0x478
};
static_assert(offsetof(CEnvPlayerSurfaceTrigger, m_OnSurfaceChangedToTarget) == 0x450, "m_OnSurfaceChangedToTarget");
static_assert(sizeof(CEnvPlayerSurfaceTrigger) == 0x4a0, "CEnvPlayerSurfaceTrigger size");

extern CUtlVector<CHandle<CEnvPlayerSurfaceTrigger> > g_PlayerSurfaceTriggers; // src: public SDK name; server.dll:0x127dc58
