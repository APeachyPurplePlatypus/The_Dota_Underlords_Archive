#pragma once
// src: RTTI CEnvCubemapFog; schema (work/schemas/server.dll.json: CEnvCubemapFog 0x470, base CBaseEntity 0x440)
// Own declaration up to the last field used, with the networked float fields as CNetworkVarBase wrappers.
#include "w145_netvar.h"
#include "pose_controller_inputs.h"

class CEnvCubemapFog : public CBaseEntity {
public:
    CNetworkVarBase<float, CEnvCubemapFog, 0x440> m_flEndDistance;         // +0x440
    CNetworkVarBase<float, CEnvCubemapFog, 0x444> m_flStartDistance;       // +0x444
    CNetworkVarBase<float, CEnvCubemapFog, 0x448> m_flFogFalloffExponent;  // +0x448
    CNetworkVarBase<float, CEnvCubemapFog, 0x44c> m_flFogHeightWidth;      // +0x44c
    CNetworkVarBase<float, CEnvCubemapFog, 0x450> m_flFogHeightStart;      // +0x450
    CNetworkVarBase<float, CEnvCubemapFog, 0x454> m_flFogHeightExponent;   // +0x454
    CNetworkVarBase<float, CEnvCubemapFog, 0x458> m_flLODBias;             // +0x458
};
static_assert(offsetof(CEnvCubemapFog, m_flEndDistance) == 0x440, "m_flEndDistance");
static_assert(offsetof(CEnvCubemapFog, m_flLODBias) == 0x458, "m_flLODBias");
