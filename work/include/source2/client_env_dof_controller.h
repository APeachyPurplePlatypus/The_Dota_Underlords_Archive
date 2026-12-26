#pragma once
// src: schema (work/schemas/client.dll.json: C_EnvDOFController sizeof 0x4f8 [7 fields])
//      RTTI (.?AVC_EnvDOFController@@ in client.dll:0x7f46d0)
// Canonical Source 2 C_EnvDOFController header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_point_entity.h"

extern uint32_t g_hActiveDOFController; // src: client.dll:0x10b9470
extern void DOFController_BaseOnDataChanged(C_BaseEntity* pEnt, int32_t nUpdateType); // src: client.dll:0x7ca2b0

class C_EnvDOFController : public C_PointEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    bool m_bDOFEnabled = true;         // +0x4d8 (schema span 4 B)
    float m_flNearBlurDepth = 50.0f;    // +0x4dc
    float m_flNearFocusDepth = 100.0f;   // +0x4e0
    float m_flFarFocusDepth = 250.0f;    // +0x4e4
    float m_flFarBlurDepth = 1000.0f;     // +0x4e8
    float m_flNearBlurRadius = 0.0f;   // +0x4ec
    float m_flFarBlurRadius = 5.0f;    // +0x4f0 (schema span 8 B)

    void OnDataChanged(int32_t nUpdateType); // src: client.dll:0x7f46d0
};
static_assert(offsetof(C_EnvDOFController, m_bDOFEnabled) == 0x4d8, "C_EnvDOFController::m_bDOFEnabled");
static_assert(offsetof(C_EnvDOFController, m_flFarBlurRadius) == 0x4f0, "C_EnvDOFController::m_flFarBlurRadius");
static_assert(sizeof(C_EnvDOFController) == 0x4f8, "C_EnvDOFController size");
