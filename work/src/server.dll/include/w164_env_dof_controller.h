#pragma once
// src: RTTI CEnvDOFController; schema (work/schemas/server.dll.json: CEnvDOFController 0x470 [10 fields], base CPointEntity 0x440)
// Own declaration with the client-networked fields (client schema C_EnvDOFController) as CNetworkVarBase wrappers (w145_netvar.h).
// m_bDOFEnabled: schema hint says uint32_t (span 4), the shipped code compares and stores one byte (server.dll:0x81d0f0).
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"
#include "w145_netvar.h"
#include "pose_controller_inputs.h"

class CEnvDOFController : public CPointEntity {
public:
    float m_flFocusTargetRange;                                          // +0x440
    CUtlSymbolLarge m_strFocusTargetName;                                // +0x448
    CBaseHandle m_hFocusTarget;                                          // +0x450
    CNetworkVarBase<bool, CEnvDOFController, 0x454> m_bDOFEnabled;       // +0x454
    CNetworkVarBase<float, CEnvDOFController, 0x458> m_flNearBlurDepth;  // +0x458
    CNetworkVarBase<float, CEnvDOFController, 0x45c> m_flNearFocusDepth; // +0x45c
    CNetworkVarBase<float, CEnvDOFController, 0x460> m_flFarFocusDepth;  // +0x460
    CNetworkVarBase<float, CEnvDOFController, 0x464> m_flFarBlurDepth;   // +0x464
    CNetworkVarBase<float, CEnvDOFController, 0x468> m_flNearBlurRadius; // +0x468
    CNetworkVarBase<float, CEnvDOFController, 0x46c> m_flFarBlurRadius;  // +0x46c

    void Activate(int nActivateType);                                    // slot 9, server.dll:0x81cdd0
    void InputSetNearBlurRadius(const CEntityInputData& inputdata);      // src: str "InputSetNearBlurRadius" (datadesc, server.dll:0x81d0f0)
    void InputSetFarBlurRadius(const CEntityInputData& inputdata);       // src: str "InputSetFarBlurRadius" (datadesc, server.dll:0x81d1b0)
};
static_assert(offsetof(CEnvDOFController, m_strFocusTargetName) == 0x448, "m_strFocusTargetName");
static_assert(offsetof(CEnvDOFController, m_hFocusTarget) == 0x450, "m_hFocusTarget");
static_assert(offsetof(CEnvDOFController, m_bDOFEnabled) == 0x454, "m_bDOFEnabled");
static_assert(offsetof(CEnvDOFController, m_flNearBlurRadius) == 0x468, "m_flNearBlurRadius");
static_assert(sizeof(CEnvDOFController) == 0x470, "CEnvDOFController size");
