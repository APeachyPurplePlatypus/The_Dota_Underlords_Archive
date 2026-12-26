#pragma once
// src: RTTI (.?AVC_EnvDetailController@@, .?AVC_BaseEntity@@ in client.dll:0x846cf0)
//      schema (work/schemas/client.dll.json C_EnvDetailController sizeof 1248, 2 fields)
// Canonical Source 2 C_EnvDetailController header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "client_entities.h"

class C_EnvDetailController;

extern C_EnvDetailController* g_pEnvDetailController; // src: client.dll:0x118e910

class C_EnvDetailController : public C_BaseEntity {
public:
    float m_flFadeStartDist; // +0x4d8 (1240)
    float m_flFadeEndDist;   // +0x4dc (1244)

    ~C_EnvDetailController() override; // src: client.dll:0x846cf0
};
static_assert(offsetof(C_EnvDetailController, m_flFadeStartDist) == 1240, "C_EnvDetailController::m_flFadeStartDist");
static_assert(offsetof(C_EnvDetailController, m_flFadeEndDist) == 1244, "C_EnvDetailController::m_flFadeEndDist");
static_assert(sizeof(C_EnvDetailController) == 1248, "C_EnvDetailController size");
