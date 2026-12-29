#pragma once
// src: RTTI (.?AVC_FogController@@, .?AVC_BaseEntity@@ in client.dll);
//      schema (work/schemas/client.dll.json C_FogController, sizeof 1344, 3 fields: m_fog, m_bUseAngles, m_iChangedVariables).
// Canonical Source 2 C_FogController header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

extern void FogController_BaseEntityOnSpawned(C_BaseEntity* pEnt); // src: client.dll:0x7c5380 (C_BaseEntity vtable slot 9)

class C_FogController : public C_BaseEntity {
public:
    fogparams_t m_fog;           // +0x4d8 (1240)
    bool m_bUseAngles;           // +0x538 (1336)
    int32_t m_iChangedVariables; // +0x53c (1340)

    // src: public Source SDK game/client/c_env_fog_controller.cpp; client.dll:0x28b080 (271 B)
    void SetLerpValues();
    // src: RTTI C_FogController vtable 0xd6bd28 slot 9 (client.dll:0x28a5e0, 218 B); guess: name
    void OnSpawned();
};
static_assert(offsetof(C_FogController, m_fog) == 0x4d8, "C_FogController::m_fog");
static_assert(offsetof(C_FogController, m_bUseAngles) == 0x538, "C_FogController::m_bUseAngles");
static_assert(offsetof(C_FogController, m_iChangedVariables) == 0x53c, "C_FogController::m_iChangedVariables");
static_assert(sizeof(C_FogController) == 1344, "C_FogController size");
