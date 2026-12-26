#pragma once
// src: RTTI CEnvDOFController; schema (work/schemas/server.dll.json: CEnvDOFController 0x470 [10 fields], base CPointEntity 0x440)
#include "../../../include/source2/server_entities.h"
#include "pose_controller_inputs.h"

class CEnvDOFController : public CPointEntity {
public:
    uint64_t m_flFocusTargetRange;  // +0x440 (schema span 8)
    uint64_t m_strFocusTargetName;  // +0x448
    CBaseHandle m_hFocusTarget;     // +0x450
    bool m_bDOFEnabled;             // +0x454
    float m_flNearBlurDepth;        // +0x458
    float m_flNearFocusDepth;       // +0x45c
    float m_flFarFocusDepth;        // +0x460
    float m_flFarBlurDepth;         // +0x464
    float m_flNearBlurRadius;       // +0x468
    float m_flFarBlurRadius;        // +0x46c
};
static_assert(offsetof(CEnvDOFController, m_flFocusTargetRange) == 0x440, "m_flFocusTargetRange");
static_assert(offsetof(CEnvDOFController, m_hFocusTarget) == 0x450, "m_hFocusTarget");
static_assert(offsetof(CEnvDOFController, m_bDOFEnabled) == 0x454, "m_bDOFEnabled");
static_assert(offsetof(CEnvDOFController, m_flNearBlurDepth) == 0x458, "m_flNearBlurDepth");
static_assert(offsetof(CEnvDOFController, m_flFarBlurDepth) == 0x464, "m_flFarBlurDepth");
static_assert(sizeof(CEnvDOFController) == 0x470, "CEnvDOFController size");
