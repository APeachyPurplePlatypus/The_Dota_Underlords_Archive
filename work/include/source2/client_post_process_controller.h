#pragma once
// src: RTTI (.?AVC_PostProcessController@@, .?AVC_BaseEntity@@ in client.dll:0x7ff280)
//      schema (work/schemas/client.dll.json C_PostProcessController sizeof 1280, 10 fields)
// Canonical Source 2 C_PostProcessController header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "client_entities.h"

class C_PostProcessController;

extern C_PostProcessController* g_pMasterPostProcessController; // src: client.dll:0x118e7a0

class C_PostProcessController : public C_BaseEntity {
public:
    // inline constructor: schema class ops client.dll:0x306d40 (the first controller becomes the master)
    C_PostProcessController() {
        if (!g_pMasterPostProcessController) {
            g_pMasterPostProcessController = this;
        }
    }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    float m_fLocalContrastStrength = 0.0f;     // +0x4d8 (1240)
    float m_fLocalContrastEdgeStrength = 0.0f; // +0x4dc (1244)
    float m_fVignetteStart = 1.0f;             // +0x4e0 (1248)
    float m_fVignetteEnd = 2.0f;               // +0x4e4 (1252)
    float m_fVignetteBlurStrength = 0.0f;      // +0x4e8 (1256)
    float m_fFadeToBlackStrength = 0.0f;       // +0x4ec (1260)
    float m_fGrainStrength = 1.0f;             // +0x4f0 (1264)
    float m_fTopVignetteStrength = 1.0f;       // +0x4f4 (1268)
    float m_fFadeTime = 2.0f;                  // +0x4f8 (1272)
    bool m_bMaster = false;                     // +0x4fc (1276)

    ~C_PostProcessController() override; // src: client.dll:0x7ff280
};
static_assert(offsetof(C_PostProcessController, m_fLocalContrastStrength) == 1240, "C_PostProcessController::m_fLocalContrastStrength");
static_assert(offsetof(C_PostProcessController, m_bMaster) == 1276, "C_PostProcessController::m_bMaster");
static_assert(sizeof(C_PostProcessController) == 1280, "C_PostProcessController size");
