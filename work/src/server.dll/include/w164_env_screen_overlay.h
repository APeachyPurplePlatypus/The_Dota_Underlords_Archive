#pragma once
// src: RTTI CEnvScreenOverlay; schema (work/schemas/server.dll.json: CEnvScreenOverlay 0x4c8, base CPointEntity 0x440)
// Own declaration with the networked start time / desired overlay as CNetworkVarBase wrappers (w145_netvar.h);
// the shared server_env_screen_overlay.h (frozen) declares them as plain fields.
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"
#include "w145_netvar.h"
#include "pose_controller_inputs.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

#define MAX_SCREEN_OVERLAYS 10

class CEnvScreenOverlay : public CPointEntity {
public:
    CUtlSymbolLarge m_iszOverlayNames[MAX_SCREEN_OVERLAYS];                 // +0x440
    float m_flOverlayTimes[MAX_SCREEN_OVERLAYS];                            // +0x490
    CNetworkVarBase<float, CEnvScreenOverlay, 0x4b8> m_flStartTime;         // +0x4b8
    CNetworkVarBase<int32_t, CEnvScreenOverlay, 0x4bc> m_iDesiredOverlay;   // +0x4bc
    bool m_bIsActive;                                                       // +0x4c0

    void InputSwitchOverlay(const CEntityInputData& inputdata); // src: str "InputSwitchOverlay" (datadesc, server.dll:0x828560)
};
static_assert(offsetof(CEnvScreenOverlay, m_flOverlayTimes) == 0x490, "m_flOverlayTimes");
static_assert(offsetof(CEnvScreenOverlay, m_flStartTime) == 0x4b8, "m_flStartTime");
static_assert(offsetof(CEnvScreenOverlay, m_bIsActive) == 0x4c0, "m_bIsActive");
static_assert(sizeof(CEnvScreenOverlay) == 0x4c8, "CEnvScreenOverlay size");
